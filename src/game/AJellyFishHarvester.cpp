// Unit 0x7F0E25F8-0x7F0E76A0 (was game/AJellyFishHarvester.cpp): AJellyFishHarvester
// (include/game/AJellyFishHarvester.h).
#include <new>
// These two headers emit the strings that follow "bad_alloc" in this unit's
// original .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMatrix44.h"
#include "toshi/TClass.h"
#include "game/AJellyFishHarvester.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AJellyFishHarvesterBehaviour.h"
#include "game/AJellyFishHarvesterSchedule.h"
#include "game/AAINavigator.h"
#include "game/AAISchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AAnimatableObject.h"
#include "game/ACollisionObject.h"
#include "game/AMotorComponent.h"
#include "game/AAIPathFinder.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerInputComponent.h"
#include "game/APropBomb.h"
#include "game/APropInteractable.h"
#include "game/APropWaterCrater.h"
#include "game/ASoundManager.h"
#include "game/AStaticMotor.h"
#include "game/AModelManager.h"
#include "game/APlayerManager.h"
#include "game/AShadowManagerView.h"
#include "game/AExplosionManager.h"
#include "game/APlayerBehaviour.h"
#include "game/AGameplayData.h"
#include "game/AShield.h"

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");

extern TPString8 g_strJellyfishharvester __asm__("g_strJellyfishharvester");

extern TPString8 g_strJfharvestAttack __asm__("g_strJfharvestAttack");

extern TPString8 g_strIdleLp __asm__("g_strIdleLp");

extern TPString8 g_strJfharvestChase __asm__("g_strJfharvestChase");

extern TPString8 g_strRecoil __asm__("g_strRecoil");

extern TPString8 g_strTurnLeft __asm__("g_strTurnLeft");

extern TPString8 g_strTurnRight __asm__("g_strTurnRight");

extern TPString8 g_strWalkLp __asm__("g_strWalkLp");

extern TPString8 g_strFacing __asm__("g_strFacing");

extern TPString8 g_strDdtrooperExplodeDark __asm__("g_strDdtrooperExplodeDark");

extern TPString8 g_strDdtrooperExplodeLight __asm__("g_strDdtrooperExplodeLight");

extern const TFLOAT g_fPi __asm__("g_fPi");

extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

extern void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");

// Builds a_pOut looking along a_pUp with a_pDir as its up (Unk7F055728.cpp).
void LookAlongWithUp(TMatrix44 *a_pOut, const TVector4 *a_pUp, const TVector4 *a_pDir) __asm__("LookAlongWithUp__FP9TMatrix44PC8TVector4T1");

static const TFLOAT s_fAcceleration = 60.0f;

static const TFLOAT s_fDeceleration = 60.0f;

typedef char AssertBossSize[sizeof(AEnemyBoss) == 0x410 ? 1 : -1];

static TPString8Static s_strSoundImpact = "SoundImpact";


TClass AJellyFishHarvester::ms_oClass("AJellyFishHarvester", &AEnemyBoss::ms_oClass,
                                      AJellyFishHarvester::CreateTObject,
                                      AJellyFishHarvester::CreateTObjectInPlace,
                                      AJellyFishHarvester::InitialiseClass,
                                      AJellyFishHarvester::DeinitialiseClass, 0x10000,
                                      sizeof(AJellyFishHarvester), 16);

TClass *AJellyFishHarvester::GetClass() const { return &ms_oClass; }

TObject *AJellyFishHarvester::CreateTObject() { return new AJellyFishHarvester(); }

TObject *AJellyFishHarvester::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvester(); }

void AJellyFishHarvester::InitialiseClass() {}

void AJellyFishHarvester::DeinitialiseClass() {}

