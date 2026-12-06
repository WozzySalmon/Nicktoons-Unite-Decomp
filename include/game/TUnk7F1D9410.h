#ifndef GAME_TUNK7F1D9410_H
#define GAME_TUNK7F1D9410_H

#include "toshi/Defines.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include "toshi/TSingleton.h"
#include "game/TUnk7F1E4F50.h"
#include "game/AParticleEmitter.h"
#include "game/AModelInstance.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "game/TUnk7F1F6E64.h"

class ANTWorldEntity;
class TString8;

// One 0x30-byte element of the list the singleton at lbl_80195D40 keeps. Its
// constructor is fn_7F1D8D04 (unit game/Unk7F1D8960.cpp, still original code),
// which links the list head to itself and loads the shared model.
class TUnk7F1D8D04 {
public:
    TUnk7F1D8D04(void *a_pOwner, TFLOAT a_fUnk);
    void Unk7F1D8D90() __asm__("fn_7F1D8D90");
    // Clears the shared model pointer (lbl_80195D38).
    static void Unk7F1D8D84();

    TUnk7F1D8D04 *m_pUnk0; // 0x0
    TUnk7F1D8D04 *m_pUnk4; // 0x4: points to the element itself
    TUnk7F1D8D04 *m_pUnk8; // 0x8: points to the element itself
    void *m_pOwner;        // 0xC: the entity the marker follows
    AParticle *m_pParticle; // 0x10: the marker's particle, while there is one
    TFLOAT m_fUnk14;       // 0x14: the particle's size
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
void Unk7F07F95C(TINT a_iKey, TVector4 *a_pColour) __asm__("Unk7F07F95C__13ANTCharEntityR8TVector4");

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
    // Unk7F1D9898 with row 2 (AGorillaBehaviour passes its owner).
    void Unk7F1D9870(TINT a_iKey);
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

// The base of the 0x24-byte particle effects (an emitter system and a second
// system made from two pooled names). The vtable has the destructor, Init
// (fn_7F1DAD54) and Update (fn_7F1DAF50, which re-randomises the particle's
// size between the two limits at 0x0 and 0x4).
class TUnk7F1DAB10 {
public:
    TUnk7F1DAB10();
    TUnk7F1DAB10(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName);
    virtual ~TUnk7F1DAB10() {}
    virtual void Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection, TINT a_iMode);
    virtual void Update(TFLOAT a_fDeltaTime);

    void Set(const TPString8 &a_rName1, const TPString8 &a_rName2, TFLOAT a_fMin, TFLOAT a_fMax);
    void Set(const TPString8 &a_rName1, TFLOAT a_fMin, TFLOAT a_fMax);
    void SetPosition(const TVector4 &a_rPosition);
    void SetDirection(const TVector4 &a_rDirection);
    void Stop();

    TFLOAT m_fMin;                   // 0x0
    TFLOAT m_fMax;                   // 0x4
    AParticle *m_pParticle;          // 0x8
    AParticleSystemGeneric *m_pSystem;  // 0xC
    AParticleSystemGeneric *m_pSystem2; // 0x10
    TINT m_iFlip;                    // 0x14
    TPString8 m_oName1;              // 0x18
    TPString8 m_oName2;              // 0x1C
};

// A pulsing version (vtable lbl_8009AFB8): its size swings over a period.
class TUnk7F1DB0E0 : public TUnk7F1DAB10 {
public:
    TUnk7F1DB0E0(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName, TFLOAT a_fPeriod);
    virtual ~TUnk7F1DB0E0() {}
    // Not a virtual: the vtable lbl_8009AFB8 keeps the base's Init (fn_7F1DAD54).
    void Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection);
    virtual void Update(TFLOAT a_fDeltaTime);

    TFLOAT m_fPeriod; // 0x24
    TFLOAT m_fPhase;  // 0x28
};

