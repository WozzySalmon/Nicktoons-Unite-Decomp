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
void Unk8003E4B8(const TUnk30 *a_pMatrix, TINT a_iType) __asm__("fn_8003E4B8");
void Unk8003972C() __asm__("fn_8003972C");
void Unk80038EA4(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_80038EA4");
void Unk80039764(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_80039764");
void Unk8003BE80(TINT a_iUnk) __asm__("fn_8003BE80");
void Unk8003A21C(TINT a_iUnk) __asm__("fn_8003A21C");
void Unk8003DAD4(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_8003DAD4");
void Unk8003D640(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_8003D640");
void Unk8003BEBC(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5, TINT a_iUnk6)
    __asm__("fn_8003BEBC");
void Unk8003AD0C(TINT a_iUnk) __asm__("fn_8003AD0C");
void Unk8003AAEC(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_8003AAEC");

void Unk7F2B4AC8(void *a_pTexture, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F2B4AC8");
void Unk80039F9C(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5)
    __asm__("fn_80039F9C");
void Unk8003BCB0(TINT a_iUnk, const void *a_pValue) __asm__("fn_8003BCB0");
void Unk8003BD98(TINT a_iUnk, const void *a_pValue) __asm__("fn_8003BD98");
void Unk8003DA04(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_8003DA04");
void Unk8003DC70(TINT a_iUnk) __asm__("fn_8003DC70");
void Unk8003DFD0(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_8003DFD0");
void Unk8003E024(TINT a_iUnk) __asm__("fn_8003E024");
void Unk8003E07C(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_8003E07C");
void Unk8003E0B0(TINT a_iUnk) __asm__("fn_8003E0B0");
void Unk8003E558(TINT a_iUnk) __asm__("fn_8003E558");

void Unk80039F48(TINT a_iUnk0, const void *a_pUnk1, TINT a_iUnk2) __asm__("fn_80039F48");
void Unk8003DEAC(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_8003DEAC");
void Unk8003E1E4(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_8003E1E4");

// The fog call (both of the original's callers pass r3, f1-f4 and the
// address of a 4-byte copy in r4): GX's GXSetFog(type, startz, endz, nearz,
// farz, colour), with the colour struct passed by value.
struct GXColor {
    TUINT8 r, g, b, a;
};
void Unk8003DC98(TINT a_iType, TFLOAT a_fStartZ, TFLOAT a_fEndZ, TFLOAT a_fNearZ, TFLOAT a_fFarZ, GXColor a_oColour)
    __asm__("fn_8003DC98");

void Unk80039F8C() __asm__("fn_80039F8C");
void Unk8003D6CC(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_8003D6CC");
void Unk8003D754(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5)
    __asm__("fn_8003D754");
void Unk8003D710(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4)
    __asm__("fn_8003D710");
void Unk8003D7BC(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5)
    __asm__("fn_8003D7BC");
void Unk8003D824(TINT a_iUnk, const void *a_pColour) __asm__("fn_8003D824");
void Unk8003E2D0(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_8003E2D0");
void Unk8003E870(TINT a_iUnk) __asm__("fn_8003E870");
void Unk80015714(void *a_pData, TUINT a_uiSize) __asm__("fn_80015714");
void Unk8003A2EC() __asm__("fn_8003A2EC");
void Unk8003BC28(void *a_pOut, const void *a_pValue) __asm__("fn_8003BC28");
void Unk8003BC18(void *a_pOut, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("fn_8003BC18");
void Unk8003BC34(void *a_pOut, TINT a_iUnk) __asm__("fn_8003BC34");
void Unk8001FA6C(void *a_pOut, const void *a_pData) __asm__("fn_8001FA6C");
void Unk80015744(void *a_pData, TUINT a_uiSize) __asm__("fn_80015744");
void Unk8003E508(const TUnk30 *a_pData, TINT a_iUnk) __asm__("fn_8003E508");

#endif