AJellyFishHarvester::AJellyFishHarvester()
    : AEnemyBoss(g_strJellyfishharvester)
    , m_fHealthFraction(1.0f)
    , m_fRechargeTime(0.0f)
    , m_fBubbleTime(0.0f)
    , m_fCannonTime(0.0f)
    , m_fHoldTime(11.0f)
    , m_fReleaseTime(10.0f)
    , m_fNetScale(0.0f)
    , m_vec480(&g_oGlobalAllocator, 4, 4)
    , m_pCrater(TNULL)
    , m_iSound(-1)
{
    SetVisible(1);
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);
    ANTCharEntity::SetHalfSize(TVector4(1.05f, 1.95f, 1.05f, 1.0f));
    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;
    // The original stores 0x164 through its own pointer and only then, after
    // the motor lookup, takes the long-lived char-entity pointer (a copy of
    // it that GCC hoists ahead of the lookup's loop).
    {
        ANTCharEntity *pThis = this;
        pThis->m_iMoveProbeFlags = 7;
    }
    FindComponent<AMotorComponent>()->SetMaxSpeed(ABossData::ms_pSingleton->m_pTuning->m_fHarvesterSpeed);
    ANTCharEntity *pChar = this;
    pChar->m_fSpeed = ABossData::ms_pSingleton->m_pTuning->m_fHarvesterSpeed;
    pChar->m_fMoveSpeed = ABossData::ms_pSingleton->m_pTuning->m_fHarvesterSpeed;
    pChar->m_iMaxHealth = ABossData::ms_pSingleton->m_piHealth[2];
    m_iHealth = pChar->m_iMaxHealth;
    m_oEntityFlags.Set(2, TFALSE);
    if (m_iHarvesterState != 0)
        SetHarvesterState(0);
    m_pBottom = new AJellyFishHarvesterBottom();
    m_pBottom->m_pHarvester = pChar;
    m_pModel550 = AModelManager::ms_pSingleton->CreateInstance(TString8("jfishharv2cannon_base", TNULL));
    m_pModel554 = AModelManager::ms_pSingleton->CreateInstance(TString8("jfishharv2cannon_barrel", TNULL));
    m_pModel558 = AModelManager::ms_pSingleton->CreateInstance(TString8("sbw_bigbubble", TNULL));
    m_iGunBone = pChar->m_pAnimatable->GetModelRef()->GetBone(TString8("ch_gunlocator", TNULL));
    m_iGunBaseBone = m_pModel550->GetBone(TString8("ch_gunbaselocator", TNULL));
    m_iBarrelBone = m_pModel554->GetBone(TString8("ch_gunbarrellocator", TNULL));
    m_iNozzleBone = pChar->m_pAnimatable->GetModelRef()->GetBone(TString8("dummy01", TNULL));
    m_iCannonNozzleBone = m_pModel554->GetBone(TString8("ch_nozzle", TNULL));
    TMatrix44 oMatrix;
    m_pModel554->GetMatrix(oMatrix);
    oMatrix.RotateX(g_fHalfPi);
    m_pModel554->SetMatrix(oMatrix);
    oMatrix.RotateX(g_fPi);
    m_pModel558->SetMatrix(oMatrix);
    m_vec460 = pChar->GetFacing();
    AShadowManagerView::ms_pSingleton->AddShadow(pChar, 0.85f);
    m_pCrater = (APropWaterCrater *)ANTEntityManager::ms_pSingleton->CreateEntity(&APropWaterCrater::ms_oClass);
    m_pCrater->Create(TVector4(m_vTranslation), TVector4(1.3f, 0.3f, 1.3f, 1.0f), "sb_creator",
                           TVector4(0.85f, 0.1f, 0.85f, 1.0f), "sb_watersprop", 3, 1, 2.0f, 0.0f, -0.375f);
    m_pCrater->SetVisible(0);
    m_pBottom->SetVisible(1);
    m_pModel550->SetVisible(1);
    m_pModel554->SetVisible(1);
    pChar->m_pAnimatable->GetModelRef()->SetCallback(AimCannonCallback, this);
    SetHudElement(new AHarvesterWalkBar(pChar));
}