// The 0xC0-byte beam effect (AGoddardISD embeds one at 0x430 and APlankton two;
// include/game/TUnk80195D40.h describes the same object under another
// name). Three rows of two models, two animated values, a
// particle effect at 0x44 and two particle systems at 0x74 and 0x78.
class TUnk7F1DC898Beam {
public:
    TUnk7F1DC898Beam();
    ~TUnk7F1DC898Beam();
    void Unk7F1DC960(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    void Unk7F1DCDE4(const TVector4 &a_rStart, const TVector4 &a_rEnd);
    void Unk7F1DD090(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);
    void Unk7F1DD554(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);
    void Unk7F1DD880();
    void Unk7F1DD8F0();
    void Unk7F1DD960();
    void Unk7F1DDA30();

    TBOOL IsUnk6CSet() const { return m_iUnk6C != 0; }
    void SetOwner(void *a_pOwner) { m_pOwner = a_pOwner; }

    void *m_pOwner;                      // 0x0
    TRef<AModelInstance> m_aoModels[3][2]; // 0x4
    TUnk7F1F6E64 m_aoValues[2];          // 0x1C
    TUnk7F1DAB10 m_oEffect;              // 0x44
    TINT m_iCount;                       // 0x68: the rows in use
    TINT m_iUnk6C;                       // 0x6C
    TFLOAT m_fUnk70;                     // 0x70
    AParticleSystemGeneric *m_pSystem74; // 0x74
    AParticleSystemGeneric *m_pSystem78; // 0x78
    TFLOAT m_fUnk7C;                     // 0x7C
    TFLOAT m_fUnk80;                     // 0x80
    TFLOAT m_fUnk84;                     // 0x84
    TUINT8 m_aUnk88[8];                  // 0x88..0x8F
    TVector4 m_vUnk90;                   // 0x90
    TVector4 m_vUnkA0;                   // 0xA0
    TINT m_iUnkB0;                       // 0xB0
    TUINT8 m_aUnkB4[0xC];                // 0xB4..0xBF
};

// One of the four slots of TUnk7F1DF694: an id (0 when free) and the particle.
struct TUnk7F1DF694Slot {
    TINT m_iId;           // 0x0
    AParticle *m_pParticle; // 0x4

    TUnk7F1DF694Slot() {}
};

// Four coloured particles that can be switched on and off by id (vtable
// lbl_8009B488, inline destructor 0x7F1DFEB0).
class TUnk7F1DF694 {
public:
    TUnk7F1DF694();
    virtual ~TUnk7F1DF694();
    void Unk7F1DF6DC(AParticle *a_pParticle, TINT a_iCharacter);
    void Unk7F1DF754(TINT a_iSlot, ANTWorldEntity *a_pEntity, TINT a_iCharacter);
    void Unk7F1DF8B0();
    void Unk7F1DF864(TINT a_iSlot);
    void Unk7F1DFD80(TINT a_iOn);
    void Unk7F1DFDFC(TINT a_iId, TINT a_iOn);

    TUnk7F1DF694Slot m_aSlots[4]; // 0x0
    AParticleEmitter *m_pEmitter; // 0x20: the "Unk7F1DF754" emitter, made on first use
    TINT m_iOn;                   // 0x24
};

// The aiming effect AWeaponShrinkGun keeps five of (include/game/TUnk7F1DDAA8.h
// describes it by offsets): three rows of two models, two animated values, a
// target at 0x40 and a particle effect at 0x44.
class TUnk7F1DDAA8Aim {
public:
    TUnk7F1DDAA8Aim();
    ~TUnk7F1DDAA8Aim();
    void Unk7F1DDB58(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                     TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    void Unk7F1DDF50(const TVector4 &a_rPos, ANTWorldEntity *a_pTarget);
    void Unk7F1DE254(const TVector4 &a_rPos, TFLOAT a_fDeltaTime);
    void Unk7F1DE668(const TVector4 &a_rPos, TFLOAT a_fDeltaTime);
    void Unk7F1DE964();
    TBOOL IsAiming() const { return m_iUnk6C != 0; }

    TRef<AModelInstance> m_aoModels[3][2]; // 0x0
    TUnk7F1F6E64 m_aoValues[2];            // 0x18
    ANTWorldEntity *m_pTarget;             // 0x40
    TUnk7F1DAB10 m_oEffect;                // 0x44
    TINT m_iCount;                         // 0x68
    TINT m_iUnk6C;                         // 0x6C
    TFLOAT m_fUnk70;                       // 0x70
    TUINT8 m_aUnk74[4];                    // 0x74
    TFLOAT m_fUnk78;                       // 0x78
    TINT m_iUnk7C;                         // 0x7C
    TVector4 m_vUnk80;                     // 0x80
};

// The effect of the same shape with its particle effect at 0x50 (constructor
// fn_7F1DE9D0).
class TUnk7F1DE9D0 {
public:
    TUnk7F1DE9D0();
    ~TUnk7F1DE9D0();
    void Unk7F1DEA7C(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                     TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    void Unk7F1DEE74(const TVector4 &a_rStart, const TVector4 &a_rEnd);
    void Unk7F1DEEFC();
    void Unk7F1DF154(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);
    void Unk7F1DF410(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);

    TRef<AModelInstance> m_aoModels[3][2]; // 0x0
    TUnk7F1F6E64 m_aoValues[2];            // 0x18
    TVector4 m_vUnk40;                     // 0x40
    TUnk7F1DAB10 m_oEffect;                // 0x50
    TINT m_iCount;                         // 0x74
    TINT m_iUnk78;                         // 0x78
    TFLOAT m_fUnk7C;                       // 0x7C
    TUINT8 m_aUnk80[4];                    // 0x80
    TFLOAT m_fUnk84;                       // 0x84
    TUINT8 m_aUnk88[8];                    // 0x88
    TVector4 m_vUnk90;                     // 0x90
};

#endif
