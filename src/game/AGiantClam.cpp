// Unit 0x7F0DFAB0-0x7F0E16B8 (was game/Unk7F0DFAB0.cpp): AGiantClam.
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
#include "game/TUnk80195D14.h"
#include "game/APlayerBehaviour.h"

// Pooled strings built by another unit.
extern TPString8 lbl_80197058 __asm__("lbl_80197058");
extern TPString8 lbl_8019705C __asm__("lbl_8019705C");
extern TPString8 lbl_80197060 __asm__("lbl_80197060");
extern TPString8 lbl_80197064 __asm__("lbl_80197064");
extern TPString8 lbl_80196E4C __asm__("lbl_80196E4C");
extern TPString8 lbl_80196BE0 __asm__("lbl_80196BE0");
extern TPString8 lbl_80197128 __asm__("lbl_80197128");
extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");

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
inline TINT AGiantClam::Unk7F08470C() { return 0; }

AGiantClam::AGiantClam()
    : AEnemy(lbl_80197058), m_vecPlayers(&lbl_80197624, 4, 4),
      m_aUnk418(), m_vUnk420(TVector4::VEC_ZERO), m_pUnk430(TNULL), m_aUnk434()
{
    ANTCharEntity *pChar = &static_cast<ANTCharEntity &>(*this);
    pChar->ANTWorldEntityAnimated::SetVisible(1);
    pChar->CreateBaseComponents();
    pChar->CreateAIComponents();
    pChar->ResetComponents();
    pChar->SetPlayerControlled(0);
    pChar->ANTCharEntity::SetHalfSize(TVector4(1.0f, 0.5f, 1.0f, 1.0f));
    pChar->m_iUnk17C = 1;
    m_iUnk180 = 1;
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
    pMotor->m_pUnk0C = pOwner;
    pMotor->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.AddComponent(pMotor);
    return pMotor;
}

// Slot 11, the update: lets the grabbed character go on (a struggling
// player gets his input back), then pushes every player listed nearby away
// from the clam and up, and stuns him.
void AGiantClam::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnkCC != 0 && m_pUnk430 == TNULL)
        return;

    if (m_pUnk430) {
        m_pUnk430->m_oComponents.m_pMotor->SetMovementLocked(1);
        if (m_pUnk430->IsPlayerControlled()) {
            if (m_pUnk430->Unk7F0846BC() && m_pUnk430->m_iUnk2B4) {
                reinterpret_cast<ANTWorldEntity *>(m_pUnk430->m_pUnk2B8)->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
            } else if (m_pUnk430->Unk7F0846AC()) {
                static_cast<APlayerEntity *>(m_pUnk430)->UpdateAttackButton(1);
                m_pUnk430->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
            }
        } else {
            m_pUnk430->FindComponent<AAISchedule>()->SetUnk10(0);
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
        if (pPlayer->IsPlayerControlled() && pPlayer->Unk7F0846AC()) {
            APlayerInputComponent *pInput = pPlayer->FindComponent<APlayerInputComponent>();
            if (pInput->m_vUnk1C.Magnitude() / (TFLOAT)pInput->m_iUnk30 > 0.0f)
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
    p->m_pUnk0C = pOwner;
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
    p->m_pUnk0C = pOwner;
    p->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.AddComponent(p);
}

void AGiantClam::GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut)
{
    static const TFLOAT s_afUnk800667A8[4] = { 1.0f, 0.1f, 2.5f, 9.0f };
    a_rOut = *(const TVector4 *)s_afUnk800667A8;
}

void AGiantClam::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (lbl_80197128 == *static_cast<TPString8 *>(a_pUnk3) && a_rObject.IsA(&ANTCharEntity::ms_oClass)) {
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
        || !(static_cast<AAnimationBreakpointFrame *>(pBreakpoint)->m_strName == lbl_80196BE0))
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
        m_vUnk420 = TVector4::VEC_ZERO;
    }
}

