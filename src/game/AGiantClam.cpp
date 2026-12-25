// Unit 0x7F0DFAB0-0x7F0E16B8 (was game/AGiantClam.cpp): AGiantClam.
// A trap enemy: it lists the players nearby, grabs the closest one in front
// of it, throws him when he struggles, and changes its animation and
// schedules with the state of the grab.

#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TClass.h"
#include "toshi/T2SList.h"
#include "game/AGiantClam.h"
#include "game/AGiantClamSchedule.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAnimatableObject.h"
#include "game/AAISchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AShield.h"
#include "game/ACameraCollisionEdge.h"
#include "game/APlayerEntity.h"
#include "game/AGiantClamBehaviour.h"
#include "game/APlayerInputComponent.h"
#include "game/APropBomb.h"
#include "game/AStaticMotor.h"
#include "game/APlayerManager.h"
#include "game/APlayerBehaviour.h"

// Pooled strings built by another unit.
extern TPString8 g_strGiantclam __asm__("g_strGiantclam");
extern TPString8 g_strGiantclamRumble __asm__("g_strGiantclamRumble");
extern TPString8 g_strGiantclamSnap __asm__("g_strGiantclamSnap");
extern TPString8 g_strGiantclamSpit __asm__("g_strGiantclamSpit");
extern TPString8 g_strAnimBounce __asm__("g_strAnimBounce");
extern TPString8 g_strBreakpoint __asm__("g_strBreakpoint");
extern TPString8 g_strMat __asm__("g_strMat");
extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");

// Other units' functions.

// The unit's constants, in the original's .rodata order.
static const TFLOAT s_fHalf = 0.5f;
static const TFLOAT s_fNeg11_5 = -11.5f;
static const TFLOAT s_fOne2 = 1.0f;
static const TFLOAT s_fNeg15 = -15.0f;
static const TFLOAT s_f0_3 = 0.3f;
static const TFLOAT s_fNegOne = -1.0f;

TClass *AGiantClam::GetClass() const { return &ms_oClass; }
TObject *AGiantClam::CreateTObject() { return new AGiantClam(); }
TObject *AGiantClam::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGiantClam(); }
void AGiantClam::InitialiseClass() {}
void AGiantClam::DeinitialiseClass() {}

inline TINT AGiantClam::GetEnemyType() { return 0xB; }
inline TINT AGiantClam::CanBeFrozen() { return 0; }

AGiantClam::AGiantClam()
    : AEnemy(g_strGiantclam), m_vecPlayers(&g_oGlobalAllocator, 4, 4),
      m_aUnk418(), m_vVictimPosition(TVector4::VEC_ZERO), m_pVictim(TNULL), m_aUnk434()
{
    ANTCharEntity *pChar = &static_cast<ANTCharEntity &>(*this);
    pChar->ANTWorldEntityAnimated::SetVisible(1);
    pChar->CreateBaseComponents();
    pChar->CreateAIComponents();
    pChar->ResetComponents();
    pChar->SetPlayerControlled(0);
    pChar->ANTCharEntity::SetHalfSize(TVector4(1.0f, 0.5f, 1.0f, 1.0f));
    pChar->m_iMaxHealth = 1;
    m_iHealth = 1;
}

AGiantClam::~AGiantClam()
{
}

void *AGiantClam::CreateMotor()
{
    AGiantClam *pThis = this;
    void *pOwner = &static_cast<ANTCharEntity &>(*this);
    AStaticMotor *pMotor = (AStaticMotor *)AStaticMotor::ms_oClass.CreateObject();
    pMotor->SetOwner(pOwner);
    pMotor->m_pOwner = pOwner;
    pMotor->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.AddComponent(pMotor);
    return pMotor;
}

