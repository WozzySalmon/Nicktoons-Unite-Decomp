#ifndef GAME_AGODDARDISDDATA_H
#define GAME_AGODDARDISDDATA_H

#include "toshi/Defines.h"

class TTRB;

// The object the sdata pointer at 0x80195B4C points at: the schedule reads
// the pointer at +4, Goddard's behaviour the one at +8, and its slot 29
// the one at +0. The float block behind each pointer is 0x34 bytes.
// Index = offset / 4: the schedule reads [0..2], slot 29 [1], slot 39 [4]
// and [11], slot 33 [4]/[6]/[10], and slot 60 [0..2]/[5..7]/[10..12].
struct AGoddardISDData {
    TFLOAT m_afUnk0[0xF]; // 0x00..0x38 (AGoddardISD::TraceBeam reads 0x38)
};

struct AGoddardISDTuning {
    TINT m_iUnk00;          // 0x00
    TFLOAT m_afUnk04[0xC];  // 0x04..0x30
};

struct AGoddardISDTables {
    AGoddardISDTuning *m_pTuning;   // 0x00
    AGoddardISDData *m_pWaitTimes;   // 0x04
    AGoddardISDData *m_pRanges;   // 0x08
};

extern AGoddardISDTables *g_pGoddardISDData;

// The file they come from and its name (game/AGoddardISDData.cpp).
extern TTRB *g_pGoddardISDDataTRB;
extern const TCHAR *g_szGoddardISDDataFile;

#endif