AJellyFishHarvester::~AJellyFishHarvester()
{
    SetSuckSound(0);
    delete m_pBottom;
    if (m_pModel550) {
        AModelInstance *pModel = m_pModel550;
        m_pModel550 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel554) {
        AModelInstance *pModel = m_pModel554;
        m_pModel554 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel558) {
        AModelInstance *pModel = m_pModel558;
        m_pModel558 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void AJellyFishHarvester::SetSuckSound(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(0x104, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
}

void AJellyFishHarvester::Tick(TFLOAT a_fDeltaTime)
{
    if (static_cast<ANTCharEntity &>(*this).m_iLOD == 2)
        SetSuckSound(0);
    else if (m_iHarvesterState != 4)
        SetSuckSound(1);
    if (IsResizing())
        m_fRechargeTime += a_fDeltaTime;
    if (m_iHarvesterState == 4 || GetState() == 0x83) {
        SetVisible(0);
        m_pModel554->SetVisible(0);
        m_pModel550->SetVisible(0);
        m_pBottom->Show(0);
        m_pModel558->SetVisible(0);
        return;
    }
    UpdateBubble(a_fDeltaTime);

    if (m_iHarvesterState == 1) {
        m_fHealthFraction = 0.0f;
        if (m_fRechargeTime < ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRiseTime) {
            TFLOAT fScale = (ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRiseTime - m_fRechargeTime) /
                            ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRiseTime;
            TVector4 vPos = m_vTranslation;
            m_pBottom->m_pAnimatable->GetModelRef()->m_vScale.Set(fScale, fScale, fScale, 1.0f);
            vPos.y += a_fDeltaTime / ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRiseTime * 1.3f;
            SetPosition(vPos);
        } else {
            SetHarvesterState(2);
        }
    } else if (m_iHarvesterState == 3) {
        if (m_fRechargeTime < ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRiseTime) {
            TFLOAT fScale = m_fRechargeTime / ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRiseTime;
            TVector4 vPos = m_vTranslation;
            m_pBottom->m_pAnimatable->GetModelRef()->m_vScale.Set(fScale, fScale, fScale, 1.0f);
            if (!IsDead()) {
                vPos.y -= a_fDeltaTime * 1.3f;
                SetPosition(vPos);
            }
            if (m_fRechargeTime > ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRechargeTime) {
                TVector4 vDir = m_vec470;
                fScale = (m_fRechargeTime - ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRechargeTime) /
                         (ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRiseTime -
                          ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRechargeTime);
                vDir.RotateY(fScale * g_fTwoPi);
                SetFacingDirection(vDir);
                m_fHealthFraction = 1.0f;
            } else {
                m_fHealthFraction = m_fRechargeTime / ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRechargeTime;
            }
        } else {
            m_pBottom->m_pAnimatable->GetModelRef()->m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);
            if (!IsDead())
                SetHarvesterState(0);
        }
    } else if (m_iHarvesterState == 2) {
        if (m_fRechargeTime > ABossData::ms_pSingleton->m_pTuning->m_fHarvesterRechargeWait) {
            SetHarvesterState(3);
            SetSuckEffect(1);
            m_vec470 = GetFacing();
        }
    }

    if (m_vec480.Size() > 0) {
        m_fHoldTime -= a_fDeltaTime;
        if (m_fHoldTime < 0.0f &&
            ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->m_iHarvestState != 3) {
            ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->SetHarvestState(3);
            FindComponent<AJellyFishHarvesterSchedule>()->StartSchedule(0x43);
        }
    } else {
        m_fHoldTime = 11.0f;
    }

    if (m_iHarvesterState == 0) {
        TFLOAT fDistSq = TVector4::DistanceSq(m_vTranslation, m_vec470);
        m_fReleaseTime -= a_fDeltaTime;
        if (m_fReleaseTime < 0.0f) {
            ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->SetHarvestState(3);
            FindComponent<AJellyFishHarvesterSchedule>()->StartSchedule(0x43);
            m_fReleaseTime = 10.0f;
        }
        if (fDistSq > 0.01f) {
            m_vec470 = m_vTranslation;
            m_fReleaseTime = 10.0f;
        }
    }

    for (TINT i = 0; i < m_vec480.Size(); i++) {
        ANTCharEntity *pEntity = m_vec480.At(i);
        TVector4 vNozzle;
        TMatrix44 oMatrix;
        GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
        vNozzle = oMatrix.GetTranslation();
        vNozzle.y -= 0.3f;
        m_afSuckTimes[i] += a_fDeltaTime;
        pEntity->m_pCollision->m_iFlags = 0;
        pEntity->m_iCollisionFlags = 0;
        if (m_afSuckTimes[i] < ABossData::ms_pSingleton->m_pTuning->m_fSuckAcceleration) {
            TVector4 vPos;
            vPos = pEntity->m_vTranslation;
            pEntity->SetPosition(vPos + (vNozzle - vPos) * (m_afSuckTimes[i] / ABossData::ms_pSingleton->m_pTuning->m_fSuckAcceleration));
        } else {
            pEntity->SetPosition(vNozzle);
            pEntity->SetVisible(0);
        }
        if (pEntity->IsPlayerControlled()) {
            if (pEntity->IsHostile() && pEntity->m_iPossessed) {
                reinterpret_cast<ANTWorldEntity *>(pEntity->m_pPossessor)->FindComponent<APlayerInputComponent>()->m_iGrabbed = 1;
            } else if (pEntity->IsPlayer()) {
                pEntity->FindComponent<APlayerInputComponent>()->SetUnk64(1);
            }
        } else {
            pEntity->FindComponent<AAISchedule>()->SetEnabled(0);
        }
        APlayerManager::ms_pSingleton->m_oColourMarkers.ShowFor(pEntity, 0);
        pEntity->m_oComponents.m_pMotor->SetEnabled(0);
    }

    if (m_oVacuum.IsGrowing()) {
        TVector4 vSearch = GetTranslation() + GetFacing() * 2.0f;
        TUINT32 uiCount;
        AEntityHashResult *pResults =
            AEntityHash::ms_pSingleton->FindInRadius(&vSearch, 1.3f, &uiCount, TNULL, 0, 0x1F4, 0);
        for (TUINT32 j = 0; j < uiCount; j++) {
            if (pResults[j].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pResults[j].m_pEntity);
                // The class tests go through the TObject base, which the
                // original computes before GetPhasedOut and keeps in a register.
                TObject &rObject = *pChar;
                if (!pChar->GetPhasedOut() &&
                    ((rObject.IsA(&APlayerEntity::ms_oClass) && pChar->m_iPossessed == 0) ||
                     (rObject.IsA(&AEnemy::ms_oClass) && pChar->m_iPossessed != 0))) {
                    AMotorComponentView *pMotor = pChar->m_oComponents.m_pMotor;
                    if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->IsOnGround() &&
                        !IsHolding(pChar))
                        HoldCharacter(pChar);
                }
            } else if (pResults[j].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
                pResults[j].m_pEntity->HandleMessage(static_cast<TObject *>(this), 0x52, &m_vTranslation);
            } else if (pResults[j].m_pEntity->IsA(&APropBomb::ms_oClass)) {
                APropBomb *pBomb = static_cast<APropBomb *>(pResults[j].m_pEntity);
                if (!pBomb->IsExploding())
                    pBomb->StartExplosion();
            }
        }
    } else if (GetState() == 0x48) {
        if (m_fCannonTime > ABossData::ms_pSingleton->m_pTuning->m_fHarvesterCannonDelay) {
            ReleaseLast();
            m_fCannonTime = m_fBubbleTime = 0.0f;
        } else {
            m_fCannonTime += a_fDeltaTime;
        }
    }

    if (IsDead() && GetState() != 0x83)
        FindComponent<AJellyFishHarvesterSchedule>()->StartSchedule(0x10);
    if (!IsDead()) {
        TMatrix44 oMatrix;
        TVector4 vPos;
        TVector4 vDir;
        vDir = GetFacing();
        vDir.w = 1.0f;
        GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
        oMatrix.GetTranslation(vPos);
        m_oVacuum.Update(a_fDeltaTime, &vPos, &vDir, GetTranslation() + GetFacing() * 2.0f);
    }
    if (m_iSound != -1)
        ASoundManager::ms_pSingleton->SetCuePosition(m_iSound, m_vTranslation, 0.0f);
    AEnemyBoss::Tick(a_fDeltaTime);
}

