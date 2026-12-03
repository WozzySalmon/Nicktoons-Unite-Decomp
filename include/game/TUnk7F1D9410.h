#ifndef GAME_TUNK7F1D9410_H
#define GAME_TUNK7F1D9410_H

#include "toshi/Defines.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include "toshi/TSingleton.h"
#include "game/TUnk7F1E4F50.h"
#include "game/AParticleEmitter.h"
#include "game/AModelInstance.h"

// One 0x30-byte element of the list the singleton at lbl_80195D40 keeps. Its
// constructor is fn_7F1D8D04 (unit game/Unk7F1D8960.cpp, still original code),
// which links the list head to itself and loads the shared model.
class TUnk7F1D8D04 {
public:
    TUnk7F1D8D04(void *a_pOwner, TFLOAT a_fUnk) __asm__("fn_7F1D8D04");
    void Unk7F1D8D90() __asm__("fn_7F1D8D90");
    // Clears the shared model pointer (lbl_80195D38).
    static void Unk7F1D8D84() __asm__("fn_7F1D8D84");

    TUnk7F1D8D04 *m_pUnk0; // 0x0
    TUnk7F1D8D04 *m_pUnk4; // 0x4: points to the element itself
    TUnk7F1D8D04 *m_pUnk8; // 0x8: points to the element itself
    void *m_pOwner;        // 0xC
    TINT m_iUnk10;         // 0x10
    TFLOAT m_fUnk14;       // 0x14
    TVector4 m_vUnk20 __attribute__((aligned(16))); // 0x20
};

// The object lbl_80195D40 points to (constructor fn_7F1D9410). It keeps a list
// of TUnk7F1D8D04 at 0x4 and has a virtual destructor.
class TUnk7F1D9410 : public TSingleton<TUnk7F1D9410> {
public:
    TUnk7F1D9410();
    virtual ~TUnk7F1D9410();
    void Unk7F1D947C(void *a_pOwner, TFLOAT a_fUnk);
    void Unk7F1D94B8();
    void Unk7F1D9558();

    T2DynamicVector<TUnk7F1D8D04> m_oList;  // 0x4
};

// Looks up the colour of the effect with the key a_iKey (the name is unknown).
void Unk7F07F95C(TINT a_iKey, TVector4 *a_pColour) __asm__("fn_7F07F95C");

// One of the six 0x124-byte phase glow effects of TUnk7F1D9754 (constructor
// fn_7F1D9EBC). The unit is original code still; only what the manager reads
// is named. A glow is free when its timer at 0x4 has run out.
class TUnk7F1D9EBC {
public:
    TUnk7F1D9EBC();
    virtual ~TUnk7F1D9EBC();
    void Unk7F1DA1A4(TINT a_iKey);
    void Unk7F1DA2C8();
    void Unk7F1DA328(TFLOAT a_fDeltaTime) __asm__("fn_7F1DA328");
    void Unk7F1DA56C();

    TINT m_iKey;                // 0x0
    TFLOAT m_fTimer;            // 0x4
    TUnk7F1E4F50 m_oUnk08;      // 0x8
    TUnk7F1E4F50 m_oUnk4C;      // 0x4C
    TUnk7F1E4F50 m_oUnk90;      // 0x90
    TUnk7F1E4F50 m_oUnkD4;      // 0xD4
    AModelInstance *m_apModels[2]; // 0x118: "fx_phaseglow" and "fx_phaseglowadd"
};

// One of the sixteen 0xA8-byte ring effects (four rows of four) of
// TUnk7F1D9754 (constructor fn_7F1DA5E4). It is free when its timer at 0x14
// has run out.
class TUnk7F1DA5E4 {
public:
    TUnk7F1DA5E4();
    TINT Unk7F1DA820(TFLOAT a_fDeltaTime);
    void Unk7F1DA6C0(TINT a_iKey, AParticle *a_pUnk1, AParticle *a_pUnk2, AParticle *a_pUnk3, TFLOAT a_fUnk);
    void Unk7F1DA7D0();
    void Unk7F1DAA84();

    TINT m_iKey;            // 0x0
    AParticle *m_apUnk04[3]; // 0x4
    TFLOAT m_fUnk10;        // 0x10
    TFLOAT m_fTimer;        // 0x14
    TFLOAT m_fUnk18;        // 0x18
    TUnk7F1E4F50 m_oUnk1C;  // 0x1C
    TUnk7F1E4F50 m_oUnk60;  // 0x60
    TFLOAT m_fUnkA4;        // 0xA4: the scale Unk7F1DA6C0 is given
};

// The object lbl_80195D48 points to (constructor fn_7F1D9754): six glows, then
// four rows of four rings, and the pointers to the emitters in use.
class TUnk7F1D9754 : public TSingleton<TUnk7F1D9754> {
public:
    TUnk7F1D9754();
    virtual ~TUnk7F1D9754();
    void Unk7F1D9818(TINT a_iKey);
    void Unk7F1D9898(TINT a_iKey, TINT a_iRow, TINT a_bUnk);
    void Unk7F1D9B38(TFLOAT a_fDeltaTime);
    void Unk7F1D9C68();
    TUnk7F1D9EBC *Unk7F1D9CE4();
    TUnk7F1DA5E4 *Unk7F1D9D18(TINT a_iRow);
    TUnk7F1D9EBC *Unk7F1D9D60(TINT a_iKey);
    TUnk7F1DA5E4 *Unk7F1D9DA0(TINT a_iKey, TINT a_iRow);

    AParticleEmitter *m_apUnk04[4]; // 0x4
    AParticleEmitter *m_pUnk14;   // 0x14
    TUnk7F1D9EBC m_aGlows[6];     // 0x18
    TUnk7F1DA5E4 m_aRings[4][4];  // 0x6F0
};

#endif
