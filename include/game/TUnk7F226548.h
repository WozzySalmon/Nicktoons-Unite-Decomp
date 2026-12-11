#ifndef GAME_TUNK7F226548_H
#define GAME_TUNK7F226548_H

#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TVector4.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"
#include "game/TUnk7F221854Batch.h"
#include "game/TUnkBlockTable.h"

// A family of particle-system classes in .vmtext 0x7F221854-0x7F22C128: no
// TClass, no RTTI strings, a vtable pointer after the data (0x2C bytes in the
// base). The particles live in "paged" arrays: a table of up to 10 blocks,
// every block a power-of-two number of elements. When a table gives blocks
// back they go to a pool shared by every table of the same element type, and
// new blocks come from there. All names are address names.


// The base (constructor fn_7F221854, vtable lbl_800A5958, 20 slots; the
// slots without a body here are pure virtual).
class TUnk7F221854 {
public:
    TUnk7F221854() __asm__("__12TUnk7F221854");
    virtual ~TUnk7F221854();

    virtual TINT Unk1(TINT a_iUnk) __asm__("Unk7F2220B4__12TUnk7F221854i");           // slot 1: a_iUnk * 4
    virtual TUINT16 GetCount() __asm__("GetCount__12TUnk7F221854");               // slot 2
    virtual TINT Unk3() __asm__("Unk7F2220C4__12TUnk7F221854");                      // slot 3: 0
    virtual void SetUnk2(TUINT16 a_usUnk) __asm__("SetUnk2__12TUnk7F221854Us");    // slot 4
    virtual void SetCapacity(TINT a_iCount) __asm__("SetCount__12TUnk7F221854i");  // slot 5
    virtual TFLOAT Unk6() __asm__("Unk7F2220D4__12TUnk7F221854");                    // slot 6
    virtual void Unk7(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("Unk7F2220E0__12TUnk7F221854ff"); // slot 7
    virtual TBOOL IsVisible() __asm__("Unk7F222014__12TUnk7F221854");                // slot 8
    virtual void Unk9(TINT a_iUnk) __asm__("SetUnk24__12TUnk7F221854i");           // slot 9
    virtual TINT Unk10() __asm__("Unk7F2220E4__12TUnk7F221854");                     // slot 10: 0
    virtual void Unk11() = 0;                                        // slot 11
    virtual void Unk12() __asm__("Reset__12TUnk7F221854");                     // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta) = 0;                       // slot 13
    virtual void Unk14() = 0;                                        // slot 14
    virtual TBOOL IsType(const TString8 &a_rName) = 0;               // slot 15
    virtual TUnk7F221854 *Create() = 0;                              // slot 16
    virtual TINT GetType() = 0;                                      // slot 17
    virtual void *Unk18() __asm__("Unk7F2220EC__12TUnk7F221854");                    // slot 18: 0 (the effect classes return a list node)
    virtual void Unk19(void *a_pNode) __asm__("Unk7F2220F4__12TUnk7F221854");          // slot 19: ignores its argument (the effect classes take the list node)

    // Tests the sphere of radius a_fRadius round a_pvPosition against the
    // camera's frustum planes.
    TBOOL Unk7F222040(TFLOAT a_fRadius, const TVector4 *a_pvPosition) __asm__("IsVisible__12TUnk7F221854PC8TVector4f");

    // Texture coordinates of frame a_uiFrame of a sprite sheet laid out as
    // a_iLayout, into four corners (TUnk7F221854.h declares it too).
    void GetFrameUVs(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3, TUINT a_uiFrame, TINT a_iLayout) __asm__("fn_7F22190C");

    TUINT16 m_usCount;     // 0x0
    TUINT16 m_usUnk2;      // 0x2
    TUINT8 m_aUnk4[0xC];   // 0x4
    TVector4 m_vPosition;  // 0x10
    TINT m_iUnk20;         // 0x20
    TINT m_iUnk24;         // 0x24
    TINT m_iUnk28;         // 0x28
};

// The middle class (constructor __12TUnk7F2220F8, destructor fn_7F2221C4, vtable
// _vt.12TUnk7F2220F8): three paged arrays, for the positions, the ages and the
// colours of the particles.
class TUnk7F2220F8 : public TUnk7F221854 {
public:
    TUnk7F2220F8();
    virtual ~TUnk7F2220F8();