void AJellyFishHarvester::UpdateBubble(TFLOAT a_fDeltaTime)
{
    TFLOAT fPeriod = IsKnockedDown() != 0 ? ABossData::ms_pSingleton->m_pTuning->m_fHarvesterBubblePeriod
                                        : ABossData::ms_pSingleton->m_pTuning->m_fWaterCannonLimits;
    m_pModel558->SetVisible(1);
    if (m_oComponents.m_pBehaviour->GetSelectedEnemy() != 0 && m_fBubbleTime >= 0.0f) {
        ABossData *pConfig = ABossData::ms_pSingleton;
        TFLOAT fScale;
        if (m_fBubbleTime < fPeriod - pConfig->m_pTuning->m_fBubblePopTime) {
            m_fBubbleTime += a_fDeltaTime;
            fScale = m_fBubbleTime / (fPeriod - pConfig->m_pTuning->m_fBubblePopTime);
        } else {
            fScale = 1.0f - (m_fBubbleTime - fPeriod + pConfig->m_pTuning->m_fBubblePopTime) / pConfig->m_pTuning->m_fBubblePopTime;
            m_fBubbleTime += a_fDeltaTime;
            if (fScale < 0.0f)
                fScale = 0.0f;
            if (m_fBubbleTime > fPeriod) {
                FireCannon();
                m_fBubbleTime = 0.0f;
            }
        }
        m_fNetScale = fScale * 0.19f + 0.01f;
        SetModelUnk20(m_pModel558, m_fNetScale);
    } else {
        m_fNetScale = 0.001f;
        m_fBubbleTime = 0.0f;
        SetModelUnk20(m_pModel558, 0.001f);
    }
}

TBOOL AJellyFishHarvester::ShouldReleaseHeld()
{
    if (m_vec480.Size() > 0)
        return m_afSuckTimes[0] > ABossData::ms_pSingleton->m_pTuning->m_fGrabLimit
            || m_fHoldTime < 0.0f || (m_fReleaseTime < 0.0f);
    return TFALSE;
}

