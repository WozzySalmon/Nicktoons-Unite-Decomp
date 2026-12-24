// Unit 0x7F0C3678-0x7F0C3DA8 (to be linked): AEnemyBoss
// (include/game/AEnemyBoss.h), the base of the bosses.
//
// It keeps a minimal health value (starting at -1), a HUD walk-bar, a
// 0x20-byte helper object and a flag. Each frame's delta time is passed to
// AEnemy, the walk-bar and the helper; taking damage lowers the health. A search for a nearby
// character picks the closest one to aim at.

#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AEnemyBoss.h"
#include "game/AHudElementManager.h"
#include "game/AEntityHash.h"
#include "game/AMotorComponent.h"
#include "toshi/TMemory.h"

// The largest distance returned when the search finds no other character.
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

TDEFINE_CLASS_NORUNTIME(AEnemyBoss, AEnemy, 0x10000, 1);

AEnemyBoss::AEnemyBoss(const TPString8 &a_rName)
    : AEnemy(a_rName), m_fUnk400(-1.0f), m_pUnk404(0), m_pUnk408(0), m_iUnk40C(0)
{
}

AEnemyBoss::~AEnemyBoss()
{
    if (m_pUnk404 != TNULL) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pUnk404);
        delete m_pUnk404;
    }
    if (m_pUnk408 != TNULL)
        delete m_pUnk408;
}

void AEnemyBoss::CreateVoice()
{
    m_pUnk408 = new ACharacterVoice(this);
}

TFLOAT AEnemyBoss::GetNearestCharacterDistanceSq(const TVector4 &a_rPosition, TFLOAT a_fRadius)
{
    TFLOAT fMin = lbl_801984EC;
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&a_rPosition, a_fRadius, &uiCount,
                                                                         TNULL, 0, 0x1F4, 0);

    TUINT32 i = 0;
    while (i < uiCount) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)
            && apFound[i].m_pEntity != this) {
            TFLOAT fDist = TVector4::DistanceSq(a_rPosition, apFound[i].m_pEntity->m_vTranslation);
            if (fDist < fMin)
                fMin = fDist;
        }
        ++i;
    }
    return fMin;
}

void AEnemyBoss::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk40C == 0 && m_pUnk404->IsNotInSequence() == 1) {
        m_iUnk40C = 1;
        m_pUnk404->ShowElement(1);
    }

    AEnemy::Tick(a_fDeltaTime);

    if (m_pUnk404 != TNULL)
        m_pUnk404->Update(a_fDeltaTime);
    if (m_pUnk408 != TNULL)
        m_pUnk408->Update(a_fDeltaTime);

    if (m_fUnk400 > 0.0f)
        m_fUnk400 -= a_fDeltaTime;
}

void AEnemyBoss::Reset(TINT a_iUnk)
{
    AEnemy::Reset(a_iUnk);
}

void AEnemyBoss::HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    if (a_iState == 3 && UpdateBar())
        return;
    if ((TUINT32)(a_iState - 4) <= 1 || a_iState == 0x10 || a_iState == 0x11 || a_iState == 6 || a_iState == 7)
        return;

    TVector4 vDirection = GetFacing();
    AEnemy::HandleMessage(a_pUnk, a_iState, a_pOut);
    m_oComponents.m_pMotor->SetFacing(vDirection);
    SetFacingDirection(vDirection);
}

TBOOL AEnemyBoss::UpdateBar()
{
    if (m_fUnk400 < 0.0f) {
        m_fUnk400 = 3.0f;
        return TFALSE;
    }
    return TTRUE;
}

void AEnemyBoss::SetHudElement(AHarvesterWalkBar *a_pElement)
{
    m_pUnk404 = a_pElement;
    AHudElementManager::ms_pSingleton->AddMessageBox(a_pElement);
    m_pUnk404->ShowElement(0);
}

// The shape of an inlined setter (`if (m_pUnkCC != a_pNew) release the old
// one; m_pUnkCC = a_pNew;`) called with TNULL: the plain `if (m_pUnkCC)`
// form compiles one instruction shorter.
void AEnemyBoss::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    ANTWorldEntity *p = this;
    TINT iZero = 0;
    AEnemy::UpdateVisibility(a_pUnk, a_iCount);
    TINT iUnk = p->m_iUnkCC;
    if (iZero != iUnk)
        p->OnLODChanging((void *)iUnk, 0);
    p->m_iUnkCC = iZero;
}

void AEnemyBoss::SayMaybe(TINT a_iUnk, TINT a_iRange)
{
    if (m_pUnk408 != TNULL)
        m_pUnk408->SayMaybe(a_iUnk, a_iRange);
}

void AEnemyBoss::Unk7F0C3BF4(TINT a_iUnk)
{
    if (m_pUnk408 != TNULL)
        m_pUnk408->m_iUnk04 = a_iUnk;
}

void AEnemyBoss::SetIdleSound(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    if (m_pUnk408 != TNULL)
        m_pUnk408->SetIdleSound(a_iUnk, a_fUnk1, a_fUnk2);
}

// The rest are the original's inline virtual functions: GCC writes them
// after the static initialiser, in the order of these definitions.

inline TINT AEnemyBoss::CanBeShrunk() { return 0; }
inline TINT AEnemyBoss::CanBeFrozen() { return 0; }
inline void AEnemyBoss::JumpAwayFrom(const TVector4 &a_rcFrom) {}
inline void AEnemyBoss::SetLure(ADoodleLure *a_pUnk) {}
inline TINT AEnemyBoss::HasLureStarted() { return 0; }
inline void AEnemyBoss::SetLureStarted(TBOOL a_bOn) {}
inline TINT AEnemyBoss::HasLureEnded() { return 0; }
inline void AEnemyBoss::SetLureEnded(TBOOL a_bOn) {}
inline void AEnemyBoss::ClearLure() {}
inline TFLOAT AEnemyBoss::GetBossHealthFraction() { return 0.0f; }
inline TINT AEnemyBoss::CanBeControlled() { return 0; }
inline TINT AEnemyBoss::Stun(TINT, TINT, TINT, TINT) { return 0; }
inline void AEnemyBoss::OnIceCubeBroken() {}
inline void AEnemyBoss::PutInPoofer() {}
inline void AEnemyBoss::ReleaseFromPoofer() {}
inline void AEnemyBoss::KnockDown() {}
inline void AEnemyBoss::StartKnockback1()
{
    ANTCharEntity::StartKnockback1();
}