// Slot 11, the update: lets the grabbed character go on (a struggling
// player gets his input back), then pushes every player listed nearby away
// from the clam and up, and stuns him.
void AGiantClam::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iLOD != 0 && m_pVictim == TNULL)
        return;

    if (m_pVictim) {
        m_pVictim->m_oComponents.m_pMotor->SetMovementLocked(1);
        if (m_pVictim->IsPlayerControlled()) {
            if (m_pVictim->IsHostile() && m_pVictim->m_iPossessed) {
                reinterpret_cast<ANTWorldEntity *>(m_pVictim->m_pPossessor)->FindComponent<APlayerInputComponent>()->m_iGrabbed = 1;
            } else if (m_pVictim->IsPlayer()) {
                static_cast<APlayerEntity *>(m_pVictim)->UpdateAttackButton(1);
                m_pVictim->FindComponent<APlayerInputComponent>()->m_iGrabbed = 1;
            }
        } else {
            m_pVictim->FindComponent<AAISchedule>()->SetEnabled(0);
        }
    }

    for (TINT i = 0; i < m_vecPlayers.Size(); i++) {
        ANTCharEntity *pPlayer = m_vecPlayers.At(i);
        AMotorComponent *pMotor = pPlayer->m_oComponents.m_pMotor;
        TBOOL bOnGround;
        if (pPlayer->IsA(&APlayerEntity::ms_oClass))
            bOnGround = pMotor->CanJump();
        else
            bOnGround = pMotor->CanJump();
        if (!bOnGround)
            continue;
        TVector4 vPosition;
        // DEADLOCAL: 16 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        // APropTramp::Tick has the same gap before the same
        // bounce calls, so an inline both use may be the real source.
        TVector4 vUnused;
        pMotor->GetVelocity(vPosition);
        TFLOAT fHeight = s_fNeg11_5 - vPosition.y;
        if (pPlayer->IsPlayerControlled() && pPlayer->IsPlayer()) {
            APlayerInputComponent *pInput = pPlayer->FindComponent<APlayerInputComponent>();
            if (pInput->m_vMovement.Magnitude() / (TFLOAT)pInput->m_iNumMovements > 0.0f)
                pMotor->Push(TVector4(0.0f, fHeight, 0.0f, s_fOne2), 0.0f, s_fNeg15);
            else
                pMotor->Push(TVector4(-vPosition.x, fHeight, -vPosition.z, s_fOne2), 0.0f, s_fNeg15);
        } else {
            pMotor->Push(TVector4(-vPosition.x, fHeight, -vPosition.z, s_fOne2), 0.0f, s_fNeg15);
        }
        pMotor->SetPushForce(TVector4(0.0f, -7.0f, 0.0f, s_fOne2), s_f0_3);
        pPlayer->SetState(20, s_fNegOne);
    }
    m_vecPlayers.Clear();
    AEnemy::Tick(a_fDeltaTime);
}

void *AGiantClam::CreateBehaviour()
{
    AGiantClam *pThis = this;
    void *pOwner = &static_cast<ANTCharEntity &>(*this);
    ANTEntityComponent *p = (ANTEntityComponent *)AGiantClamBehaviour::ms_oClass.CreateObject();
    p->SetOwner(pOwner);
    p->m_pOwner = pOwner;
    p->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.AddComponent(p);
    return p;
}

void AGiantClam::CreateSchedule()
{
    AGiantClam *pThis = this;
    void *pOwner = &static_cast<ANTCharEntity &>(*this);
    ANTEntityComponent *p = (ANTEntityComponent *)AGiantClamSchedule::ms_oClass.CreateObject();
    p->SetOwner(pOwner);
    p->m_pOwner = pOwner;
    p->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.AddComponent(p);
}

void AGiantClam::GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut)
{
    static const TFLOAT s_afTurnSettings[4] = { 1.0f, 0.1f, 2.5f, 9.0f };
    a_rOut = *(const TVector4 *)s_afTurnSettings;
}