    virtual void SetCapacity(TINT a_iCount) __asm__("SetCount__12TUnk7F2220F8i"); // slot 5
    virtual void Unk7(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("Unk7F2220E0__12TUnk7F2220F8ff"); // slot 7
    virtual void Unk11() __asm__("fn_7F223528");                           // slot 11
    virtual void Unk12() __asm__("Reset__12TUnk7F2220F8");                 // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta) __asm__("fn_7F22338C");         // slot 13
    virtual void Unk14() __asm__("fn_7F22403C");                           // slot 14

    TUnkVec4Pages m_oPositions;   // 0x30
    TUnkFloatPages m_oAges;       // 0x40
    TUnkColourPages m_oColours;   // 0x50
    TFLOAT m_fUnk60;              // 0x60
    TFLOAT m_fUnk64;              // 0x64
    TFLOAT m_fUnk68;              // 0x68
    TINT m_iUnk6C;                // 0x6C
};

// The class of this unit (constructor fn_7F226548, vtable lbl_800A5E38, 28
// slots; "splash_particles"), 0x120 bytes.
class TUnk7F226548 : public TUnk7F2220F8 {
public:
    TUnk7F226548();
    virtual ~TUnk7F226548();

    virtual void SetCapacity(TINT a_iCount);              // slot 5
    virtual TBOOL IsVisible();                            // slot 8
    virtual void Unk11();          // slot 11
    virtual void Unk12();          // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta) __asm__("fn_7F228200"); // slot 13
    virtual TBOOL IsType(const TString8 &a_rName);        // slot 15
    virtual TUnk7F221854 *Create();                       // slot 16
    virtual TINT GetType();                               // slot 17
    virtual void SetUnk98(TFLOAT a_fUnk);                 // slot 20
    virtual void SetColourStart(const TVector4 &a_rColour); // slot 21
    virtual void SetColourEnd(const TVector4 &a_rColour); // slot 22
    virtual void SetFlag8(TBOOL a_bSet);                  // slot 23
    virtual void SetFlag(TUINT16 a_usFlag, TBOOL a_bSet); // slot 24
    virtual void SetFlag10(TBOOL a_bSet);                 // slot 25
    virtual void SetFlag20(TBOOL a_bSet);                 // slot 26
    virtual void SetUnkC0(TFLOAT a_fUnk);                 // slot 27

    void Spawn(TUINT a_uiFrom, TUINT a_uiTo) __asm__("fn_7F226A8C");
    // Inline in TUnk7F226548Inline.h; TSTRIPPED: the original has no copy.
    TBOOL IsFlagSet(TUINT16 a_usFlag) TSTRIPPED;

    TUnkVec4Pages m_oVelocities;  // 0x70
    TVector4 m_vDirection;        // 0x80
    TFLOAT m_fUnk90;              // 0x90
    TFLOAT m_fUnk94;              // 0x94
    TFLOAT m_fUnk98;              // 0x98
    TINT m_iUnk9C;                // 0x9C
    TVector4 m_vColourStart;      // 0xA0
    TVector4 m_vColourEnd;        // 0xB0
    TFLOAT m_fUnkC0;              // 0xC0
    TINT m_iUnkC4;                // 0xC4
    TFLOAT m_fUnkC8;              // 0xC8
    TUINT16 m_usUnkCC;            // 0xCC
    TUINT16 m_usUnkCE;            // 0xCE
    TFLOAT m_fUnkD0;              // 0xD0
    TFLOAT m_fUnkD4;              // 0xD4
    TFLOAT m_fUnkD8;              // 0xD8
    TFLOAT m_fUnkDC;              // 0xDC
    TFLOAT m_fUnkE0;              // 0xE0
    TFLOAT m_fUnkE4;              // 0xE4
    TFLOAT m_fUnkE8;              // 0xE8
    TINT m_iUnkEC;                // 0xEC
    TVector4 m_vUnkF0;            // 0xF0
    TVector4 m_vUnk100;           // 0x100
    TFLOAT m_fUnk110;             // 0x110
    TUINT16 m_usFlags;            // 0x114
    TUINT8 m_aUnk116[0xA];        // 0x116
};

#endif
