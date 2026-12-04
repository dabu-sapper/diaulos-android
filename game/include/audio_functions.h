#ifndef AUDIO_FUNCTIONS_H
#define AUDIO_FUNCTIONS_H
// Typed prototypes of Stadium 2's N64 sound driver (game/src 10BB0.c heap, 14640.c load, 186C0.c thread, 1A360.c
// playback, 1C2D0.c effects, 1CDC0.c sequence player, CE80.c synthesis), for the host structures of audio_lib.h.
// PORT: the decomp declared these per file with s32 for pointers; every caller includes this header instead.
// Names in comments are the Majora's Mask decomp's, the best documented revision of the driver.
#include "audio_lib.h"

// ---- data -------------------------------------------------------------------------------------------------------
extern NoteSampleState D_8008F1C4; // gZeroNoteSub (MM gZeroedSampleState)
extern NoteSampleState D_8008F1E4; // gDefaultNoteSub (MM gDefaultSampleState)
extern u32 (*D_80122A24)(s8 value, SequenceChannel *channel); // the custom sequence function being called

// ---- 10BB0.c: heap (MM heap.c) ----------------------------------------------------------------------------------
f32 func_8000FFB0(f32 scaleInv);                                  // CalculateAdsrDecay
void func_8000FFCC(void);                                         // InitAdsrDecayTable
void func_80010110(void);                                         // ResetLoadStatus
void func_800101D8(s32 fontId);                                   // DiscardFont
void func_800102BC(s32 fontId);                                   // ReleaseNotesForFont
void func_80010334(s32 seqId);                                    // DiscardSequence
void *func_800103C8(void *addr, s32 size);                        // WritebackDCache
void *func_800103F0(AudioAllocPool *pool, s32 size);              // AllocZeroedAttemptExternal
void *func_80010448(AudioAllocPool *pool, s32 size);              // AllocAttemptExternal
void *func_800104A0(AudioAllocPool *pool, s32 size);              // AllocDmaMemory
void *func_800104D8(AudioAllocPool *pool, s32 size);              // AllocDmaMemoryZeroed
void *func_80010510(AudioAllocPool *pool, s32 size);              // AllocZeroed
void *func_8001056C(AudioAllocPool *pool, s32 size);              // TestAlloc
void *GbApu_Alloc(AudioAllocPool *pool, s32 size);                // Alloc
void GbApu_InitAllocator(AudioAllocPool *pool, void *addr, s32 size); // InitPool
void func_80010638(AudioPersistentCache *persistent);             // InitPersistentCache
void func_8001064C(AudioTemporaryCache *temporary);               // InitTemporaryCache
void func_8001067C(AudioAllocPool *pool);                         // ResetPool
void func_8001068C(s32 tableType);                                // PopPersistentCache
void func_800107CC(s32 initPoolSize);                             // InitMainPool
void func_8001082C(AudioSessionPoolSplit *split);                 // InitSessionPool
void func_800108B0(AudioCachePoolSplit *split);                   // InitCachePool
void func_80010934(AudioCommonPoolSplit *split);                  // InitPersistentPoolsAndCaches
void func_800109F8(AudioCommonPoolSplit *split);                  // InitTemporaryPoolsAndCaches
void *func_80010ABC(s32 tableType, s32 size, s32 cache, s32 id);  // AllocCached
void *func_80011250(s32 tableType, s32 cache, s32 id);            // SearchCaches
void *func_800112A8(s32 tableType, s32 cache, s32 id);            // SearchRegularCaches
void func_800113B4(f32 p, f32 q, u16 *out);
void func_80011788(s16 *filter);                                  // ClearFilter
void func_800117B8(s16 *filter, s32 cutoff);                      // LoadLowPassFilter
void func_8001180C(s16 *filter, s32 cutoff);                      // LoadHighPassFilter
void func_80011864(s16 *filter, s32 lowPassCutoff, s32 highPassCutoff); // LoadFilter
void func_80011A40(SynthesisReverb *reverb);                      // UpdateReverb
void func_80011A48(void);                                         // UpdateReverbs
void func_80011B0C(void);                                         // ClearAiBuffers
s32 func_80011B78(void);                                          // ResetStep
void func_80011E7C(void);                                         // Init
void *func_8001244C(s32 tableType, s32 id);                       // SearchPermanentCache
void *func_800124A4(s32 tableType, s32 id, s32 size);             // AllocPermanent
void *func_80012528(s32 size, s32 sampleBankId, void *sampleAddr, s8 medium, s32 cache); // AllocSampleCache
void func_80012598(s32 persistentSize, s32 temporarySize);        // InitSampleCaches
SampleCacheEntry *func_80012630(s32 size);                        // AllocTemporarySampleCacheEntry
void func_8001291C(SampleCacheEntry *entry, s32 fontId);          // UnapplySampleCacheForFont
void func_80012A90(SampleCacheEntry *entry);                      // DiscardSampleCacheEntry
void func_80012B80(SampleCacheEntry *entry, Sample *sample);      // UnapplySampleCache
SampleCacheEntry *func_80012BC4(s32 size);                        // AllocPersistentSampleCacheEntry
void func_80012C64(SampleCacheEntry *entry, s32 sampleBankId1, s32 sampleBankId2, s32 fontId);
void func_80012CA0(void);                                         // DiscardSampleCaches
void func_80012EAC(s32 sampleBankId);                             // DiscardSampleBank
void func_80012ED8(s32 sampleBankId);                             // ApplySampleBankCache
void func_80012F08(s32 apply, s32 sampleBankId);                  // ApplySampleBankCacheInternal
void func_80013174(void);                                         // DiscardSampleBanks
void func_80013210(s32 reverbIndex, u32 dataType, intptr_t data, s32 isFirstInit); // SetReverbData
void func_800137AC(s32 reverbIndex, ReverbSettings *settings, s32 isFirstInit); // InitReverb

