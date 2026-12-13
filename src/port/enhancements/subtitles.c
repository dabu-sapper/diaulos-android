// Announcer subtitles (hippodrome-utils docs/specs/SUBTITLES.md): while the announcer speaks a line, its text is drawn
// in the player's language in a translucent box above the battle message box.
//
// - Line start and identity: every announcer line the game plays goes through Audio_QueueDeferredSound (28D40.c) on
//   channel 1 of sequence player 4, as the sound id the game queued: 0x3xxx line xxx of sound font 5, 0x2xxx line xxx
//   of font 6. Port_Subtitles_OnLine records it there (the game thread).
// - Still playing: func_80019230(4, 1, 0), what Audio_UpdateCommandQueue (290C0.c) waits on before the next line.
// - Text: the rows SUBTITLE_ANNOUNCER_<id> of translation/port.csv (language_rom.cpp Port_SubtitleText, which also
//   applies the Options' Subtitles row: off, only for an announcer in another language than the text, always).
// - Drawn at the end of the frame's display list (8470.c StageLoader_SetupFrame, after the game's queued text) in the
//   Unicode glyphs (text_glyphs.h: Unifont, or Pop with the Text font setting), so every language can be shown.
//
// Timing, wrapping and the box follow the spec: a line stays up while it plays and SUBTITLE_HOLD_FRAMES after; a new
// line replaces it. PORT_SUBTITLE_TEST=<hex id> pins that line's subtitle on screen (checks without sound).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "global.h"
#include "DiaulosPort.h"
#include "text_glyphs.h"

const char* Port_SubtitleText(u32 id); // language_rom.cpp
s32 func_80019230(s32 seqPlayerIndex, s32 channelIndex, s32 layerIndex); // 186C0.c: samples left of the layer's note

#define SUBTITLE_HOLD_FRAMES 45
// 320x240 coordinates, doubled on the 640x480 screens. Stadium 2's battle message box spans x 32-288 from y 173
// (measured on Battle Now!'s "It's not very effective" box): the subtitle box sits above it, from its left edge, and
// ends at x 224, clear of 2P's card (x 230 up, from y 162) while the command menu is up.
#define SUBTITLE_BOX_X 32
#define SUBTITLE_BOX_W 192
#define SUBTITLE_BOX_BOTTOM 168
#define SUBTITLE_PAD 6
#define SUBTITLE_GLYPH_HEIGHT 12
#define SUBTITLE_MAX_LINES 6

static volatile u32 sPublishedId;
static volatile u32 sPublishedSerial;
static u32 sSeenSerial;
static u32 sCurrentId;
static s32 sCurrentActive;
static s32 sHold;

void Port_Subtitles_OnLine(s32 sound) {
    const u32 kind = (u32)sound & 0xF000;
    if (kind != 0x2000 && kind != 0x3000) {
        return;
    }
    sPublishedId = (u32)sound & 0xFFFF;
    sPublishedSerial = sPublishedSerial + 1;
    if (getenv("PORT_TRACE_SUBTITLES") != NULL) {
        fprintf(stderr, "[subtitles] line %04X: %s\n", (unsigned)sPublishedId,
                Port_SubtitleText(sPublishedId) != NULL ? Port_SubtitleText(sPublishedId) : "(none)");
    }
}

// One UTF-8 code point at *p (U+FFFD for a bad byte), moving *p past it
static u32 Subtitles_Utf8Next(const char** p) {
    const u8* s = (const u8*)*p;
    u32 cp;
    s32 extra;

    if (s[0] < 0x80) {
        *p += 1;
        return s[0];
    }
    if ((s[0] & 0xE0) == 0xC0) {
        cp = s[0] & 0x1F;
        extra = 1;
    } else if ((s[0] & 0xF0) == 0xE0) {
        cp = s[0] & 0x0F;
        extra = 2;
    } else if ((s[0] & 0xF8) == 0xF0) {
        cp = s[0] & 0x07;
        extra = 3;
    } else {
        *p += 1;
        return 0xFFFD;
    }
    for (s32 i = 1; i <= extra; i++) {
        if ((s[i] & 0xC0) != 0x80) {
            *p += i;
            return 0xFFFD;
        }
        cp = (cp << 6) | (s[i] & 0x3F);
    }
    *p += extra + 1;
    return cp;
}

