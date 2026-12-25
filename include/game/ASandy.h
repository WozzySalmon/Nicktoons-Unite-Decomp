#ifndef GAME_ASANDY_H
#define GAME_ASANDY_H

#include "game/AFriendEntity.h"
class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class ASSeq;
#include "game/AHudElement.h"
#include "game/ALocationIcon.h"
#include "game/ASandyCommand.h"
#include "game/ADizzyStars.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

class ASandy : public AFriendEntity {
    TDECLARE_CLASS();

public:
    ASandy(const TCHAR *a_szName);
    virtual ~ASandy();

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetState(TINT a_iState, TFLOAT a_fTime = -1.0f); // slot 25
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    AAIBehaviour *CreateBehaviour();
    virtual void CreateSchedule(); // slot 136: adds the escort schedule
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void OnDeath(); // slot 46
    virtual TFLOAT GetAcceleration(); // slot 86
    virtual TFLOAT GetDeceleration(); // slot 87
    virtual void GetTurnSettings(TINT a_iState, TVector4 &a_rOut); // slot 126
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TBOOL IsIgnoredByEnemies(); // slot 145
    virtual TBOOL IsPathOffNetwork(); // slot 150
    virtual void OnIntroOver(); // slot 151
    virtual const TCHAR *GetFaceName(); // slot 152

    TBOOL IsPlayingFollowMe();

    // Stand-in for a removed inline member: an empty string that is in
    // .rodata before "Sandy" in every unit that includes this header
    // (APatrick, ASandyBehaviourEscort).
    const TCHAR *UnkStrippedEmpty() TSTRIPPED;

    ALocationIcon *m_pLocationIcon;     // 0x2F0
    TINT m_iShowsLocationIcon;              // 0x2F4
    TPString8 m_strTargetPath;       // 0x2F8
    ANTWorldEntity *m_pPathNode;   // 0x2FC
    ADizzyStars *m_pDizzyStars;     // 0x300
    TFLOAT m_fIdleDelay;            // 0x304
    TINT m_iInSequence;              // 0x308
    TUINT8 m_aUnk30C[0x4];       // 0x30C..0x30F
};

inline TBOOL ASandy::IsIgnoredByEnemies() { return TTRUE; }
inline TFLOAT ASandy::GetAcceleration() { return (m_ucEntityBits & 0x10) ? 8.0f : 30.0f; }
inline TFLOAT ASandy::GetDeceleration() { return (m_ucEntityBits & 0x10) ? 16.0f : 50.0f; }
inline const TCHAR *ASandy::UnkStrippedEmpty() { return ""; }
inline const TCHAR *ASandy::GetFaceName() { return "Sandy"; }

#endif