// Aims the water cannon (base, barrel and bubble models) at the target:
// blends the aiming animation by the target's side and angle, turns the aim
// direction (m_vec460) towards it by at most 0.15 a frame, leads it by its
// velocity, keeps the pitch under 45 degrees and places the bubble in front
// of the barrel.
void AJellyFishHarvester::AimCannon()
{
    const TFLOAT fHalf = 0.5f;
    if (m_pBottom == TNULL || m_pModel550 == TNULL || m_pModel554 == TNULL)
        return;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->GetSelectedEnemy();
    if (pTarget == TNULL) {
        T2GenericDList::Node *pNode = ((AAIBehaviour *)m_oComponents.GetBehaviour())->FindBestEnemy();
        if (pNode != TNULL)
            pTarget = (ANTWorldEntity *)static_cast<AAIEnemyNode *>(pNode)->m_pEnemy;
    }
    TVector4 vDelta;
    TVector4 vTarget;
    TVector4 vFacing;
    TVector4 vCross;
    vFacing = GetFacing();
    vFacing.w = 1.0f;
    vFacing.NormaliseXZ();
    if (pTarget != TNULL) {
        pTarget->GetPosition(vTarget);
        vDelta = vTarget - (GetTranslation() + GetFacing());
        vDelta.NormaliseXZ();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDelta);
        vCross.CrossProduct(vDelta, vFacing);
        if (m_pAnimatable->IsPlayingAnimation(g_strFacing) == 0)
            m_pAnimatable->PlayAnimation(g_strFacing);
        AToshiAnimationRef *pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFacing);
        TFLOAT fBlend;
        if (vCross.y <= 0.0f) {
            if (fAngle < g_fHalfPi)
                fBlend = fHalf - fAngle / g_fPi;
            else
                fBlend = 0.0f;
        } else {
            if (fAngle < g_fHalfPi)
                fBlend = fAngle / g_fPi + fHalf;
            else
                fBlend = 1.0f;
        }
        pRef->SetWeight(fBlend);
    } else {
        if (m_pAnimatable->IsPlayingAnimation(g_strFacing) == 1)
            m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFacing)->SetWeight(0.5f);
        vTarget = TVector4::VEC_POSX;
        vDelta = TVector4::VEC_POSX;
    }
    TVector4 vPos;
    vPos = m_vTranslation;
    if (IsKnockedDown() == 0) {
        m_pBottom->SetPosition(vPos);
        m_pBottom->SetFacingDirection(vFacing);
    }
    TMatrix44 oMatrix;
    GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iGunBone, oMatrix);
    oMatrix.GetTranslation(vPos);
    m_pModel550->SetPosition(vPos);
    vPos.y -= 0.5f;
    // DEADLOCAL: 64 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TMatrix44 mUnused;
    TMatrix44 oBase;
    if (pTarget != TNULL) {
        vFacing = pTarget->m_vTranslation - m_vTranslation;
        vFacing.NormaliseXZ();
        if (m_vec460.GetAngleBetweenVector(vFacing) > 0.15f) {
            vCross.CrossProduct(vDelta, vFacing);
            vFacing = m_vec460;
            if (vCross.y <= 0.0f)
                vFacing.RotateY(0.15f);
            else
                vFacing.RotateY(-0.15f);
        }
        m_vec460 = vFacing;
        if (m_iHarvesterState == 3) {
            ABossTuning *pSettings = ABossData::ms_pSingleton->m_pTuning;
            if (m_fRechargeTime > pSettings->m_fHarvesterRechargeTime)
                vFacing.RotateY((m_fRechargeTime - pSettings->m_fHarvesterRechargeTime) / (pSettings->m_fHarvesterRiseTime - pSettings->m_fHarvesterRechargeTime) *
                                g_fTwoPi);
        }
        vDelta = (vTarget + pTarget->GetEyePosition()) * 0.5f - vPos;
        vFacing.y = vDelta.y;
        vFacing.Normalise();
        while (vFacing.y > g_fHalfPi * 0.5f) {
            vFacing.y = 0.75f;
            vFacing.Normalise();
        }
        LookAlongWithUp(&oBase, &vFacing, &TVector4::VEC_NEGY);
        vFacing.NormaliseXZ();
        m_pModel550->SetDirection(vFacing);
        oBase.SetTranslation(vPos);
        oBase.RotateY(0.1f);
        oBase.RotateX(1.2f);
        m_pModel554->SetMatrix(oBase);
    } else {
        m_pModel554->SetPosition(vPos);
    }
    TMatrix44 oBarrel;
    m_pModel554->GetBoneMatrix(m_iCannonNozzleBone, oBarrel);
    GetModelPosition(m_pModel554, vPos);
    oBarrel.GetTranslation(vFacing);
    vFacing -= vPos;
    vFacing.Normalise();
    vPos.y += m_fNetScale * 1.2f;
    vPos.Add(vFacing * m_fNetScale * -1.8f);
    m_pModel558->SetPosition(vPos);
}

void AJellyFishHarvester::GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut)
{
    static const TFLOAT s_afTurnSettings[4] = { 1.0f, 0.1f, 2.5f, 9.0f };
    a_rOut = *(const TVector4 *)s_afTurnSettings;
}

void *AJellyFishHarvester::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    ANTEntityComponent *pBehaviour = (ANTEntityComponent *)AJellyFishHarvesterBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AJellyFishHarvester::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    ANTEntityComponent *pSchedule = (ANTEntityComponent *)AJellyFishHarvesterSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void AJellyFishHarvester::SetSuckEffect(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_oVacuum.m_iRunning == 0) {
            TMatrix44 oMatrix;
            TVector4 vPos;
            TVector4 vDir;
            vDir = GetFacing();
            vDir.NormaliseXZ();
            GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
            oMatrix.GetTranslation(vPos);
            m_oVacuum.Start(&vPos, &vDir, GetTranslation() + GetFacing() * 2.0f);
        }
    } else {
        m_oVacuum.HideIfRunning();
    }
}

void AJellyFishHarvester::FireCannon()
{
    ANTWorldEntity *pTarget = static_cast<ANTWorldEntity *>(m_oComponents.m_pBehaviour->GetSelectedEnemy());
    TMatrix44 oMatrix;
    m_pModel554->GetBoneMatrix(m_iCannonNozzleBone, oMatrix);
    TVector4 vShot;
    TVector4 vStart;
    oMatrix.GetTranslation(vStart);
    TVector4 vFacing;
    vFacing = GetFacing();
    vFacing.w = 1.0f;
    if (IsDead() == 0) {
        vShot = (pTarget->GetTranslation() + pTarget->GetEyePosition()) / 2.0f - vStart;
    } else {
        GetModelPosition(m_pModel554, vStart);
        oMatrix.GetTranslation(vShot);
        vShot -= vStart;
    }
    vShot.Normalise();
    vShot.Multiply(ABossData::ms_pSingleton->m_pTuning->m_fHarvesterShotSpeed);
    AProjectileManager::ms_pSingleton->Fire(0x15, vStart, vShot);
    ASoundManager::ms_pSingleton->PlayCue3D(0x105, vStart.AsVector3(), -1.0f);
}

