#ifndef DOLPHIN_GX_H
#define DOLPHIN_GX_H

#include "toshi/TMatrix44.h"

class TTextureResourceHAL;

// The 4-byte register block the GX texture helpers receive in r3. Callers
// pass the texture object and its sub-blocks at 0x20, 0x48 and 0x54.
struct GXTexObj {
    TUINT32 m_uiReg; // 0x0
};

// The part of Nintendo's GX library this unit needs. The library stays the
// original's code in main.dol; no descriptive names for its functions are
// known, so they are declared with their addresses.
//
// The GX FIFO is a memory-mapped register at 0xCC008000: every store sends
// one word to the graphics processor, so its data has to be volatile. The game
// reaches it through a symbol, not a constant address: only then does GCC know
// that a store to it can't change the stack, which decides the instruction
// order in TViewport::BeginSKU. Nintendo's headers call it GXWGFifo and leave
// the address to the linker; `.set` gives it to the assembler instead, so our
// objects hold the plain address (lis 0xcc01, store -0x8000), like the original.
// Of unknown length, since ProDG reaches objects of up to 8 bytes through r13.
union GXFIFOData {
    TFLOAT m_fValue;
    TUINT32 m_uiValue;
};

asm(".set GXWGFifo, 0xCC008000");
extern volatile GXFIFOData GXWGFifo[];

static inline void GXPosition3f32(const TFLOAT a_fX, const TFLOAT a_fY, const TFLOAT a_fZ)
{
    GXWGFifo[0].m_fValue = a_fX;
    GXWGFifo[0].m_fValue = a_fY;
    GXWGFifo[0].m_fValue = a_fZ;
}

static inline void GXColor1u32(const TUINT32 a_uiColour)
{
    GXWGFifo[0].m_uiValue = a_uiColour;
}

static inline void GXTexCoord2f32(const TFLOAT a_fS, const TFLOAT a_fT)
{
    GXWGFifo[0].m_fValue = a_fS;
    GXWGFifo[0].m_fValue = a_fT;
}

// The copy MakeGXMatrix makes is a 3x4 matrix (0x30 bytes, GX's Mtx), not a
// TMatrix44. The skin shader's transposed copy indexes it by row and column.
struct TGXMatrix {
    TFLOAT m_af[3][4];
};

void MakeGXMatrix(TGXMatrix *a_pOut, const TMatrix44 *a_pMatrix);
void Unk8003E4B8(const TGXMatrix *a_pMatrix, TINT a_iType) __asm__("fn_8003E4B8");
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

void Bind(void *a_pTexture, TINT a_iUnk1, TINT a_iUnk2);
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
void Unk8003C440(GXTexObj *a_pTexture, TUINT8 *a_pData, TUINT16 a_uiW, TUINT16 a_uiH, TUINT a_uiType, TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3) __asm__("fn_8003C440");
void Unk8003C814(GXTexObj *a_pTexture, TINT a_iFlag) __asm__("fn_8003C814");
void Unk8003D754(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5) __asm__("fn_8003D754");
void Unk8003A2EC() __asm__("fn_8003A2EC");
void Unk8003A67C() __asm__("fn_8003A67C");
void Unk8003E58C(const TFLOAT *a_pUnk, TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_8003E58C");
void Unk8003BC28(void *a_pOut, const void *a_pValue) __asm__("fn_8003BC28");
// The same three GX colour calls declared with the colour passed by value,
// as the SDK has them (the effects shader's render copies the colour to the
// stack before each call; the other callers' code passes a pointer).
struct GXLightObj {
    TUINT32 m_auiUnk[0x10];
};
void Unk8003BC28(GXLightObj *a_pLight, GXColor a_oColour) __asm__("fn_8003BC28");
void Unk8003BCB0(TINT a_iChannel, GXColor a_oColour) __asm__("fn_8003BCB0");
void Unk8003BD98(TINT a_iChannel, GXColor a_oColour) __asm__("fn_8003BD98");
void Unk8003D824(TINT a_iRegister, GXColor a_oColour) __asm__("fn_8003D824");
void Unk8003BC18(void *a_pOut, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("fn_8003BC18");
void Unk8003BC34(void *a_pOut, TINT a_iUnk) __asm__("fn_8003BC34");
void Unk8001FA6C(void *a_pOut, const void *a_pData) __asm__("fn_8001FA6C");
void Unk80015744(void *a_pData, TUINT a_uiSize) __asm__("fn_80015744");
void Unk8003E508(const TGXMatrix *a_pData, TINT a_iUnk) __asm__("fn_8003E508");

void Unk800156E8(void *a_pData, TUINT a_uiSize) __asm__("fn_800156E8");
void Unk8003C1F4(void *a_pTexture, void *a_pData, TUINT16 a_uiW, TUINT16 a_uiH, TUINT a_uiType, TUINT a_ui0, TUINT a_ui1, TUINT a_ui2) __asm__("fn_8003C1F4");
void Unk8003C488(void *a_pTexture, TUINT a_ui0, TUINT a_ui1, TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4) __asm__("fn_8003C488");
void Unk8003C7DC(void *a_pOut, void *a_pData, TUINT a_ui0, TUINT16 a_ui1) __asm__("fn_8003C7DC");
void Unk8003C788(void *a_pTexture, TUINT a_iUnk) __asm__("fn_8003C788");
void Unk8003D93C(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2) __asm__("fn_8003D93C");
void Unk8003D984(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4) __asm__("fn_8003D984");
void Unk8003E340(void *a_pOut, TUINT a_uiFlag) __asm__("fn_8003E340");
// Nintendo's video mode description (GXRenderModeObj), with only the
// sizes the game reads.
struct GXRenderModeObj {
    TUINT32 viTVmode;    // 0x0
    TUINT16 fbWidth;     // 0x4
    TUINT16 efbHeight;   // 0x6
    TUINT16 xfbHeight;   // 0x8
    TUINT8 m_aUnkA[0x36]; // 0xA
};

#endif