// ---- 14640.c: load (MM load.c) ----------------------------------------------------------------------------------
s32 func_80013A40(u32 devAddr, u8 *ramAddr, u32 size, s32 medium); // (queue a per-frame DMA)
void func_80013A8C(void); // (issue the queued frame DMAs)
void func_80013B54(void); // DecreaseSampleDmaTtls
void *func_80013C40(u32 devAddr, u32 size, s32 arg2, u8 *dmaIndexRef, s32 medium); // DmaSampleData
void func_80013EF8(s32 numNotes); // InitSampleDmaBuffers
s32 func_80014190(s32 fontId); // IsFontLoadComplete
s32 func_80014208(s32 seqId); // IsSeqLoadComplete
s32 func_80014280(s32 sampleBankId); // IsSampleLoadComplete
void func_800142F8(s32 fontId, s32 loadStatus); // SetFontLoadStatus
void func_80014328(s32 seqId, s32 loadStatus); // SetSeqLoadStatus
void func_80014358(s32 sampleBankId, s32 loadStatus); // SetSampleFontLoadStatusAndApplyCaches
void func_800143B8(s32 sampleBankId, s32 loadStatus); // SetSampleFontLoadStatus
void func_800143E8(AudioTable *table, u32 romAddr, u16 unkMediumParam); // InitTable
void *func_80014448(s32 seqId, u32 *outDefaultFontId); // SyncLoadSeqFonts
void func_800144E4(s32 seqId, s32 arg1, s32 arg2, OSMesgQueue *arg3); // SyncLoadSeqParts
s32 func_8001454C(Sample *sample, s32 fontId); // SyncLoadSample
s32 func_80014638(s32 fontId, s32 instId, s32 drumId); // SyncLoadInstrument
void func_80014708(s32 tableType, s32 id, s32 nChunks, s32 retData, OSMesgQueue *retQueue); // AsyncLoad
void func_80014740(s32 seqId, s32 arg1, s32 retData, OSMesgQueue *retQueue); // AsyncLoadSeq
void func_80014784(s32 sampleBankId, s32 arg1, s32 retData, OSMesgQueue *retQueue); // AsyncLoadSampleBank
void func_800147C8(s32 fontId, s32 arg1, s32 retData, OSMesgQueue *retQueue); // AsyncLoadFont
u8 *func_8001480C(s32 seqId, u32 *outNumFonts); // GetFontsForSequence
void func_80014850(s32 seqId); // DiscardSeqFonts
void func_80014900(s32 fontId); // DiscardFont
void func_800149A8(s32 tableType, s32 id, s32 type, s32 data); // (MM func_8018FA60)
s32 func_80014A18(s32 playerIndex, s32 seqId, s32 arg2); // SyncInitSeqPlayer
s32 func_80014A5C(s32 playerIndex, s32 seqId, s32 skipTicks); // SyncInitSeqPlayerSkipTicks
s32 func_80014AA8(s32 playerIndex, s32 seqId, s32 arg2); // SyncInitSeqPlayerInternal
u8 *func_80014BD4(s32 seqId); // SyncLoadSeq
uintptr_t func_80014C28(u32 sampleBankId, u32 *outMedium); // GetSampleBank
uintptr_t func_80014C48(u32 sampleBankId, u32 *outMedium, s32 noLoad); // TrySyncLoadSampleBank
void *func_80014D64(s32 fontId); // SyncLoadFont
void *func_80014E68(s32 tableType, s32 id, s32 *didAllocate); // SyncLoad
u32 func_8001510C(s32 tableType, u32 id); // GetRealTableIndex
void *func_80015148(s32 tableType, s32 id); // SearchCaches
AudioTable *func_8001519C(s32 tableType); // GetLoadTable
void func_800151E0(s32 fontId, u8 *fontData, SampleBankRelocInfo *sampleBankReloc); // RelocateFont
void func_8001544C(uintptr_t devAddr, u8 *ramAddr, u32 size, s32 medium); // SyncDma
void func_80015570(uintptr_t devAddr, u8 *ramAddr, u32 size, s32 unkMediumParam); // SyncDmaUnkMedium
s32 func_80015584(OSIoMesg *mesg, u32 priority, s32 direction, uintptr_t devAddr, void *ramAddr, u32 size, OSMesgQueue *reqQueue, s32 medium, const char *dmaFuncType); // Dma
void func_8001565C(void); // Unused1
void func_80015664(s32 tableType, s32 id); // SyncLoadSimple
void *func_80015684(s32 tableType, s32 id, s32 nChunks, s32 retData, OSMesgQueue *retQueue); // AsyncLoadInner
void func_80015A10(s32 resetStatus); // ProcessLoads
void func_80015A40(s32 (*callback)(OSPiHandle *, OSIoMesg *, s32)); // SetDmaHandler
void func_80015A4C(void *callback); // SetUnusedHandler
void func_80015A58(s32 fontId); // InitSoundFontMeta
void func_80015AB8(void *heap, s32 heapSize); // Init
void func_80015E58(void); // InitSlowLoads
s32 func_80015E6C(s32 fontId, s32 instId, s8 *isDone); // SlowLoadSample
Sample *func_8001603C(s32 fontId, s32 instId); // GetFontSample
void func_800160D4(AudioSlowLoad *slowLoad); // FinishSlowLoad
void func_80016148(s32 resetStatus); // ProcessSlowLoads
void GbApu_InitSlowCopySlot(AudioSlowLoad *slowLoad, s32 size); // DmaSlowCopy
void func_80016354(uintptr_t devAddr, u8 *ramAddr, s32 size, s32 arg3); // DmaSlowCopyUnkMedium
s32 func_80016368(s32 seqId, u8 *ramAddr, s8 *isDone); // SlowLoadSeq
void GbApu_ResetSlotFlags(void); // InitAsyncLoads
AudioAsyncLoad *func_8001647C(s32 unkMediumParam, uintptr_t devAddr, void *ramAddr, s32 size, s32 medium, s32 nChunks, OSMesgQueue *retQueue, s32 retMsg); // StartAsyncLoadUnkMedium
AudioAsyncLoad *func_80016500(uintptr_t devAddr, void *ramAddr, u32 size, s32 medium, s32 nChunks, OSMesgQueue *retQueue, s32 retMsg); // StartAsyncLoad
void func_80016624(s32 resetStatus); // ProcessAsyncLoads
void func_80016748(AudioAsyncLoad *asyncLoad, s32 resetStatus); // ProcessAsyncLoadUnkMedium
void func_80016754(AudioAsyncLoad *asyncLoad); // FinishAsyncLoad
void BackgroundCopy_ServiceRequest(AudioAsyncLoad *asyncLoad, s32 resetStatus); // ProcessAsyncLoad
void func_80016A24(AudioAsyncLoad *asyncLoad, s32 size); // AsyncDma
void func_80016AB4(AudioAsyncLoad *asyncLoad, s32 size); // AsyncDmaRamUnloaded
void func_80016B24(uintptr_t devAddr, void *ramAddr, s32 size, s32 unkMediumParam); // AsyncDmaUnkMedium
void func_80016C78(s32 fontId, void *fontData, SampleBankRelocInfo *sampleBankReloc, s32 isAsync); // RelocateFontAndPreloadSamples
s32 func_80017070(s32 resetStatus); // ProcessSamplePreloads
s32 func_80017224(Sample *sample, s32 numSamples, Sample **sampleSet); // AddToSampleSet
s32 func_8001726C(s32 fontId, Sample **sampleSet); // GetSamplesForFont
void func_800173A0(TunedSample *tunedSample); // AddUsedSample
void func_800173F8(s32 fontId, s32 async, SampleBankRelocInfo *sampleBankReloc); // PreloadSamplesForFont
void func_80017874(void); // LoadPermanentSamples
void func_800179B4(void); // Unused3
void func_800179CC(s32 tableType, s32 id, s8 *isDone); // ScriptLoad
void func_80017A38(void); // ProcessScriptLoads
void func_80017A90(void); // InitScriptLoads
extern s32 (*D_8008FA70)(OSPiHandle *handle, OSIoMesg *mb, s32 direction); // sDmaHandler