void AJellyFishHarvester::HoldCharacter(ANTCharEntity *a_pEntity)
{
    // a_pEntity itself goes to PushBack, so it lives in the stack and is
    // read again after every call.
    if (a_pEntity->IsA(&APlayerEntity::ms_oClass)) {
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(a_pEntity);
        if (pPlayer->IsShieldUp()) {
            pPlayer->GetShield()->Lower();
            pPlayer->SetShielding(0);
            pPlayer->SetState(2, -1.0f);
        }
        if (pPlayer->m_iHoldingProp) {
            APropBomb *pBomb = pPlayer->m_pHeldProp;
            pPlayer->ReleaseBomb(0);
            pBomb->HandleMessage(static_cast<TObject *>(this), 0x52, &m_vTranslation);
            if (pBomb->IsA(&APropBomb::ms_oClass) && !pBomb->IsExploding())
                pBomb->StartExplosion();
            pPlayer->SetState(2, -1.0f);
        }
    }
    a_pEntity->m_pCollision->m_iFlags = 0;
    a_pEntity->m_iCollisionFlags = 0;
    ANTWorldEntity *pController = TNULL;
    if (a_pEntity->IsPlayerControlled()) {
        if (a_pEntity->IsHostile() && a_pEntity->m_iPossessed) {
            pController = reinterpret_cast<ANTWorldEntity *>(a_pEntity->m_pPossessor);
            pController->FindComponent<APlayerInputComponent>()->m_iGrabbed = 1;
        } else if (a_pEntity->IsPlayer()) {
            pController = a_pEntity;
            static_cast<APlayerEntity *>(a_pEntity)->StopAttack();
            a_pEntity->FindComponent<APlayerInputComponent>()->m_iGrabbed = 1;
        }
    } else {
        pController = a_pEntity;
        pController->FindComponent<AAISchedule>()->SetEnabled(0);
    }
    APlayerManager::ms_pSingleton->m_oColourMarkers.ShowFor(pController, 0);
    m_vec480.PushBack(a_pEntity);
    m_afSuckTimes[m_vec480.Size() - 1] = 0.0f;
}

TBOOL AJellyFishHarvester::IsHolding(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < m_vec480.Size(); i++)
        if (m_vec480.At(i) == a_pEntity)
            return TTRUE;
    return TFALSE;
}

void AJellyFishHarvester::PreRenderUpdate()
{
    AEnemyBoss::PreRenderUpdate();
    if (m_pModel550 != TNULL)
        m_pModel550->UpdateBillboard();
    if (m_pModel554 != TNULL)
        m_pModel554->UpdateBillboard();
    if (m_pModel558 != TNULL)
        m_pModel558->UpdateBillboard();
    m_oVacuum.UpdateBillboards();
}

void AJellyFishHarvester::AimCannonCallback(void *a_pArg)
{
    ((AJellyFishHarvester *)a_pArg)->AimCannon();
}

void AJellyFishHarvester::ReleaseAll()
{
    while (m_vec480.Size() > 0)
        ReleaseLast();
}

// Lets go of the last character held: puts it at the nozzle facing away
// from the harvester, gives back its collision, controls or schedule, knocks
// it back (0x52) and drops it from the held list.
void AJellyFishHarvester::ReleaseLast()
{
    if (m_vec480.Size() > 0) {
        ANTCharEntity *pEntity = m_vec480.Back();
        ANTWorldEntity *pController = TNULL;
        TVector4 vDir;
        TVector4 vNozzle;
        TMatrix44 oMatrix;
        GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
        oMatrix.GetTranslation(vNozzle);
        vDir = GetFacing() * -1.0f;
        pEntity->SetPosition(vNozzle);
        pEntity->m_oComponents.m_pMotor->SetMovementLocked(0);
        pEntity->m_oComponents.m_pMotor->SetFacing(vDir);
        pEntity->SetFacingDirection(vDir);
        TVector4 vPos = m_vTranslation;
        pEntity->SetVisible(1);
        pEntity->m_pCollision->m_iFlags = g_uiCharacterCollisionFlags;
        pEntity->m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x108;
        pEntity->m_oComponents.m_pMotor->SetEnabled(1);
        if (pEntity->IsPlayerControlled()) {
            if (pEntity->IsHostile() && pEntity->m_iPossessed) {
                pController = reinterpret_cast<ANTWorldEntity *>(pEntity->m_pPossessor);
                pController->FindComponent<APlayerInputComponent>()->m_iGrabbed = 0;
            } else if (pEntity->IsPlayer()) {
                pController = pEntity;
                pController->FindComponent<APlayerInputComponent>()->m_iGrabbed = 0;
            }
        } else {
            pController = pEntity;
            pController->FindComponent<AAISchedule>()->SetEnabled(1);
        }
        pEntity->HandleMessage(static_cast<TObject *>(this), 0x52, &vPos);
        APlayerManager::ms_pSingleton->m_oColourMarkers.ShowFor(pController, 1);
        m_vec480.PopBack();
        m_afSuckTimes[m_vec480.Size()] = 0.0f;
    }
}