void AGiantClam::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (g_strMat == *static_cast<TPString8 *>(a_pUnk3) && a_rObject.IsA(&ANTCharEntity::ms_oClass)) {
        static_cast<ANTWorldEntity &>(*this).FindComponent<AGiantClamSchedule>()->StartSchedule(0x3E);
        ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(&a_rObject);
        const TVector4 &rPosition = m_vTranslation;
        if (pEntity->m_vTranslation.y <= rPosition.y
            && !(static_cast<TVector4 *>(a_pUnk2)->DotProduct3(TVector4::VEC_NEGY) <= 0.0f))
            m_vecPlayers.PushBack(pEntity);
    }
}

void AGiantClam::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) {}

void AGiantClam::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    const TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    AAnimationBreakpoint *pBreakpoint = static_cast<AAnimationBreakpoint *>(a_pUnk);
    if (pBreakpoint->GetClass() != pClass
        || !(static_cast<AAnimationBreakpointFrame *>(pBreakpoint)->m_strName == g_strBreakpoint))
        return;

    if (GetState() == 0x3D) {
        AAIBehaviour *pBehaviour = (AAIBehaviour *)m_oComponents.GetBehaviour();
        if (pBehaviour->GetSelectedEnemy() == TNULL)
            static_cast<ANTWorldEntity &>(*this).FindComponent<AGiantClamSchedule>()->StartSchedule(0x3C);
        else
            GrabCharacter(static_cast<ANTCharEntity *>(
                ((AAIBehaviour *)m_oComponents.GetBehaviour())->GetSelectedEnemy()));
    } else if (GetState() == 0x3E) {
        GrabCharacter(TNULL);
        m_vVictimPosition = TVector4::VEC_ZERO;
    }
}

// Grabs a_pTarget (when nothing is held), or lets the held character go
// (a_pTarget TNULL): a grabbed player loses his input, his carried bomb and
// his shield and is moved into the clam; a released one gets them back and
// is thrown out along the clam's facing.
void AGiantClam::GrabCharacter(ANTCharEntity *a_pTarget)
{
    if (a_pTarget) {
        if (m_pVictim)
            return;
        m_pVictim = a_pTarget;
        m_pVictim->m_oComponents.m_pMotor->SetMovementLocked(1);
        if (m_pVictim->IsPlayerControlled()) {
            if (m_pVictim->IsHostile() && m_pVictim->m_iPossessed) {
                reinterpret_cast<ANTWorldEntity *>(m_pVictim->m_pPossessor)->FindComponent<APlayerInputComponent>()->m_iGrabbed = 1;
            } else if (m_pVictim->IsPlayer()) {
                APlayerEntity *pPlayer = static_cast<APlayerEntity *>(m_pVictim);
                pPlayer->StopAttack();
                if (pPlayer->m_iHoldingProp) {
                    APropBomb *pBomb = pPlayer->m_pHeldProp;
                    pPlayer->ReleaseBomb(0);
                    pBomb->HandleMessage(static_cast<TObject *>(this), 0x52, &m_vTranslation);
                    if (pBomb->IsA(&APropBomb::ms_oClass))
                        pBomb->StartExplosion();
                }
                m_pVictim->FindComponent<APlayerInputComponent>()->m_iGrabbed = 1;
            }
            APlayerManager::ms_pSingleton->m_oColourMarkers.ShowFor(m_pVictim, 0);
        } else {
            m_pVictim->FindComponent<AAISchedule>()->SetEnabled(0);
        }
        if (m_pVictim->IsA(&APlayerEntity::ms_oClass) && static_cast<APlayerEntity *>(m_pVictim)->IsShieldUp()) {
            APlayerEntity *pPlayer = static_cast<APlayerEntity *>(m_pVictim);
            pPlayer->GetShield()->Lower();
            pPlayer->SetShielding(0);
            pPlayer->SetState(2, s_fNegOne);
        }
        if (m_pVictim->GetPhasedOut())
            m_pVictim->ShowPhased(0);
        m_pVictim->SetVisible(0);
        m_vVictimPosition = m_pVictim->m_vTranslation;
        m_pVictim->SetPosition(GetTranslation());
    } else if (m_pVictim) {
        AMotorComponent *pMotor = m_pVictim->m_oComponents.m_pMotor;
        TVector4 vDirection;
        vDirection = GetTranslation() - m_vVictimPosition;
        vDirection.NormaliseXZ();
        m_pVictim->SetPosition(m_vVictimPosition);
        pMotor->SetFacing(vDirection);
        m_pVictim->SetFacingDirection(vDirection);
        m_pVictim->SetVisible(1);
        m_pVictim->m_oComponents.m_pMotor->SetMovementLocked(0);
        if (m_pVictim->IsPlayerControlled()) {
            if (m_pVictim->IsHostile() && m_pVictim->m_iPossessed)
                reinterpret_cast<ANTWorldEntity *>(m_pVictim->m_pPossessor)->FindComponent<APlayerInputComponent>()->m_iGrabbed = 0;
            else if (m_pVictim->IsPlayer())
                m_pVictim->FindComponent<APlayerInputComponent>()->m_iGrabbed = 0;
            APlayerManager::ms_pSingleton->m_oColourMarkers.ShowFor(m_pVictim, 1);
        } else {
            m_pVictim->FindComponent<AAISchedule>()->SetEnabled(1);
        }
        m_pVictim->HandleMessage(static_cast<TObject *>(this), 0x42, &m_vTranslation);
        if (m_pVictim->GetPhasedOut())
            m_pVictim->ShowPhased(1);
        m_pVictim = a_pTarget;
    }
}