// ---- 1A140.c: cache maintenance ---------------------------------------------------------------------------------
void func_80019540(void *addr, s32 size);                         // InvalDCache
void func_80019580(void *addr, s32 size);                         // WritebackDCache

// ---- CE80.c: synthesis (MM synthesis.c) -------------------------------------------------------------------------
struct Sample;
void func_8000C280(s32 numSamples, s32 updateIndex, s32 reverbIndex); // AddReverbBufferEntry
void func_8000C614(s32 numStreams);                               // (stream channels) init
void func_8000C6D8(void);                                         // (stream channels) refill
s16 *func_8000C85C(Sample *sample, s32 count, s32 flags, s32 noteIndex); // (stream channels) read
void func_8000CCF0(s32 updateIndex);                              // SyncSampleStates
Acmd *func_8000CDB8(Acmd *cmdStart, s32 *numAbiCmds, s16 *aiBufStart, s32 numSamplesPerFrame); // Update
void func_8000CFB4(s32 updateIndex, s32 noteIndex);               // DisableSampleStates
Acmd *func_8000D024(Acmd *cmd, SynthesisReverb *reverb, s16 updateIndex); // LoadMixedReverbSamples
Acmd *func_8000D0CC(Acmd *cmd, SynthesisReverb *reverb, s16 updateIndex); // SaveMixedReverbSamples
Acmd *func_8000D174(Acmd *cmd, SynthesisReverb *reverb);          // LeakReverb
Acmd *func_8000D1D8(Acmd *cmd, s32 numSamplesPerUpdate, SynthesisReverb *reverb, s16 updateIndex);
Acmd *func_8000D374(Acmd *cmd, SynthesisReverb *reverb, s16 updateIndex); // SaveResampledReverbSamples
Acmd *func_8000D56C(Acmd *cmd, s32 numSamplesPerUpdate, SynthesisReverb *reverb, s16 updateIndex);
Acmd *func_8000D710(Acmd *cmd, s32 size, SynthesisReverb *reverb); // FilterReverb
Acmd *func_8000D7B8(Acmd *cmd, SynthesisReverb *reverb, s32 updateIndex); // MixOtherReverbIndex
void func_8000D880(Acmd *cmd, s32 dmem, s32 size);                // ClearBuffer
void func_8000D8D8(Acmd *cmd, s32 flags, s32 dmemIn, s32 dmemOut, s32 size); // SetBuffer
void func_8000D91C(Acmd *cmd, s32 dmemIn, s32 dmemOut, s32 size); // DMemMove
void func_8000D968(Acmd *cmd, s32 dmemIn, s32 dmemOut, s32 numSamples); // InterL
void func_8000D98C(Acmd *cmd, s32 reverbVol, s32 rampReverb, s32 rampLeft, s32 rampRight); // EnvSetup1
void func_8000D9C8(Acmd *cmd, s32 dmemDest, s32 size, void *addrSrc); // LoadBuffer
void func_8000D9F8(Acmd *cmd, s32 volLeft, s32 volRight);         // EnvSetup2
void func_8000DA2C(Acmd *cmd, s32 flags, s16 *state);             // S8Dec
void func_8000DA48(Acmd *cmd, s32 gain, s32 dmemIn, s32 dmemOut, s32 size); // HiLoGain
void func_8000DA7C(Acmd *cmd, s32 dmem1, s32 dmem2, s32 size, s32 arg4); // UnkCmd19
void func_8000DAE8(Acmd *cmd, s32 flags, s32 buf, s16 *addr);     // LoadFilterBuffer
void func_8000DB0C(Acmd *cmd, s32 size, s16 *addr);               // LoadFilterSize
Acmd *func_8000DB24(Acmd *cmd, s32 numSamplesPerUpdate, SynthesisReverb *reverb, s16 updateIndex);
Acmd *func_8000DBD0(Acmd *cmd, s32 numSamplesPerUpdate, SynthesisReverb *reverb, s16 updateIndex);
Acmd *func_8000DC7C(Acmd *cmd, u16 dmem, u16 size, uintptr_t startAddr); // SaveResampledReverbSamplesImpl
Acmd *func_8000DDC8(Acmd *cmd, u16 dmem, u16 startPos, s32 size, SynthesisReverb *reverb); // LoadReverbSamplesImpl
Acmd *func_8000DE34(Acmd *cmd, u16 dmem, u16 startPos, s32 size, SynthesisReverb *reverb); // SaveReverbSamplesImpl
Acmd *func_8000DEA8(Acmd *cmd, s32 numSamplesPerUpdate, SynthesisReverb *reverb, s16 updateIndex);
Acmd *func_8000DEE8(Acmd *cmd, s32 numSamplesPerUpdate, SynthesisReverb *reverb, s16 updateIndex);
Acmd *func_8000DF5C(Acmd *cmd, SynthesisReverb *reverb, s16 updateIndex); // SaveReverbSamples
Acmd *func_8000E13C(Acmd *cmd, SynthesisReverb *reverb, s16 updateIndex); // SaveSubReverbSamples
Acmd *func_8000E1E4(s16 *aiBuf, s32 numSamplesPerUpdate, Acmd *cmd, s32 updateIndex); // ProcessSamples
Acmd *func_8000E750(u32 noteIndex, NoteSampleState *sampleState, NoteSynthesisState *synthState, s16 *aiBuf,
                    s32 numSamplesPerUpdate, Acmd *cmd, s32 updateIndex); // ProcessSample
