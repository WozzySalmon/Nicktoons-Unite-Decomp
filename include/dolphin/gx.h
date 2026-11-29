#ifndef DOLPHIN_GX_H
#define DOLPHIN_GX_H

#include "toshi/TMatrix44.h"

// The part of Nintendo's GX library this unit needs. The library stays the
// original's code in main.dol; no descriptive names for its functions are
// known, so they are declared with their addresses.
//
// The GX FIFO is a memory-mapped register at 0xCC008000: every store sends
// one word to the graphics processor, so its data has to be volatile (a
// struct at 0xCC000000 with the register at 0x8000 makes ProDG use the
// original's "lis 0xcc01 / store -0x8000(r9)" addressing).
union GXFIFOData {
    TFLOAT m_fValue;
    TUINT32 m_uiValue;
};

struct GXFIFO {
    TUINT8 m_aUnk[0x8000]; // 0x0
    volatile GXFIFOData m_oData; // 0x8000
};

// The copy fn_7F2BA4B0 makes is a 3x4 matrix (0x30 bytes), not a TMatrix44.
struct TUnk30 {
    TFLOAT m_af[0xC];
};

void Unk7F2BA4B0(TUnk30 *a_pOut, const TMatrix44 *a_pMatrix) __asm__("fn_7F2BA4B0");
void fn_8003E4B8(const TUnk30 *a_pMatrix, TINT a_iType) __asm__("fn_8003E4B8");
void fn_8003972C() __asm__("fn_8003972C");
void fn_80038EA4(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_80038EA4");
void fn_80039764(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_80039764");
void fn_8003BE80(TINT a_iUnk) __asm__("fn_8003BE80");
void fn_8003A21C(TINT a_iUnk) __asm__("fn_8003A21C");
void fn_8003DAD4(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_8003DAD4");
void fn_8003D640(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_8003D640");
void fn_8003BEBC(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5, TINT a_iUnk6)
    __asm__("fn_8003BEBC");
void fn_8003AD0C(TINT a_iUnk) __asm__("fn_8003AD0C");
void fn_8003AAEC(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_8003AAEC");

#endif