// A function the linker dropped: its -1.0f stays after the grab's
// constants, before the vtables.
TFLOAT AGiantClam::UnkStripped() { return -1.0f; }

void AGiantClam::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x3D:
        TurnTowardsSelectedEnemy();
        if (m_pAnimatable->IsPlayingAnimation(g_strGiantclamSnap) == 0)
            m_pAnimatable->PlayAnimation(g_strGiantclamSnap);
        break;
    case 0x3E:
        if (m_pAnimatable->IsPlayingAnimation(g_strGiantclamSpit) == 0)
            m_pAnimatable->PlayAnimation(g_strGiantclamSpit);
        break;
    case 0x3F:
        if (m_pAnimatable->IsPlayingAnimation(g_strAnimBounce) == 0)
            m_pAnimatable->PlayAnimation(g_strAnimBounce);
        break;
    default:
        ANTCharEntity::PlayStateAnimation(a_iUnk);
        break;
    }
}

void AGiantClam::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() == 0x3C) {
        TurnTowardsSelectedEnemy();
        if (m_pAnimatable->IsPlayingAnimation(g_strGiantclamRumble) == 0)
            m_pAnimatable->PlayAnimation(g_strGiantclamRumble);
    } else {
        ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
    }
}

void AGiantClam::Reset(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        GrabCharacter(TNULL);
        m_vVictimPosition = TVector4::VEC_ZERO;
    }
    AEnemy::Reset(a_iUnk);
    static_cast<ANTWorldEntity &>(*this).FindComponent<AGiantClamSchedule>()->StartSchedule(1);
}

void AGiantClam::OnLODChanging(void *a_pUnk, TINT a_iUnk)
{
    if (a_iUnk != 0) {
        GrabCharacter(TNULL);
        m_vVictimPosition = TVector4::VEC_ZERO;
    }
}

TClass AGiantClam::ms_oClass("AGiantClam", &AEnemy::ms_oClass, AGiantClam::CreateTObject,
                             AGiantClam::CreateTObjectInPlace, AGiantClam::InitialiseClass,
                             AGiantClam::DeinitialiseClass, 0x10000, sizeof(AGiantClam), 16);


// The vector's virtual destructor; the compiler's delete branch is the
// original's T2DynamicVector<ANTCharEntity *>::~T2DynamicVector.
