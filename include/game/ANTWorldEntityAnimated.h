#ifndef GAME_ANTWORLDENTITYANIMATED_H
#define GAME_ANTWORLDENTITYANIMATED_H

#include "game/ANTWorldEntity.h"
#include "toshi/TEvent.h"

class TPString8;
class AAnimatableObject;

class AConsoleVar;
class AParticleSystemGeneric;
class ANamedAnimation;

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
    // on to OnModelEvent.
    static TBOOL ModelEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    // The model's event: 0 shows the entity (slot 19), 1 hides it.
    TBOOL OnModelEvent(void *a_pOwner, void *a_pData);

    // The sequence events: 4 plays an animation, 10 runs a command.
    virtual TBOOL StartSeqCommand(TINT a_iType, void *a_pCommand); // slot 5
    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual TBOOL UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime); // slot 7
    // Detaches the entity attached at a bone.
    virtual void DetachEntity(ANTWorldEntity *a_pEntity); // slot 10
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual TINT IsVisible(); // slot 17
    // Passes its argument on to the object at 0xD0.
    virtual void SetVisible(TINT a_iUnk); // slot 18
    // The visibility test against the view planes (a_iCount TVector4s).
    // Doesn't match yet (src/game/ANTWorldEntityAnimated.cpp).
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void PreRenderUpdate(); // slot 22
    virtual void SetOpacity(TFLOAT a_fUnk); // slot 23
    // Reads "Model", "Animation" and "Speed" from the properties.
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void UpdateAttachments(); // slot 55

    virtual void SetAnimatable(AAnimatableObject *a_pAnim = TNULL); // slot 72
    virtual void SetFacingDirection(const TVector4 &a_rcDirection); // slot 73: ACrocker passes a temporary
    // Attaches a_pEntity at the bone a_szBone (at most two); TTRUE if it did.
    virtual TBOOL AttachEntity(const TCHAR *a_szBone, ANTWorldEntity *a_pEntity); // slot 74
    virtual void ConnectModelEvents(); // slot 75
    // The sequence animation's update; TTRUE when it is over.
    virtual TBOOL UpdateSequenceAnimation(void *a_pEvent); // slot 76
    virtual void GetShieldOffset(TVector4 &a_rOut); // slot 77
    // Starts a particle effect at a bone (at most five); TTRUE if it did.
    virtual TBOOL StartParticleEffect(const TCHAR *a_szName, const TCHAR *a_szBone); // slot 78: doesn't match yet
    // Stops the particle effects called a_szName.
    virtual void StopParticleEffect(const TCHAR *a_szName); // slot 79
    // Moves the attached entities and particle effects to their bones.
    virtual void MoveAttachments(); // slot 80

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
    // AAnimatableObject::PlayAnimation and AAnimatableObject::IsPlayingAnimation on the object at
    // 0xD0.
    AAnimatableObject *m_pAnimatable;   // 0xD0
    TGenericListener m_oEventListener; // 0xD4..0xE7: the model's animation events
    ANamedAnimation *m_pDefaultAnimation;         // 0xE8: the animation "Animation" names (AWorldPropAnimated plays it)
    TPString8 m_strDefaultAnimation;           // 0xEC: "Animation"; APropGeneratorMain passes it to PlayAnimation
    TINT m_iSequenceEndless;                  // 0xF0: the sequence animation plays until stopped
    TINT m_iSequenceLoops;                  // 0xF4: the sequence animation's loops left
    ANamedAnimation *m_pSequenceAnimation;         // 0xF8: the sequence animation
    TINT m_iNumAttachments;         // 0xFC
    Attachment m_aAttachments[2];   // 0x100
    TINT m_iNumParticles;           // 0x110
    Particles m_aParticles[5];      // 0x114..0x14F
};

// Inline: the original emits them after the static initialiser, with the
// 1.0f last in the unit's .rodata.
inline void ANTWorldEntityAnimated::SetAnimatable(AAnimatableObject *a_pAnim) { m_pAnimatable = a_pAnim; }

inline void ANTWorldEntityAnimated::GetShieldOffset(TVector4 &a_rOut) { a_rOut.Set(0.0f, 0.0f, 0.0f, 1.0f); }

inline AAnimatableObject *ANTWorldEntityAnimated::GetAnimatable() const { return m_pAnimatable; }

#endif
