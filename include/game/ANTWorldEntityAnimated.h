#ifndef GAME_ANTWORLDENTITYANIMATED_H
#define GAME_ANTWORLDENTITYANIMATED_H

#include "game/ANTWorldEntity.h"
#include "toshi/TEvent.h"

class TPString8;
class AAnimatableObject;

class AConsoleVar;
class AParticleSystemGeneric;
class TUnk7F022F6C;

// A world entity with an animated model (0x150 bytes). The actors
// (AActorCarl...) and ANTCharEntity derive from it. Its main vtable is
// _vt.22ANTWorldEntityAnimated: the slots below are the ones whose function
// differs from ANTWorldEntity's (slot numbers as in ANTWorldEntity.h;
// tools/vtdiff.py lists them), then its nine new slots, 72-80. Its code is
// in src/game/ANTWorldEntityAnimated.cpp.
class ANTWorldEntityAnimated : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    // An entity attached to one of the model's bones (slot 74).
    struct Attachment {
        ANTWorldEntity *m_pEntity; // 0x0
        TINT m_iBone;              // 0x4
    };
    // A particle effect playing at one of the model's bones (slot 78).
    struct Particles {
        TUINT32 m_uiName;                  // 0x0: the effect name's hash
        AParticleSystemGeneric *m_pSystem; // 0x4
        TINT m_iBone;                      // 0x8: -1 for the entity itself
    };

    ANTWorldEntityAnimated();
    ANTWorldEntityAnimated(const TPString8 &a_rName);
    virtual ~ANTWorldEntityAnimated(); // slot 1

    // Model callback installed by AActor: r3 is the entity, which is passed
    // on to Unk7F084EF4.
    static TBOOL Unk7F084F6C(void *a_pCaller, void *a_pOwner, void *a_pData);
    // The model's event: 0 shows the entity (slot 19), 1 hides it.
    TBOOL Unk7F084EF4(void *a_pOwner, void *a_pData);

    // The sequence events: 4 plays an animation, 10 runs a command.
    virtual TBOOL Unk5(TINT a_iEvent, void *a_pEvent); // slot 5
    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual TBOOL Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk); // slot 7
    // Detaches the entity attached at a bone.
    virtual void Unk7F23A160(ANTWorldEntity *a_pEntity); // slot 10
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual TINT Unk7F084614(); // slot 17
    // Passes its argument on to the object at 0xD0 (fn_7F021188).
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18
    // The visibility test against the view planes (a_iCount TVector4s).
    // Doesn't match yet (src/game/ANTWorldEntityAnimated.cpp).
    virtual void Unk7F083414(void *a_pPlanes, TINT a_iCount) __asm__("fn_7F08568C"); // slot 20
    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F084620(TFLOAT a_fUnk); // slot 23
    // Reads "Model", "Animation" and "Speed" from the properties.
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F084654(); // slot 35
    virtual void Unk7F084708(); // slot 55

    virtual void Unk7F086BE0(AAnimatableObject *a_pAnim = TNULL); // slot 72
    virtual void Unk7F085164(const TVector4 &a_rcDirection); // slot 73: ACrocker passes a temporary
    // Attaches a_pEntity at the bone a_szBone (at most two); TTRUE if it did.
    virtual TBOOL Unk7F0860B8(const TCHAR *a_szBone, ANTWorldEntity *a_pEntity); // slot 74
    virtual void Unk7F086A10(); // slot 75
    // The sequence animation's update; TTRUE when it is over.
    virtual TBOOL Unk7F085EEC(void *a_pEvent); // slot 76
    virtual void Unk7F086BE8(TVector4 &a_rOut); // slot 77
    // Starts a particle effect at a bone (at most five); TTRUE if it did.
    virtual TBOOL Unk7F086538(const TCHAR *a_szName, const TCHAR *a_szBone) __asm__("fn_7F086538"); // slot 78: doesn't match yet
    // Stops the particle effects called a_szName.
    virtual void Unk7F0867E8(const TCHAR *a_szName); // slot 79
    // Moves the attached entities and particle effects to their bones.
    virtual void Unk7F086264() __asm__("fn_7F086264"); // slot 80

    // "entity_show_anims" and "entity_render_skel"; no code reads them.
    static AConsoleVar cvShowAnims;
    static AConsoleVar cvRenderSkel;

    // Inline: called on a derived object it adjusts `this` to this base on
    // its own, which AGoddardISD's constructor needs (GCSE copies the
    // adjusted pointer between the calls). TSTRIPPED and defined after the
    // class: this unit emits the vtable, so an in-class inline member gets
    // an out-of-line copy here that the original doesn't have.
    AAnimatableObject *GetAnimatable() const TSTRIPPED;

    // Split out of the 0xD0 pad for AActorPatrick: its slot 86 calls
    // fn_7F020D04 and fn_7F020E64 on the object at 0xD0.
    AAnimatableObject *m_pAnimD0;   // 0xD0
    TGenericListener m_oListenerD4; // 0xD4..0xE7: the model's animation events
    TUnk7F022F6C *m_pUnkE8;         // 0xE8: the animation "Animation" names (AWorldPropAnimated plays it)
    TPString8 m_strUnkEC;           // 0xEC: "Animation"; APropGeneratorMain passes it to PlayAnimation
    TINT m_iUnkF0;                  // 0xF0: the sequence animation plays until stopped
    TINT m_iUnkF4;                  // 0xF4: the sequence animation's loops left
    TUnk7F022F6C *m_pUnkF8;         // 0xF8: the sequence animation
    TINT m_iNumAttachments;         // 0xFC
    Attachment m_aAttachments[2];   // 0x100
    TINT m_iNumParticles;           // 0x110
    Particles m_aParticles[5];      // 0x114..0x14F
};

// Inline: the original emits them after the static initialiser, with the
// 1.0f last in the unit's .rodata.
inline void ANTWorldEntityAnimated::Unk7F086BE0(AAnimatableObject *a_pAnim) { m_pAnimD0 = a_pAnim; }

inline void ANTWorldEntityAnimated::Unk7F086BE8(TVector4 &a_rOut) { a_rOut.Set(0.0f, 0.0f, 0.0f, 1.0f); }

inline AAnimatableObject *ANTWorldEntityAnimated::GetAnimatable() const { return m_pAnimD0; }

#endif