static s32 Subtitles_Advance(u32 cp, s32 height) {
    int texWidth, drawWidth, advance;

    if (Port_Font_Glyph(cp, height, &texWidth, &drawWidth, &advance) == NULL &&
        Port_Font_Glyph('?', height, &texWidth, &drawWidth, &advance) == NULL) {
        return height / 2;
    }
    return advance;
}

// Breaks between these two characters are allowed without a space: CJK text (no spaces), never before closing
// punctuation, the long vowel mark or small kana
static s32 Subtitles_IsCjk(u32 cp) {
    return cp >= 0x2E80 && !(cp >= 0xAC00 && cp <= 0xD7A3);
}
static s32 Subtitles_NoBreakBefore(u32 cp) {
    static const u32 kChars[] = { 0x3001, 0x3002, 0xFF01, 0xFF1F, 0xFF0C, 0xFF0E, 0x2026, 0x300D, 0x300F, 0xFF09,
                                  '!', '?', '.', ',', 0x30FC, 0x3063, 0x3083, 0x3085, 0x3087, 0x3041, 0x3043,
                                  0x3045, 0x3047, 0x3049, 0x30C3, 0x30E3, 0x30E5, 0x30E7, 0x30A1, 0x30A3, 0x30A5,
                                  0x30A7, 0x30A9 };
    for (u32 i = 0; i < sizeof(kChars) / sizeof(kChars[0]); i++) {
        if (kChars[i] == cp) return TRUE;
    }
    return FALSE;
}

typedef struct SubtitleLine {
    const char* start;
    const char* end;
} SubtitleLine;

// Lays `text` out in lines no wider than `width` (spec "Layout and wrapping"); returns the line count
static s32 Subtitles_Wrap(const char* text, s32 height, s32 width, SubtitleLine* lines) {
    s32 count = 0;
    const char* p = text;

    while (*p != '\0' && count < SUBTITLE_MAX_LINES) {
        const char* lineStart;
        const char* breakAt = NULL; // the end of the line at the last allowed break
        const char* resumeAt = NULL;
        const char* q;
        s32 x = 0;
        u32 prev = 0;

        while (*p == ' ') p++; // (leading spaces of a line)
        if (*p == '\0') break;
        lineStart = p;
        q = p;
        while (*q != '\0') {
            const char* here = q;
            u32 cp;
            s32 w;

            if (q[0] == '\\' && q[1] == 'n') { // a literal \n forces a break
                breakAt = here;
                resumeAt = q + 2;
                goto line_done;
            }
            cp = Subtitles_Utf8Next(&q);
            if (cp == '\n') {
                breakAt = here;
                resumeAt = q;
                goto line_done;
            }
            if (cp == ' ') {
                breakAt = here;
                resumeAt = q;
            } else if (here != lineStart && (Subtitles_IsCjk(cp) || Subtitles_IsCjk(prev)) && prev != ' ' &&
                       !Subtitles_NoBreakBefore(cp)) {
                breakAt = here;
                resumeAt = here;
            }
            w = Subtitles_Advance(cp, height);
            if (x + w > width && here != lineStart) {
                if (breakAt == NULL || breakAt == lineStart) { // one word alone is too wide: break inside it
                    breakAt = here;
                    resumeAt = here;
                }
                goto line_done;
            }
            x += w;
            prev = cp;
        }
        breakAt = q;
        resumeAt = q;
    line_done:
        while (breakAt > lineStart && breakAt[-1] == ' ') breakAt--; // (trailing spaces before the break)
        lines[count].start = lineStart;
        lines[count].end = breakAt;
        count++;
        p = resumeAt;
    }
    return count;
}

