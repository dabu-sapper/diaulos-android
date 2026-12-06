// The summary cards' 3D models (card_models.c, compiled with the game code; called from battle_cards.c).
#ifndef DIAULOS_CARD_MODELS_H
#define DIAULOS_CARD_MODELS_H

#include "enhancements/enhancements.h"

// Loads (asynchronously, through the scene worker) the model of `record`, a party row, into the card's own copy.
// Nothing happens if the card already shows that record.
void PortEnh_CardModelsLoad(s32 side, s32 card, const u8 *record);
// Draws the loaded models into their sides' pictures (each frame, into the frame's display list).
void PortEnh_CardModelsDraw(const hu_side sides[2]);
s32 PortEnh_CardModelReady(s32 side, s32 card);
void PortEnh_CardModelsFree(void);

#endif
