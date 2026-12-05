#ifndef GAME_TUNK7F057970_H
#define GAME_TUNK7F057970_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

class TResource;
class TShader;
class TTRB;

// The sky file's "Main" record: two texture names, the dome's two sizes,
// its rows and columns and eight packed colours.
class TUnk7F057970File {
public:
    const TCHAR *m_szName0; // 0x0
    const TCHAR *m_szName1; // 0x4
    TFLOAT m_fUnk08;        // 0x8
    TFLOAT m_fUnk0C;        // 0xC
    TUINT8 m_ucUnk10;       // 0x10: columns
    TUINT8 m_ucUnk11;       // 0x11: rows
    TUINT8 m_aucColours[8][4]; // 0x12
};
class ASysMaterial;
class TUnk7F05A510;

// The sky (0x1B0 bytes) the render manager (TUnk7F055728) owns at 0x4C; its
// four texture names are "data/sky/skysunny.ppm", "skylrain.ppm",
// "skyhrain.ppm" and "skyheat.ppm". vtable at 0x1A8. The constructor is
// fn_7F057970 and the destructor fn_7F057C4C (game/Unk7F055728.cpp); the
// object is 8-aligned (its size is 0x1B0).
class TUnk7F057970 {
public:
    TUnk7F057970() __asm__("fn_7F057970");
    void Unk7F0593E4() __asm__("fn_7F0593E4");
    TBOOL Unk7F0592D4(TFLOAT a_fDeltaTime) __asm__("fn_7F0592D4");
    void Unk7F058B70(const TVector4 *a_pRow0, const TVector4 *a_pRow1, const TVector4 *a_pRow2,
                     const TVector4 *a_pRow3, TINT a_iMaterial) __asm__("fn_7F058B70");
    void Unk7F05954C(TINT a_iMaterial) __asm__("fn_7F05954C");
    void Unk7F0587AC() __asm__("fn_7F0587AC");
    inline void FillDome(const TVector4 *a_pRow0, const TVector4 *a_pRow1, const TVector4 *a_pRow2, const TVector4 *a_pRow3);
    void Unk7F059A40() __asm__("fn_7F059A40");
    void Unk7F05949C() __asm__("fn_7F05949C");
    void Unk7F059058(TFLOAT a_fTime, const TMatrix44 *a_pTarget0, const TMatrix44 *a_pTarget1, TINT a_iState) __asm__("fn_7F059058");
    void Init(const TCHAR *a_szPath) __asm__("fn_7F057E34");

    TINT m_iUnk00; // the number of resources in m_ppUnk120
    TINT m_iUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TMatrix44 m_oUnk20;  // 0x20: every element 0.0f at first
    TMatrix44 m_oUnk60;  // 0x60: a copy of 0x20
    TMatrix44 m_oUnkA0;  // 0xA0: a copy of 0x60
    TMatrix44 m_oUnkE0;  // 0xE0: a copy of 0xA0
    TResource **m_ppUnk120; // 0x120: m_iUnk00 resources, freed in the destructor
    TResource *m_pUnk124;
    ASysMaterial *m_pUnk128;
    ASysMaterial *m_apUnk12C[4];
    TUnk7F05A510 *m_apUnk13C[4]; // reference counted
    TINT m_aiUnk14C[4];
    TString8 m_astrSky[4]; // 0x15C
    TVector3 *m_pUnk18C; // 0x18C: the dome's vertices (rows * columns, 0xC bytes each)
    TFLOAT m_fUnk190;
    TFLOAT m_fUnk194;
    TINT m_iUnk198;
    TINT m_iUnk19C;
    TTRB *m_pUnk1A0;
    TUnk7F057970File *m_pUnk1A4; // 0x1A4: the "Main" symbol of the sky file
    virtual ~TUnk7F057970();
} __attribute__((aligned(8)));

#endif