Acmd *func_8000F4E0(Acmd *cmd, NoteSampleState *sampleState, NoteSynthesisState *synthState, s32 numSamplesPerUpdate,
                    s32 haasDmem, s32 flags); // ApplySurroundEffect
Acmd *func_8000F794(Acmd *cmd, NoteSynthesisState *synthState, s32 size, u16 pitch, u16 inpDmem, s32 resampleFlags);
Acmd *func_8000F834(Acmd *cmd, NoteSampleState *sampleState, NoteSynthesisState *synthState, s32 numSamplesPerUpdate,
                    u16 dmemSrc, s32 haasEffectDelaySide, s32 flags); // ProcessEnvelope
Acmd *func_8000FCF0(Acmd *cmd, NoteSampleState *sampleState, NoteSynthesisState *synthState, s32 size, s32 flags,
                    s32 haasEffectDelaySide); // ApplyHaasEffect

// ---- 186C0.c: thread (MM thread.c) ------------------------------------------------------------------------------
AudioTask *func_80017AC0(void);                                   // Update
AudioTask *func_80017B00(void);                                   // UpdateImpl
void func_80018078(AudioCmd *cmd);                                // ProcessGlobalCmd
void func_800185A8(s32 seqPlayerIndex, s32 fadeTimer);            // SetFadeOutTimer
void func_800185E8(s32 seqPlayerIndex, s32 fadeTimer);            // SetFadeInTimer
void func_80018620(void);                                         // InitMesgQueuesInternal
void func_800186B8(u32 opArgs, void **data);                      // QueueCmd
void func_80018704(s32 opArgs, f32 data);                         // QueueCmdF32
void func_80018728(s32 opArgs, s32 data);                         // QueueCmdS32
void func_8001874C(s32 opArgs, s8 data);                          // QueueCmdS8
void func_8001877C(s32 opArgs, s16 data);                         // QueueCmdU16
void AudioThread_QueueCmdPtr(u32 opArgs, void *data);             // PORT: pointer data
s32 func_800187AC(void);                                          // ScheduleProcessCmds
void func_80018810(void);                                         // ResetCmdQueue
void func_80018828(AudioCmd *cmd);                                // ProcessCmd
void func_8001895C(u32 msg);                                      // ProcessCmds
u32 func_80018A10(s32 *retMsg);                                   // GetExternalLoadQueueMsg
u8 *func_80018A74(s32 seqId, u32 *outNumFonts);                   // GetFontsForSequence
void func_80018A94(s32 fontId, s32 *sampleBankId1, s32 *sampleBankId2); // GetSampleBankIdsOfFont
s32 func_80018ACC(void);                                          // (MM func_80193C5C)
void func_80018B24(void);                                         // WaitForAudioResetQueueP
s32 func_80018B78(s32 specId);                                    // ResetAudioHeap
void func_80018C14(void);                                         // PreNMIInternal
s8 func_80018C60(s32 seqPlayerIndex, s32 channelIndex, s32 ioPort); // GetChannelIO
s8 func_80018CA4(s32 seqPlayerIndex, s32 ioPort);                 // GetSeqPlayerIO
void func_80018CC0(void *addr, s32 size);                         // InitExternalPool
void func_80018CF0(void);                                         // ResetExternalPool
void func_80018CFC(SequencePlayer *seqPlayer, AudioCmd *cmd);     // ProcessSeqPlayerCmd
void func_80018ED4(SequenceChannel *channel, AudioCmd *cmd);      // ProcessChannelCmd
void func_8001911C(s32 arg0, s32 arg1, s32 arg2);                 // Noop1Cmd (sound effect channel inputs)
void func_80019164(void);                                         // Noop1CmdZeroed
void func_80019188(s32 arg0, s32 arg1);                           // Noop2Cmd (sound effect channel pitch)
void func_800191BC(void);                                         // WaitForAudioTask
s32 func_800191FC(s32 seqPlayerIndex, s32 channelIndex, s32 layerIndex); // GetSamplePosFromStart
s32 func_80019230(s32 seqPlayerIndex, s32 channelIndex, s32 layerIndex); // GetSamplePosUntilEnd
s32 func_8001926C(s32 seqPlayerIndex, s32 channelIndex, s32 layerIndex, s32 *loopEnd, s32 *samplePosInt);
s32 func_80019378(void);                                          // GetEnabledNotesCount
s32 func_80019398(void);                                          // GetEnabledSampledNotesCount
s32 func_800193B8(s32 flags);                                     // CountAndReleaseNotes
u32 func_800194A0(void);                                          // NextRandom
void func_8001951C(void);                                         // InitMesgQueues