// Grabs a_pTarget (when nothing is held), or lets the held character go
// (a_pTarget TNULL): a grabbed player loses his input, his carried bomb and
// his shield and is moved into the clam; a released one gets them back and
// is thrown out along the clam's facing.
void AGiantClam::GrabCharacter(ANTCharEntity *a_pTarget)
{
    if (a_pTarget) {
        if (m_pUnk430)
            return;
        m_pUnk430 = a_pTarget;
        m_pUnk430->m_oComponents.m_pMotor->SetMovementLocked(1);
        if (m_pUnk430->IsPlayerControlled()) {
            if (m_pUnk430->Unk7F0846BC() && m_pUnk430->m_iUnk2B4) {
                reinterpret_cast<ANTWorldEntity *>(m_pUnk430->m_pUnk2B8)->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
            } else if (m_pUnk430->Unk7F0846AC()) {
                APlayerEntity *pPlayer = static_cast<APlayerEntity *>(m_pUnk430);
                pPlayer->StopAttack();
                if (pPlayer->m_iUnk340) {
                    APropBomb *pBomb = pPlayer->m_pUnk320;
                    pPlayer->ReleaseBomb(0);
                    pBomb->HandleMessage(static_cast<TObject *>(this), 0x52, &m_vTranslation);
                    if (pBomb->IsA(&APropBomb::ms_oClass))
                        pBomb->StartExplosion();
                }
                m_pUnk430->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
            }
            TUnk80195D14::ms_pSingleton->m_Unk2B0.ShowFor(m_pUnk430, 0);
        } else {
            m_pUnk430->FindComponent<AAISchedule>()->SetUnk10(0);
        }
        if (m_pUnk430->IsA(&APlayerEntity::ms_oClass) && static_cast<APlayerEntity *>(m_pUnk430)->IsShieldUp()) {
            APlayerEntity *pPlayer = static_cast<APlayerEntity *>(m_pUnk430);
            pPlayer->GetShield()->Lower();
            pPlayer->SetShielding(0);
            pPlayer->SetState(2, s_fNegOne);
        }
        if (m_pUnk430->Unk7F0803B8())
            m_pUnk430->Unk7F07F678(0);
        m_pUnk430->SetVisible(0);
        m_vUnk420 = m_pUnk430->m_vTranslation;
        m_pUnk430->SetPosition(GetTranslation());
    } else if (m_pUnk430) {
        AMotorComponent *pMotor = m_pUnk430->m_oComponents.m_pMotor;
        TVector4 vDirection;
        vDirection = GetTranslation() - m_vUnk420;
        vDirection.NormaliseXZ();
        m_pUnk430->SetPosition(m_vUnk420);
        pMotor->SetFacing(vDirection);
        m_pUnk430->SetFacingDirection(vDirection);
        m_pUnk430->SetVisible(1);
        m_pUnk430->m_oComponents.m_pMotor->SetMovementLocked(0);
        if (m_pUnk430->IsPlayerControlled()) {
            if (m_pUnk430->Unk7F0846BC() && m_pUnk430->m_iUnk2B4)
                reinterpret_cast<ANTWorldEntity *>(m_pUnk430->m_pUnk2B8)->FindComponent<APlayerInputComponent>()->m_iUnk64 = 0;
            else if (m_pUnk430->Unk7F0846AC())
                m_pUnk430->FindComponent<APlayerInputComponent>()->m_iUnk64 = 0;
            TUnk80195D14::ms_pSingleton->m_Unk2B0.ShowFor(m_pUnk430, 1);
        } else {
            m_pUnk430->FindComponent<AAISchedule>()->SetUnk10(1);
        }
        m_pUnk430->HandleMessage(static_cast<TObject *>(this), 0x42, &m_vTranslation);
        if (m_pUnk430->Unk7F0803B8())
            m_pUnk430->Unk7F07F678(1);
        m_pUnk430 = a_pTarget;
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
        if (m_pAnimD0->IsPlayingAnimation(lbl_80197060) == 0)
            m_pAnimD0->PlayAnimation(lbl_80197060);
        break;
    case 0x3E:
        if (m_pAnimD0->IsPlayingAnimation(lbl_80197064) == 0)
            m_pAnimD0->PlayAnimation(lbl_80197064);
        break;
    case 0x3F:
        if (m_pAnimD0->IsPlayingAnimation(lbl_80196E4C) == 0)
            m_pAnimD0->PlayAnimation(lbl_80196E4C);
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
        if (m_pAnimD0->IsPlayingAnimation(lbl_8019705C) == 0)
            m_pAnimD0->PlayAnimation(lbl_8019705C);
    } else {
        ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
    }
}

void AGiantClam::Reset(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        GrabCharacter(TNULL);
        m_vUnk420 = TVector4::VEC_ZERO;
    }
    AEnemy::Reset(a_iUnk);
    static_cast<ANTWorldEntity &>(*this).FindComponent<AGiantClamSchedule>()->StartSchedule(1);
}

void AGiantClam::OnLODChanging(void *a_pUnk, TINT a_iUnk)
{
    if (a_iUnk != 0) {
        GrabCharacter(TNULL);
        m_vUnk420 = TVector4::VEC_ZERO;
    }
}

TClass AGiantClam::ms_oClass("AGiantClam", &AEnemy::ms_oClass, AGiantClam::CreateTObject,
                             AGiantClam::CreateTObjectInPlace, AGiantClam::InitialiseClass,
                             AGiantClam::DeinitialiseClass, 0x10000, sizeof(AGiantClam), 16);


// The vector's virtual destructor; the compiler's delete branch is the
// original's fn_7F0E15F0.