static void Subtitles_DrawLine(Gfx** gfx, const SubtitleLine* line, s32 x, s32 y, s32 height) {
    const char* p = line->start;

    while (p < line->end) {
        int texWidth, drawWidth, advance;
        u32 cp = Subtitles_Utf8Next(&p);
        const unsigned char* tex = Port_Font_Glyph(cp, height, &texWidth, &drawWidth, &advance);

        if (tex == NULL) {
            tex = Port_Font_Glyph('?', height, &texWidth, &drawWidth, &advance);
            if (tex == NULL) {
                x += height / 2;
                continue;
            }
        }
        if (cp != ' ' && drawWidth > 0) {
            gDPLoadTextureBlock((*gfx)++, tex, G_IM_FMT_IA, G_IM_SIZ_8b, texWidth, height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                                G_TX_NOLOD, G_TX_NOLOD);
            gSPTextureRectangle((*gfx)++, x << 2, y << 2, (x + drawWidth) << 2, (y + height) << 2, G_TX_RENDERTILE, 0,
                                0, 0x400, 0x400);
        }
        x += advance;
    }
}

// Once per drawn frame, at the end of the frame's display list (8470.c): the timing, then the box
void Port_Subtitles_Draw(Gfx** gfx, s32 highResolution) {
    static s32 sTestRead = FALSE;
    static s32 sTestId = -1;
    SubtitleLine lines[SUBTITLE_MAX_LINES];
    const char* text;
    s32 scale = highResolution ? 2 : 1;
    s32 height = SUBTITLE_GLYPH_HEIGHT * scale;
    s32 lineHeight = height + scale;
    s32 count, boxTop, boxBottom, i;
    u32 serial = sPublishedSerial;

    if (!sTestRead) {
        const char* test = getenv("PORT_SUBTITLE_TEST");
        sTestRead = TRUE;
        if (test != NULL && test[0] != '\0') sTestId = (s32)strtol(test, NULL, 16);
    }
    // the timing runs whatever the setting, so turning subtitles off mid-line does not desync it
    if (serial != sSeenSerial) {
        sSeenSerial = serial;
        sCurrentId = sPublishedId;
        sCurrentActive = TRUE;
        sHold = SUBTITLE_HOLD_FRAMES;
    } else if (sCurrentActive && func_80019230(4, 1, 0) == 0) {
        if (--sHold <= 0) sCurrentActive = FALSE;
    }
    if (sTestId >= 0) {
        sCurrentId = (u32)sTestId;
        sCurrentActive = TRUE;
    }
    if (!sCurrentActive) return;
    text = Port_SubtitleText(sCurrentId);
    if (text == NULL || text[0] == '\0') return;

    count = Subtitles_Wrap(text, height, (SUBTITLE_BOX_W - 2 * SUBTITLE_PAD) * scale, lines);
    if (count == 0) return;
    boxBottom = SUBTITLE_BOX_BOTTOM * scale;
    boxTop = boxBottom - (count * lineHeight + (SUBTITLE_PAD + 2) * scale);

    gDPPipeSync((*gfx)++);
    gDPSetCycleType((*gfx)++, G_CYC_1CYCLE);
    gDPSetTexturePersp((*gfx)++, G_TP_NONE);
    gDPSetTextureLUT((*gfx)++, G_TT_NONE);
    gDPSetTextureFilter((*gfx)++, G_TF_POINT);
    gDPSetRenderMode((*gfx)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode((*gfx)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*gfx)++, 0, 0, 0, 0, 0, 0xA0);
    gDPFillRectangle((*gfx)++, SUBTITLE_BOX_X * scale, boxTop, (SUBTITLE_BOX_X + SUBTITLE_BOX_W) * scale, boxBottom);
    gDPPipeSync((*gfx)++);
    gDPSetCombineMode((*gfx)++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor((*gfx)++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gSPTexture((*gfx)++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    for (i = 0; i < count; i++) {
        Subtitles_DrawLine(gfx, &lines[i], (SUBTITLE_BOX_X + SUBTITLE_PAD) * scale,
                           boxTop + (SUBTITLE_PAD / 2) * scale + i * lineHeight, height);
    }
    gDPPipeSync((*gfx)++);
}
