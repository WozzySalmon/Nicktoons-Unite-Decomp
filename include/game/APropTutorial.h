#ifndef GAME_APROPTUTORIAL_H
#define GAME_APROPTUTORIAL_H

#include "game/AWorldPropAnimated.h"
#include "game/AOscillatingValue.h"
#include "game/AGroundParticle.h"
#include "game/AFollowerEffectManager.h"

class AEntityParams;

// TObject is at +0x18 in an ANTWorldEntity; the reference cast has no null
// check, unlike a pointer cast.
inline ANTWorldEntity *AsWorldEntity(TObject &a_rObject)
{
    return &static_cast<ANTWorldEntity &>(a_rObject);
}
class AParticleEmitter;

// The question-mark prop (0x230 bytes, aligned to 16): it is the floating
// "?" over the player when the game is showing a tutorial hint. Its code is
// in src/game/APropTutorial.cpp. The overrides are the slots tools/vtdiff.py
// prints for _vt.13APropTutorial against AWorldPropAnimated's _vt.18AWorldPropAnimated; slot
// 34's function is also ATriggerUtil's slot 2 (_vt.13APropTutorial.12ATriggerUtil).
class APropTutorial : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropTutorial();
    virtual ~APropTutorial(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual TBOOL CanInteract(); // slot 48, inline after the class

    void UpdateGlow();
    void ShowHint();

    static TFLOAT UnkStripped() TSTRIPPED;

    static AParticleEmitter *ms_pArrowEmitter;
    static TINT ms_iUnkBBC;

    TUINT8 m_aUnk170[4];            // 0x170..0x173
    TINT m_iText;                 // 0x174: the "Locale" text index
    TUINT8 m_aUnk178[8];            // 0x178..0x17F
    AGroundParticle m_oGroundParticle;         // 0x180
    AOscillatingValue m_oBob;         // 0x1F0
    TUINT8 m_aUnk208[0x8];          // 0x208..0x20F
    TVector4 m_vBasePosition;             // 0x210
    TFLOAT m_fHintTime;               // 0x220
    ANTWorldEntity *m_pMarkedEntity;      // 0x224: the entity under the question mark
    AEntityFollowParticle *m_pFollowParticle;        // 0x228: its follower particle from AFollowerEffectManager
    TUINT8 m_aUnk22C[4];            // 0x22C..0x22F
};

#endif