// ---- 1A360.c: playback (MM playback.c) --------------------------------------------------------------------------
void AudioNote_UpdateSynthesisParameters(Note *note, NoteAttributes *attrs);
void AudioNote_SetResamplingRate(Note *note, f32 freqScale);
void func_80019CC0(Note *note);                                   // InitNoteSub / NoteInit
void func_80019D80(Note *note);                                   // NoteDisable
void func_80019DE4(void);                                         // ProcessNotes
TunedSample *func_8001A2CC(Instrument *instrument, s32 semitone); // GetInstrumentTunedSample
Instrument *func_8001A308(s32 fontId, s32 instId);                // GetInstrumentInner
Drum *func_8001A3DC(s32 fontId, s32 drumId);                      // GetDrum
SoundEffect *func_8001A4C0(s32 fontId, s32 sfxId);                // GetSoundEffect
s32 ResourceCatalog_SetEntry(s32 instrumentType, s32 fontId, s32 index, void *value); // SetFontInstrument
void AudioLayer_DecayRelease(SequenceLayer *layer, s32 target);   // SeqLayerDecayRelease
void func_8001A994(SequenceLayer *layer);                         // SeqLayerNoteDecay
void func_8001A9B4(SequenceLayer *layer);                         // SeqLayerNoteRelease
void func_8001A9D4(AudioListItem *list);                          // AudioList_InitEmpty
void func_8001A9E4(NotePool *pool);                               // InitNoteLists
void ResourcePool_InitLists(void);                                // InitNoteFreeList
void AudioNotePool_Clear(NotePool *pool);                         // NotePoolClear
void ResourcePool_AcquireEntries(NotePool *pool, s32 count);      // NotePoolFill
void func_8001AD74(AudioListItem *list, AudioListItem *item);     // AudioList_PushFront
void func_8001ADB4(AudioListItem *item);                          // AudioList_Remove
Note *func_8001ADE0(AudioListItem *list, s32 limit);              // FindNodeWithPrioLessThan
void func_8001AE60(Note *note, SequenceLayer *layer);             // NoteInitForLayer
void func_8001AFAC(Note *note, SequenceLayer *layer);             // NoteReleaseAndTakeOwnership
void AudioVoice_SetPendingRequest(Note *note, SequenceLayer *layer); // NoteReleaseAndTakeOwnership (decaying)
Note *func_8001B00C(NotePool *pool, SequenceLayer *layer);        // AllocNoteFromDisabled
Note *func_8001B058(NotePool *pool, SequenceLayer *layer);        // AllocNoteFromDecaying
Note *func_8001B0B0(NotePool *pool, SequenceLayer *layer);        // AllocNoteFromActive
Note *func_8001B1A8(NotePool *pool, SequenceLayer *layer);        // AllocNoteFromPool
Note *AudioVoice_AcquireForRequest(SequenceLayer *layer);         // AllocNote
void AudioVoicePool_Init(void);                                   // NoteInitAll