void AJellyFishHarvester::SetHarvesterState(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 1:
        ReleaseAll();
        break;
    case 0:
        m_vec470 = m_vTranslation;
        break;
    case 2:
    case 3:
    case 4:
        break;
    default:
        return;
    }
    m_iHarvesterState = a_iUnk;
    m_fRechargeTime = 0.0f;
}

void AJellyFishHarvester::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (IsResizing() == 0 && (TUINT)(a_iUnk - 4) <= 1) {
        SetHarvesterState(1);
        if (FindComponent<AAISchedule>()->CanScheduleInterrupt(4))
            FindComponent<AAISchedule>()->StartSchedule(4);
        SetSuckEffect(0);
        return;
    }
    if (GetState() != 0x83 && IsDead() == 0 && IsResized() != 0)
        AEnemyBoss::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

void AJellyFishHarvester::ApplyDamage(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    if (IsResized() != 0)
        static_cast<ANTCharEntity &>(*this).ANTCharEntity::AddLife(a_iUnk);
}

void AJellyFishHarvester::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    const TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    AAnimationBreakpoint *pBreakpoint = (AAnimationBreakpoint *)a_pUnk;
    if (pBreakpoint->GetClass() == pClass
        && ((AAnimationBreakpointFrame *)pBreakpoint)->m_strName.GetPtr() == s_strSoundImpact.m_oString.GetPtr())
        PlayHitSound(0x103);
}

void AJellyFishHarvester::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    if (((AAnimationBreakpointFrame *)a_pUnk)->m_strName.GetPtr() == g_strJfharvestAttack.GetPtr())
        SetSuckEffect(0);
    AEnemyBoss::OnAnimationEnd(a_pBreakpoint, a_pUnk);
}

void AJellyFishHarvester::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x47: {
        TVector4 v;
        TVector4 vTarget;
        TVector4 vFacing;
        TVector4 vSide;
        AEntityComponentList &rComponents = m_oComponents;
        rComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
        v = vTarget - GetTranslation();
        v = ((AJellyFishHarvesterBehaviour *)rComponents.GetBehaviour())->GetGoal();
        v -= GetTranslation();
        v.NormaliseXZ();
        vFacing = GetFacing();
        vFacing.NormaliseXZ();
        vFacing.GetAngleBetweenVector(v);
        v.NormaliseXZ();
        vSide.CrossProduct(v, vFacing);
        if (vSide.y >= 0.0f) {
            if (m_pAnimatable->IsPlayingAnimation(g_strTurnRight) == 0)
                m_pAnimatable->PlayAnimation(g_strTurnRight);
            if (m_pBottom->m_pAnimatable->IsPlayingAnimation(g_strTurnRight) == 0)
                m_pBottom->m_pAnimatable->PlayAnimation(g_strTurnRight);
        } else {
            if (m_pAnimatable->IsPlayingAnimation(g_strTurnLeft) == 0)
                m_pAnimatable->PlayAnimation(g_strTurnLeft);
            if (m_pBottom->m_pAnimatable->IsPlayingAnimation(g_strTurnLeft) == 0)
                m_pBottom->m_pAnimatable->PlayAnimation(g_strTurnLeft);
        }
        m_oComponents.m_pMotor->SetFacing(v);
        return;
    }
    case 0x48:
        if (m_pAnimatable->IsPlayingAnimation(g_strJfharvestAttack) == 0)
            m_pAnimatable->PlayAnimation(g_strJfharvestAttack);
        m_oComponents.m_pNavigator->Stop(1);
        m_oVacuum.Shrink();
        return;
    case 0x81:
    case 0x3:
    case 0xB:
        if (m_pAnimatable->IsPlayingAnimation(g_strRecoil) == 0) {
            m_pAnimatable->PlayAnimation(g_strRecoil);
            ANTCharEntity *pChar = this;
            SetStateTimeOut(pChar->m_pAnimatable->GetAnimationDuration(g_strRecoil));
        }
        return;
    default:
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
}