// ---- 1C2D0.c: effects (MM effects.c) ----------------------------------------------------------------------------
void AudioChannel_Update(SequenceChannel *channel, s32 recalculateVolume, s32 applyBend);
void AudioSequence_Update(SequencePlayer *seqPlayer);             // SequencePlayerProcessSound
f32 func_8001BA28(Portamento *portamento);                        // UpdatePortamento
s16 func_8001BA84(VibratoState *vib);                             // GetVibratoPitchChange
f32 AudioVibrato_Update(VibratoState *vib);                       // UpdateVibrato
void func_8001BCA4(Note *note);                                   // UpdatePortamentoAndVibrato
void AudioVibrato_Init(Note *note);                               // InitVibrato
void func_8001BDF0(Note *note);                                   // InitPortamento
void func_8001BE1C(AdsrState *adsr, EnvelopePoint *envelope, s16 *volOut); // InitAdsr
f32 AudioAdsr_Update(AdsrState *adsr);                            // UpdateAdsr

// ---- 1CDC0.c: sequence player (MM seqplayer.c) ------------------------------------------------------------------
s32 func_8001C1C0(u8 **arg0, u8 arg1);                            // GetScriptControlFlowArgument
s32 func_8001C228(SequencePlayer *player, SeqScriptState *state, s32 cmd, s32 cmd_arg); // HandleScriptFlowControl
void func_8001C404(SequenceChannel *channel);                     // InitSequenceChannel
s32 AudioChannel_AllocateLayer(SequenceChannel *channel, s32 index); // SeqChannelSetLayer
void AudioLayer_Disable(SequenceLayer *layer);                    // SeqLayerDisable
void func_8001C744(SequenceChannel *channel, s32 layerIndex);     // SeqLayerFree
void func_8001C794(SequenceChannel *channel);                     // SequenceChannelDisable
void func_8001C804(SequencePlayer *seqPlayer, u16 channelBits);   // SequencePlayerSetupChannels
void func_8001C8FC(SequencePlayer *seqPlayer, s32 channelBitsUnused); // SequencePlayerDisableChannels
void AudioChannel_StartScript(SequencePlayer *seqPlayer, u8 channelIndex, u8 *script); // SequenceChannelEnable
void func_8001CA14(SequencePlayer *seqPlayer);                    // SequencePlayerDisableAsFinished
void AudioSequence_Disable(SequencePlayer *seqPlayer);            // SequencePlayerDisable
void func_8001CB1C(AudioListItem *list, AudioListItem *item);     // AudioList_PushBack
void *func_8001CB5C(AudioListItem *list);                         // AudioList_PopBack
void AudioLayerPool_Init(void);                                   // InitLayerFreelist
u8 func_8001CC3C(u8 **arg0);                                      // ScriptReadU8
s16 func_8001CC50(u8 **arg0);                                     // ScriptReadS16
u16 func_8001CC88(u8 **arg0);                                     // ScriptReadCompressedU16
void AudioLayer_UpdateScript(SequenceLayer *layer);               // SeqLayerProcessScript
void AudioLayer_PrepareNote(SequenceLayer *layer);                // SeqLayerProcessScriptStep1
s32 func_8001CE70(SequenceLayer *layer, s32 sameSound);           // Step5
s32 func_8001CF5C(SequenceLayer *layer);                          // Step2
s32 func_8001D340(SequenceLayer *layer, s32 cmd);                 // Step4
s32 func_8001DA54(SequenceLayer *layer, s32 cmd);                 // Step3
void func_8001DE58(SequenceChannel *channel, u8 priority);        // SetChannelPriorities
u8 AudioChannel_ResolveInstrument(SequenceChannel *channel, u8 instId, Instrument **instOut, AdsrSettings *adsr);
void AudioChannel_SetProgram(SequenceChannel *channel, u8 instId); // SetInstrument
void func_8001DFD0(SequenceChannel *channel, u8 volume);          // SequenceChannelSetVolume
void func_8001DFF4(SequenceChannel *channel);                     // SequenceChannelProcessScript
void func_8001ED64(SequencePlayer *seqPlayer);                    // SequencePlayerProcessSequence
void Audio_UpdateSequencesAndNotes(s32 updateIndex);              // ProcessSequences
void func_8001F7A0(SequencePlayer *seqPlayer);                    // SkipForwardSequence
void func_8001F7F0(SequencePlayer *seqPlayer);                    // ResetSequencePlayer
void AudioSequence_AllocateChannels(s32 playerIndex);             // InitSequencePlayerChannels
void func_8001F9B0(SequencePlayer *seqPlayer);                    // InitSequencePlayer
void func_8001FA80(void);                                         // InitSequencePlayers

#endif