void AJellyFishHarvester::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() == 0x46) {
        if (m_pAnimatable->IsPlayingAnimation(g_strJfharvestChase) == 0)
            m_pAnimatable->PlayAnimation(g_strJfharvestChase);
        if (m_pBottom->m_pAnimatable->IsPlayingAnimation(g_strWalkLp) == 0)
            m_pBottom->m_pAnimatable->PlayAnimation(g_strWalkLp);
        SetSuckEffect(1);
        AJellyFishHarvesterBehaviour *pBehaviour = (AJellyFishHarvesterBehaviour *)m_oComponents.GetBehaviour();
        if (TVector4::DistanceXZ(m_vTranslation, pBehaviour->GetGoal()) > 1.5f) {
            TFLOAT fStep = 1.3f;
            m_oComponents.GetNavigator()->BuildPath(m_vTranslation + GetFacing() * fStep, 0, 0.01f, 0);
        }
    } else if (m_pBottom->m_pAnimatable->IsPlayingAnimation(g_strIdleLp) == 0) {
        m_pBottom->m_pAnimatable->PlayAnimation(g_strIdleLp);
    }
    ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
}

void AJellyFishHarvester::OnDeath()
{
    AExplosionManager::GetSingleton()->StartExplosion(GetCentre(), g_strDdtrooperExplodeLight, g_strDdtrooperExplodeDark,
                                               TString8("fx_ddaytrooperexplosion"),
                                               TString8("fx_ddaytrooperexplosionadd"), 0,
                                               TVector4(0.99215698f, 0.55686003f, 0.29803899f, 1.0f), 1, 0.75f);
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    m_pCollision->m_iFlags = 0;
    pChar->m_iCollisionFlags = 0;
    m_pBottom->m_pAnimatable->GetModelRef()->m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);
    SetVisible(0);
    m_pModel554->SetVisible(0);
    m_pModel550->SetVisible(0);
    m_pBottom->Show(0);
    m_pModel558->SetVisible(0);
    SetHarvesterState(4);
    TVector4 vPosition = GetTranslation();
    vPosition.y -= 1.2f;
    m_pCrater->SetPosition(vPosition);
    m_pCrater->SetVisible(1);
    m_pBossBar->ShowElement(0);
    ReleaseAll();
    SetSuckSound(0);
}

void AJellyFishHarvester::Reset(TINT a_iUnk)
{
    AEnemyBoss::Reset(a_iUnk);
    FindComponent<AJellyFishHarvesterSchedule>()->StartSchedule(1);
    m_pBottom->SetVisible(a_iUnk);
    m_pModel550->SetVisible(a_iUnk);
    m_pModel554->SetVisible(a_iUnk);
    m_vec460 = GetFacing();
    m_pModel550->SetDirection(GetFacing());
    m_pModel554->SetDirection(GetFacing());
    // Each branch works on the ANTCharEntity base through its own pointer
    // (the original keeps a second copy of this + 0x10 for the first one).
    if (a_iUnk == 1) {
        SetSuckSound(1);
        SetModelUnk20(m_pBottom->m_pAnimatable->GetModelRef(), 1.0f);
        ANTCharEntity *pChar = this;
        m_pCollision->m_iFlags = 5;
        pChar->m_iCollisionFlags = 0x40;
        if (m_iHarvesterState != 0)
            SetHarvesterState(0);
        m_fHealthFraction = 1.0f;
        m_fReleaseTime = 10.0f;
        m_fHoldTime = 11.0f;
        m_vec460 = pChar->GetFacing();
    } else {
        SetSuckSound(0);
        ANTCharEntity *pChar = this;
        m_pCollision->m_iFlags = 0x40;
        pChar->m_iCollisionFlags = 0x40;
        ReleaseAll();
        if (m_iHarvesterState != 4)
            SetHarvesterState(4);
    }
}

TBOOL AJellyFishHarvester::IsSpawned()
{
    TBOOL bFlag = 1;
    if ((m_oEnemyFlags.m_Values[0] & 1) == 0)
        bFlag = 0;
    if (bFlag == 1 && m_iHarvesterState != 4)
        return TTRUE;
    return TFALSE;
}

// Stand-in for a stripped function whose two constants (-1.0f, 0.0f) sit
// between Reset's constants and the vtable.
static TSTRIPPED void AJellyFishHarvester_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; a_pOut[1] = 0.0f; }

inline void AJellyFishHarvester::UpdateScale(TFLOAT a_fDeltaTime) {}

inline TINT AJellyFishHarvester::GetEnemyType() { return 0xC; }

inline TFLOAT AJellyFishHarvester::GetBossHealthFraction() { return m_fHealthFraction; }

inline TFLOAT AJellyFishHarvester::GetAcceleration() { return s_fAcceleration; }

inline TFLOAT AJellyFishHarvester::GetDeceleration() { return s_fDeceleration; }

inline TINT AJellyFishHarvester::CanBeShrunk() { return 1; }

inline bool AJellyFishHarvester::IsResizing() { return m_iHarvesterState != 0; }

inline TINT AJellyFishHarvester::IsResized() { return m_iHarvesterState == 2; }

inline TINT AJellyFishHarvester::IsKnockedDown() { return IsResized(); }

inline TINT AJellyFishHarvester::CanBeFrozen() { return 0; }

inline void AJellyFishHarvester::StartKnockback(TINT /*a_iUnk*/, const TVector4 * /*a_pUnk*/) { StartKnockback1(); }
