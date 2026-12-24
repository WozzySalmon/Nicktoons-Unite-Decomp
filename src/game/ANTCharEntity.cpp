// ANTCharEntity: the character entity base class.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ANTCharEntity.h"
#include "game/AConsoleVar.h"
#include "game/AGameplayData.h"
#include "game/AAnimationEventsView.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionFunctor.h"
#include "game/ACharCollisionHits.h"
#include "game/AModelInstance.h"
#include "game/AGlowManagerView.h"
#include "game/AFollowerEffectManager.h"
#include "game/AHudElement.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "game/AToshiAnimationRef.h"
#include "toshi/TSkeleton.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudElementManager.h"
#include "game/APowerupData.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TUtil.h"
#include "game/APropTramp.h"
#include "game/APropTrampPlatform.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TPString8Static.h"
#include "game/AAnimatableObject.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGndMotorComponent.h"
#include "game/AActorComponent.h"
#include "game/AAIPathFinder.h"
#include "game/AAIPath.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/APlayerInputComponent.h"
#include "game/ASSeq.h"
#include "game/ASSeqController.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ABarHudElement.h"
#include "game/ACameraController.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/AGroundSearchFunctorBase.h"

// The AI state tests and maps (game/AAttackTables.cpp).
TBOOL IsPlayerAttack(TINT a_iState) __asm__("IsPlayerAttack__Fi");
TBOOL IsEnemyAttack(TINT a_iState) __asm__("IsEnemyAttack__Fi");
TBOOL IsPropAttack(TINT a_iState) __asm__("IsPropAttack__Fi");
TBOOL IsPickupMessage(TINT a_iState) __asm__("IsPickupMessage__Fi");
TBOOL IsAttack(TINT a_iState) __asm__("IsAttack__Fi");
TBOOL ShowsHitEffect(TINT a_iState) __asm__("ShowsHitEffect__Fi");
TINT GetHitEffectKind(TINT a_iState) __asm__("GetHitEffectKind__Fi");
TINT GetAttackDamage(TINT a_iState) __asm__("GetAttackDamage__Fi");
TINT GetAttackPlayer(TINT a_iState) __asm__("GetAttackPlayer__Fi");
TINT GetAttackKnockback(TINT a_iState) __asm__("GetAttackKnockback__Fi");

// The shared 0.0f in .sdata2, reached through r13.
extern const TFLOAT lbl_80197CDC;

TDEFINE_CLASS_NORUNTIME(ANTCharEntity, ANTWorldEntityAnimated, 0x10000, 1);

extern const TINT lbl_80197CF8;

extern const TFLOAT lbl_801984EC;

extern const TFLOAT lbl_801984C8;

extern const TFLOAT lbl_801984D0;

extern TPString8 lbl_80196FC0 __asm__("lbl_80196FC0");

extern TPString8 lbl_80196FF0 __asm__("lbl_80196FF0");

extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");

extern TPString8 lbl_801971EC __asm__("lbl_801971EC");

extern TPString8 lbl_801972C4 __asm__("lbl_801972C4");

extern TPString8 lbl_801970D8 __asm__("lbl_801970D8");

extern TPString8 lbl_801970DC __asm__("lbl_801970DC");

extern TPString8 lbl_801970E0 __asm__("lbl_801970E0");

extern TPString8 lbl_801970EC __asm__("lbl_801970EC");

extern TPString8 lbl_801970F0 __asm__("lbl_801970F0");

extern TPString8 lbl_801970F4 __asm__("lbl_801970F4");

extern TPString8 lbl_80197104 __asm__("lbl_80197104");

extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");

// Two global pooled strings with their text (another unit builds them).
// The animation names the knock-down handling plays (slot 140, ANTCharEntity::PlayStateAnimation).
TPString8Static s_strANTCharEntityRestart("restart");

TPString8Static s_strANTCharEntityKnockDown("knockDown");

extern TPString8 lbl_801970CC __asm__("lbl_801970CC");

extern TPString8 lbl_80197108 __asm__("lbl_80197108");

extern TPString8 lbl_801970D4 __asm__("lbl_801970D4");

extern TFLOAT lbl_801959C0 __asm__("lbl_801959C0");

extern TFLOAT lbl_801959C4 __asm__("lbl_801959C4");

extern TFLOAT lbl_801959C8 __asm__("lbl_801959C8");

extern TPString8 lbl_80196F44 __asm__("lbl_80196F44");

// A trail kept per weapon swing: two lists of position nodes (0x2A0) and two
// state blocks (0x298), all freed by the destructor.
class AWeaponTrail : public T2GenericSList::Node {
public:
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vUnk10;
    TFLOAT m_fUnk20;
    TUINT8 m_aUnk24[0xC];
};

// Per trail: the time between two samples and the weight lost per step
// (external: the original writes it where it is defined, not at the end).
extern const TFLOAT g_aTrailTimes[2][2] __asm__("lbl_8005449C");
const TFLOAT g_aTrailTimes[2][2] = { { 0.25f, 0.0f }, { 0.1f, 0.05f } };

// The original copies the position into a parameter on the stack before
// storing it: a by-value setter.
static inline void SetRespawn(ANTCharEntity *a_pChar, TVector4 a_vPosition) { a_pChar->m_vUnk2D0 = a_vPosition; }

static inline void SetCentre(ACollisionObject *a_pCollision, TVector4 a_vCentre) { a_pCollision->m_vCentre = a_vCentre; }

// The entity whose TObject (at 0x18) a_pUnk points to.
static inline ANTWorldEntity *SenderEntity(void *a_pUnk) { return (ANTWorldEntity *)((TUINT8 *)a_pUnk - 0x18); }

// By value: the call's result is built straight into the parameter.
static inline void SetModelScale(AModelInstance *a_pModel, TVector4 a_vScale) { a_pModel->m_vUnk50 = a_vScale; }

// Slot 126's four values per state (the last four arguments of
// fn_7F082520 in slot 144). A plain struct: the original's table has no
// constructor loop, and its dynamic initialiser clears each entry first.
struct TUnkStateParams {
    TFLOAT x, y, z, w;
};

// An animation event record: its name is the pooled string at 0x8.
struct TUnkBreakpointEvent {
    TUINT8 m_aUnk00[8];
    TPString8 m_strName;
};

ANTCharEntity::ANTCharEntity(const TPString8 &a_rName)
    : ANTWorldEntityAnimated(a_rName)
    , m_fUnk150(0.6f)
    , m_fUnk154(0.8f)
    , m_fUnk158(2.0f)
    , m_fUnk15C(3.0f)
    , m_fUnk160(0.0f)
    , m_iUnk164(1)
    , m_fUnk168(lbl_801984EC)
    , m_pUnk16C(TNULL)
    , m_pUnk170(TNULL)
    , m_iUnk174(-1)
    , m_fUnk178(0.0f)
    , m_iUnk17C(0x64)
    , m_iUnk180(0x64)
    , m_pUnk184(TNULL)
    , m_iUnk188(0)
    , m_pUnk224(TNULL)
    , m_fUnk228(0.0f)
    , m_iUnk22C(0)
    , m_fUnk230(0.0f)
    , m_fUnk234(0.0f)
    , m_fUnk238(1.0f)
    , m_fUnk23C(1.0f)
    , m_fUnk240(1.0f)
    , m_vUnk250(TVector4::VEC_ZERO)
    , m_fUnk260(0.0f)
    , m_iUnk284(1)
    , m_iUnk288(0)
    , m_iUnk28C(3)
    , m_fUnk290(0.01f)
    , m_iUnk294(0)
    , m_fUnk2A8(10.0f)
    , m_fUnk2AC(0.0f)
    , m_iUnk2B0(0)
    , m_iUnk2B4(0)
    , m_pUnk2B8(TNULL)
    , m_iUnk2BC(0)
    , m_fUnk2C8(0.0f)
    , m_iUnk2CC(0)
    , m_vUnk2D0(TVector4::VEC_ZERO)
{
    TUtil::MemClear(m_apUnk298.GetArray(), 8);
    TUtil::MemClear(m_apUnk2A0.GetArray(), 8);
    m_pUnk20 = new ACollisionObject(static_cast<TObject *>(this), lbl_80197CF8);

    TINT iSet;
    {
        TRef<AModelInstance> oModel1(m_pAnimD0->GetModelRef());
        iSet = (TINT)oModel1->m_pUnk18->m_pCollision;
    }
    if (iSet != 0) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        {
            TRef<AModelInstance> oModel2(m_pAnimD0->GetModelRef());
            pList->Create((ACollisionModelSet *)iSet, (AModelInstanceView *)oModel2->m_pUnk04);
        }
        m_pUnk20->m_pList = pList;
    }
    m_fUnk80 = 0.4f;
    ANTCharEntity::SetHalfSize(TVector4(0.1f, 0.4f, 0.1f, 1.0f));
    m_oUnk84.Set(0, TTRUE);
    m_oUnk84.Set(1, TTRUE);
    m_oUnk84.Set(2, TTRUE);
    m_oUnk84.Set(4, TTRUE);
    m_oListener210.Connect(&m_pAnimD0->m_oEmitter44, this, AnimationEventCallback, 0);
    ANTCharEntity::PlayStateAnimation(m_iUnk88);
    m_iUnk24 = ADefaultCollisionFlags::ms_iFlags | 8;
    TBOOL bTuning = APowerupData::ms_pSingleton != TNULL;
    if (bTuning == 1)
        m_fUnk2A8 = APowerupData::ms_pSingleton->GetValue(6);
    {
        TRef<AModelInstance> oModel3(m_pAnimD0->GetModelRef());
        m_iUnk2C0 = oModel3->FindBone(TString8("c_spine"));
    }
    {
        TRef<AModelInstance> oModel4(m_pAnimD0->GetModelRef());
        oModel4->Unk7F05D0AC();
    }
}

ANTCharEntity::~ANTCharEntity()
{
    for (TINT i = 0; i <= 1; i++) {
        if (m_apUnk2A0[i] != TNULL) {
            m_apUnk2A0[i]->DeleteAll();
            if (m_apUnk2A0[i] != TNULL)
                delete m_apUnk2A0[i];
        }
        if (m_apUnk298[i] != TNULL)
            delete (TUINT8 *)m_apUnk298[i];
    }
    m_oListener210.Disconnect();
    if (m_pUnk20->m_pList != TNULL)
        m_pUnk20->m_pList->Destruct(3);
    if (m_pUnk20 != TNULL)
        delete m_pUnk20;
    if (m_pUnk184 != TNULL) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pUnk184);
        if (m_pUnk184 != TNULL)
            delete m_pUnk184;
    }
}

void ANTCharEntity::CreateBaseComponents()
{
    CreateMotor();
    CreateActorComponent();
}

void ANTCharEntity::CreateInputComponent()
{
    APlayerInputComponent *pInput = (APlayerInputComponent *)APlayerInputComponent::ms_oClass.CreateObject();
    static_cast<ANTEntityComponent *>(pInput)->SetOwner(this);
    pInput->m_pUnk0C = this;
    pInput->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pInput);
    pInput->m_pUnk18 = m_oComponents.m_pMotor;
}

void ANTCharEntity::CreateAIComponents()
{
    m_pUnk170 = CreateBehaviour();
    AAIPathFinder *pPathFinder = (AAIPathFinder *)AAIPathFinder::ms_oClass.CreateObject();
    pPathFinder->SetOwner(this);
    pPathFinder->m_pUnk0C = this;
    pPathFinder->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pPathFinder);
    AAIPath *pPath = (AAIPath *)AAIPath::ms_oClass.CreateObject();
    pPath->SetOwner(this);
    pPath->m_pUnk0C = this;
    pPath->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pPath);
    AAIMoveProbe *pProbe = (AAIMoveProbe *)AAIMoveProbe::ms_oClass.CreateObject();
    pProbe->SetOwner(this);
    pProbe->m_pUnk0C = this;
    pProbe->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pProbe);
    AAINavigator *pNavigator = (AAINavigator *)AAINavigator::ms_oClass.CreateObject();
    pNavigator->SetOwner(this);
    pNavigator->m_pUnk0C = this;
    pNavigator->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pNavigator);
    AAISteer *pSteer = (AAISteer *)AAISteer::ms_oClass.CreateObject();
    pSteer->SetOwner(this);
    pSteer->m_pUnk0C = this;
    pSteer->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSteer);
    CreateSchedule();
}

void *ANTCharEntity::CreateBehaviour()
{
    AAIBehaviour *pBehaviour = (AAIBehaviour *)AAIBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ANTCharEntity::CreateSchedule()
{
    AAISchedule *pSchedule = (AAISchedule *)AAISchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void *ANTCharEntity::CreateMotor()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
    pMotor->SetOwner(this);
    pMotor->m_pUnk0C = this;
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pMotor);
    return pMotor;
}

void *ANTCharEntity::CreateActorComponent()
{
    AActorComponent *pActor = (AActorComponent *)AActorComponent::ms_oClass.CreateObject();
    pActor->SetOwner(this);
    pActor->m_pUnk0C = this;
    pActor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pActor);
    pActor->SetUnk10(0);
    return pActor;
}

void ANTCharEntity::ReturnToIdle(TINT a_iForce)
{
    if (a_iForce != 0 || m_oComponents.m_pMotor->IsOnGround() != 0)
        SetState(2, -1.0f);
}

void ANTCharEntity::UpdateJumpStates(TFLOAT a_fDeltaTime)
{
    TINT iState = GetState();
    // A local, not a literal: the original compares >= 0x16 (cmpwi 0x16;
    // bge), which GCC would fold into > 0x15 for a literal.
    TINT iFirst = 0x16;
    if (iState > 6) {
        if (iState <= 0x17) {
            if (iState >= iFirst || iState == 0x14)
                CheckLanding();
        }
    }
}

void ANTCharEntity::CheckLanding()
{
    TVector4 oVelocity;
    switch (GetState()) {
    case 0x14:
    case 0x16:
        m_oComponents.m_pMotor->GetVelocity(oVelocity);
        if (m_oComponents.m_pMotor->FindGroundContact(0.2f, TNULL) != 0 || m_oComponents.m_pMotor->IsOnGround() != 0) {
            if (oVelocity.y >= 0.0f) {
                m_pAnimD0->KillAllAnimations();
                SetState(0x17, -1.0f);
            }
        }
        break;
    case 0x17:
        break;
    }
}

// Slot 11: the character's update.
void ANTCharEntity::Tick(TFLOAT a_fDeltaTime)
{
    TVector4 vOld = m_vTranslation;
    if (m_fUnk2C8 > 0.0f) {
        m_fUnk2C8 -= a_fDeltaTime;
        if (m_fUnk2C8 <= 0.0f) {
            {
                TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
                oModel->m_vUnk50 = TVector4::VEC_ZERO;
            }
            m_fUnk2C8 = 0.0f;
        }
    } else if (m_iUnk2CC == 0) {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->m_vUnk50 = TVector4::VEC_ZERO;
    }
    if (GetState() == 4) {
        ANTWorldEntityAnimated::Tick(a_fDeltaTime);
        return;
    }
    if (m_fUnk178 > 0.0f)
        m_fUnk178 -= a_fDeltaTime;
    if (IsPlayerControlled())
        UpdateJumpStates(a_fDeltaTime);
    UpdateStateAnimation(a_fDeltaTime);
    SetCentre(m_pUnk20, GetCentre());
    UpdateFacing(a_fDeltaTime);
    UpdateScale(a_fDeltaTime);
    if (m_iUnk188 == 1) {
        if (m_iUnk180 < m_iUnk17C / 4)
            static_cast<ABarHudElement *>(m_pUnk184)->SetFlashing(1);
        else if (static_cast<ABarHudElement *>(m_pUnk184)->m_iUnk20 == 1)
            static_cast<ABarHudElement *>(m_pUnk184)->SetFlashing(0);
    }
    if (!m_oComponents.m_pMotor->IsOnGround()) {
        if (m_fUnk228 > 0.0f) {
            m_fUnk228 -= a_fDeltaTime;
        } else {
            m_oComponents.m_pMotor->SetGravityDisabled(0);
            if (GetState() != 0x92 && GetState() != 0x85 && GetState() != 0x8A)
                m_oComponents.m_pMotor->SetMovementLocked(0);
        }
    }
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_fUnk168 += a_fDeltaTime;
    if (IsAttacking()) {
        m_fUnk168 = 0.0f;
        if (AttackDrawsHelp() == 1)
            SetCallingForHelp(1);
    }
    for (TINT i = 0; i <= 1; i++) {
        if (m_apUnk298[i] != TNULL && m_apUnk298[i]->m_iOn != 0)
            UpdateTrail(i, a_fDeltaTime);
    }
    if (IsPlayerControlled()) {
        ACameraController *pCamera = ACameraController::ms_pSingleton;
        if (pCamera->m_iMode == 2) {
            const TVector4 *pCentre = pCamera->GetLookAtPoint();
            TFLOAT fRadius = pCamera->GetFarViewRadius();
            TFLOAT fOld = TVector4::DistanceXZ(*pCentre, vOld);
            TFLOAT fNew = TVector4::DistanceXZ(*pCentre, GetTranslation());
            if (fOld < fRadius) {
                if (fNew >= fRadius) {
                    TVector4 vPosition(vOld.x, GetTranslation().y, vOld.z, 1.0f);
                    ANTWorldEntityAnimated::SetPosition(vPosition);
                }
                if (fRadius - TVector4::DistanceXZ(*pCentre, GetTranslation()) <= 0.1f) {
                    TVector4 vDirection = GetTranslation() - *pCentre;
                    vDirection.NormaliseXZ();
                    pCamera->AddPoint(vDirection);
                }
            } else {
                if (fNew > fOld) {
                    TVector4 vPosition(vOld.x, GetTranslation().y, vOld.z, 1.0f);
                    ANTWorldEntityAnimated::SetPosition(vPosition);
                }
                TVector4 vDirection = GetTranslation() - *pCentre;
                vDirection.NormaliseXZ();
                pCamera->AddPoint(vDirection);
            }
        }
    }
    AMotorComponentView *pMotor = m_oComponents.GetMotor();
    if (pMotor->IsOnGround() && pMotor->IsOnTerrain()) {
        if (m_oComponents.GetMoveProbe()->IsStandablePosition(GetCentre(), g_fUnk80195A9C, 0, 2.0f)) {
            GetPosition(m_vUnk2D0);
            m_vUnk2D0.y -= 0.2f;
            if (m_iUnk2B4 != 0) {
                ANTCharEntity *pOther = reinterpret_cast<ANTCharEntity *>(m_pUnk2B8);
                SetRespawn(pOther, m_vUnk2D0);
            }
        }
    }
}

void ANTCharEntity::PreRenderUpdate()
{
    ANTWorldEntity::PreRenderUpdate();
}

void ANTCharEntity::UpdateScale(TFLOAT a_fDeltaTime)
{
    if (m_fUnk240 != m_fUnk23C) {
        m_fUnk260 += a_fDeltaTime;
        if (m_fUnk260 >= 1.0f)
            m_fUnk240 = m_fUnk23C;
        else
            m_fUnk240 = m_fUnk240 - (m_fUnk238 - m_fUnk23C) * a_fDeltaTime;
        if (m_fUnk23C < m_fUnk238) {
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk240;
                m_pUnk20->m_vHalfSize = vScaled;
            }
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk240;
                ANTWorldEntity::SetHalfSize(vScaled);
            }
            UpdateRadius();
        }
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->m_vScale.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    }
    if (IsResized() != 0) {
        if (m_fUnk230 < 0.0f) {
            if (CanGrow() != 0) {
                SetScale(1.0f);
                return;
            }
        }
        m_fUnk230 = m_fUnk230 - a_fDeltaTime;
    }
}

// Gives the character to the player (a_iMode 1: the AI components stop,
// the input component starts) or to the AI (0).
void ANTCharEntity::SetPlayerControlled(TINT a_iMode)
{
    if (a_iMode != 0 && FindComponent<APlayerInputComponent>() == TNULL)
        return;
    if (a_iMode == 0 && FindComponent<AAISchedule>() == TNULL)
        return;
    if (a_iMode == 1) {
        FindComponent<AAISchedule>()->SetUnk10(0);
        FindComponent<AAIBehaviour>()->SetUnk10(0);
        FindComponent<AAINavigator>()->SetUnk10(0);
        if (FindComponent<APlayerInputComponent>())
            FindComponent<APlayerInputComponent>()->SetUnk10(1);
        m_fUnk160 = 0.0f;
    } else {
        FindComponent<AAISchedule>()->SetUnk10(1);
        FindComponent<AAIBehaviour>()->SetUnk10(1);
        FindComponent<AAINavigator>()->SetUnk10(1);
        if (FindComponent<APlayerInputComponent>())
            FindComponent<APlayerInputComponent>()->SetUnk10(0);
        if (!IsDead())
            ResetComponents();
        m_fUnk160 = 0.0f;
    }
    m_iUnk284 = a_iMode;
    if (!IsDead())
        SetState(2, -1.0f);
}

void ANTCharEntity::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vHalfSize = a_rcColour;
    ANTWorldEntity::SetHalfSize(a_rcColour);
    UpdateRadius();
    m_vUnk250 = a_rcColour;
}

void ANTCharEntity::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState != GetState()) {
        ANTWorldEntity::SetState(a_iState, a_fTime);
        AMotorComponentView *pMotor = m_oComponents.m_pMotor;
        switch (a_iState) {
        case 0:
            pMotor->SetMaxSpeed(m_fUnk158 * m_fUnk160 + m_fUnk158);
            break;
        case 1:
            pMotor->SetMaxSpeed(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            break;
        case 0x14:
            m_iUnk2B0 = 0;
            break;
        // Two cases with the same body: jump2 merges them with case 1's,
        // but before that the extra copy's reads of this keep it ahead of
        // a_iState in global allocation (this in r31, as in the original).
        case 2:
        case 3:
            pMotor->SetMaxSpeed(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            break;
        case 0xB:
        case 0xE:
        case 0x16:
        case 0x81:
            pMotor->SetMaxSpeed(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            break;
        case 0xC:
        case 0xD:
            pMotor->SetMaxSpeed(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            LaunchKnockback(0);
            break;
        case 0x17:
            AParticleManager::ms_pSingleton->StartEffect(lbl_80196F44, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
            break;
        case 5:
        case 6:
        case 0x7A:
        case 0x7C:
        case 0x7D:
        case 0x7F:
        case 0x80:
        case 0x82:
        case 0x83:
        case 0xAB:
            pMotor->StopImmediate();
            pMotor->SetMaxSpeed(0.0f);
            break;
        }
        PlayStateAnimation(a_iState);
    }
}

TBOOL ANTCharEntity::IsBusy()
{
    TINT iState = GetState();
    switch (iState) {
    case 0:
    case 1:
    case 2:
    case 15:
    case 16:
        return 0;
    }
    return 1;
}

// Turns the motor towards the entity at 0x16C, unless the motor already
// moves away from it (its direction on XZ points the other way).
void ANTCharEntity::TurnTowardsTarget()
{
    if (m_pUnk16C) {
        TVector4 vFacing = m_pUnk16C->GetTranslation() - GetTranslation();
        vFacing.NormaliseXZ();
        TVector4 vVelocity;
        m_oComponents.m_pMotor->GetVelocity(vVelocity);
        TVector4 vDirection = vVelocity;
        vDirection.NormaliseXZ();
        if (vVelocity.MagnitudeSqXZ() != 0.0f && vDirection.x * vFacing.x + vDirection.z * vFacing.z <= 0.0f)
            return;
        m_oComponents.m_pMotor->SetFacing(vFacing);
    }
}

TBOOL ANTCharEntity::AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<ANTCharEntity *>(a_pCaller)->HandleAnimationEvents(static_cast<AAnimationBreakpoint *>(a_pOwner),
                                                                static_cast<AAnimationEventsView *>(a_pData));
}

TBOOL ANTCharEntity::HandleAnimationEvents(AAnimationBreakpoint *a_pBreakpoint, AAnimationEventsView *a_pList)
{
    for (TINT i = 0, iCount = a_pList->GetCount(); i < iCount; i++) {
        TUnk7F19D954Entry *pEntry = &a_pList->m_aEntries[i];
        switch (pEntry->m_iType) {
        case 0:
            OnEntityBreakpoint(a_pBreakpoint, pEntry);
            break;
        case 1:
            OnAnimationEnd(a_pBreakpoint, pEntry);
            break;
        case 2:
            OnAnimationBreakpoint(a_pBreakpoint, pEntry->m_pBreakpoint);
            break;
        }
    }
    return 1;
}

// Slot 33: a hit of kind a_iId from a_pUnk (the sender's TObject, 0x18 into
// its entity) at *a_pOut. 0x8B hands the character to the sender and 0x8C
// gives it back; otherwise a character that slot 81 says is not under AI
// passes the hit to its behaviour, and the others flinch, take the
// knockback (slot 98) and lose health.
void ANTCharEntity::HandleMessage(void *a_pUnk, TINT a_iId, TVector4 *a_pOut)
{
    switch (a_iId) {
    case 0x8B:
        if (CanBeControlled()) {
            m_pAnimD0->KillAllAnimations();
            m_oComponents.GetMotor()->SetMovementLocked(0);
            SetControlled(1, reinterpret_cast<TObject *>(SenderEntity(a_pUnk)));
            SetState(2, -1.0f);
            return;
        }
        break;
    case 0x8C:
        SetControlled(0, TNULL);
        return;
    }
    if (!IsPlayerControlled()) {
        m_oComponents.m_pBehaviour->HandleMessage((TObject *)a_pUnk, a_iId, *a_pOut);
        return;
    }
    if (IsKnockedBack() == 1)
        return;
    if (m_fUnk178 <= 0.0f && (IsEnemyAttack(a_iId) == 1 || IsPropAttack(a_iId) == 1) && !IsDead() &&
        GetState() != 0x85 && GetState() != 0x86 && (!IsShielding() || ShowsHitEffect(a_iId) == 0)) {
        StartHitFlash();
        TVector4 vDir = *a_pOut - GetTranslation();
        vDir.NormaliseXZ();
        AParticleManager::ms_pSingleton->StartEffect(lbl_80196FC0, GetCentre(), vDir, TTRUE);
        AGlowManagerView::ms_pSingleton->StartStunRing(this);
        if (a_pOut != TNULL) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iUnkC4 != 0)
                    StartKnockback(SenderEntity(a_pUnk)->m_iUnkC4, &(GetTranslation() - *a_pOut));
            } else {
                StartKnockback(GetAttackKnockback(a_iId), &(GetTranslation() - *a_pOut));
            }
        } else if (SenderEntity(a_pUnk) != TNULL) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iUnkC4 != 0)
                    StartKnockback(SenderEntity(a_pUnk)->m_iUnkC4, &(GetTranslation() - SenderEntity(a_pUnk)->GetTranslation()));
            } else {
                StartKnockback(GetAttackKnockback(a_iId), &(GetTranslation() - SenderEntity(a_pUnk)->GetTranslation()));
            }
        }
        StopActions((TINT)a_pUnk, a_iId, (TINT)a_pOut);
        TINT iDamage = 0;
        if (!IsInvulnerable()) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iUnkC8 > 0)
                    iDamage = -SenderEntity(a_pUnk)->m_iUnkC8;
            } else {
                iDamage = -GetAttackDamage(a_iId);
            }
        }
        switch (GetHitEffectKind(a_iId)) {
        case 1:
            AddLife(iDamage);
            break;
        case 2:
            if (IsA(&APlayerEntity::ms_oClass))
                static_cast<APlayerEntity *>(this)->AddEnergy(iDamage);
            break;
        case 0:
            break;
        }
    } else if (IsShielding() == 1 && (IsEnemyAttack(a_iId) == 1 || IsPropAttack(a_iId) == 1) &&
               IsA(&APlayerEntity::ms_oClass)) {
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(this);
        if (!pPlayer->HasUnk2F4()) {
            TINT iDamage = a_iId == 0x69 ? -SenderEntity(a_pUnk)->m_iUnkC8 : -GetAttackDamage(a_iId);
            pPlayer->AddEnergy((TINT)(AGameplayData::ms_pSingleton->m_pUnk20->m_fUnk88 * (TFLOAT)iDamage));
        }
    }
    if (GetState() == 0x85 && a_iId == 0x68) {
        SetState(0x86, -1.0f);
        SetState(2, -1.0f);
        AddLife(-GetAttackDamage(0x68));
    }
}

void ANTCharEntity::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    TINT iState = GetState();
    if (iState != 0x14) {
        if (iState == 0x17) {
            const TPString8 &rName = static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName;
            if (rName == lbl_801970E0 || rName == lbl_801970DC) {
                ReturnToIdle(1);
                AToshiAnimationRef *pAnim = m_pAnimD0->m_oUnk18.GetMainAnimation();
                if (pAnim != TNULL) {
                    pAnim->SetWeight(1.0f);
                    pAnim->m_pSkeleton->UpdateState();
                }
            } else if (rName == lbl_801970D8) {
                SetState(1, -1.0f);
                AToshiAnimationRef *pAnim = m_pAnimD0->m_oUnk18.GetMainAnimation();
                if (pAnim != TNULL) {
                    pAnim->SetWeight(1.0f);
                    pAnim->m_pSkeleton->UpdateState();
                }
            } else {
                SetState(2, -1.0f);
            }
        }
    } else {
        if (lbl_801970EC == static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName ||
            lbl_801970F4 == static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName ||
            lbl_801970F0 == static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName)
            SetState(0x16, -1.0f);
    }
    TPooledString8 *pName = static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName.GetPtr();
    if (pName == s_strANTCharEntityKnockDown.m_oString.GetPtr()) {
        reinterpret_cast<AAnimatableObject *>(a_pBreakpoint)->PlayAnimation(s_strANTCharEntityRestart.m_oString);
        return;
    }
    if (pName == s_strANTCharEntityRestart.m_oString.GetPtr()) {
        if (m_oComponents.m_pUnk14->m_iUnk10 == 0) {
            m_oComponents.m_pMotor->SetFaceVelocity(1);
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
            m_oComponents.m_pMotor->StopImmediate();
            SetState(2, -1.0f);
            SetPlayerControlled(IsPlayerControlled());
        }
    } else {
        if (pName == lbl_80197104.GetPtr()) {
            m_oComponents.m_pMotor->SetFaceVelocity(1);
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
            ReturnToIdle(1);
            return;
        }
        if (pName == lbl_801971D8.GetPtr()) {
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
            m_oComponents.m_pMotor->SetFaceVelocity(1);
            ReturnToIdle(1);
        }
    }
}

void ANTCharEntity::GetTurnSettings(TINT a_iState, TVector4 &a_rOut)
{
    static const TFLOAT s_fScale = lbl_801984C8 * 4.0f;
    static TUnkStateParams s_aParams[3] = {
        { lbl_801984D0, 0.1f, 18.0f, 18.0f },
        { s_fScale, 0.1f, 18.0f, 18.0f },
        { lbl_801984C8, 0.1f, 21.0f, 19.0f },
    };
    switch (a_iState) {
    case 0x84:
        a_rOut = *(const TVector4 *)&s_aParams[1];
        break;
    case 0x10:
        a_rOut = *(const TVector4 *)&s_aParams[2];
        break;
    default:
        a_rOut = *(const TVector4 *)&s_aParams[0];
        break;
    }
}

void ANTCharEntity::UpdateFacing(TFLOAT a_fDeltaTime)
{
    {
        TVector4 vDirection = m_oComponents.m_pMotor->GetFacing();
        vDirection.NormaliseXZ();
        TVector4 vUnk;
        GetTurnSettings(GetState(), vUnk);
        if (TurnToDirection(vDirection, a_fDeltaTime, m_fUnk234, GetTurnTolerance(), vUnk.x, vUnk.y, vUnk.z, vUnk.w) == 1)
            m_fUnk234 = 0.0f;
    }
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    oModel->SetPositionAndDirection(m_vTranslation, GetFacing());
}

// The animation of a move (a_iMove 20, 22 or 23): one set unless the motor's
// slot 11 is below lbl_801959C0, another then; none for other moves.
TPString8 ANTCharEntity::GetJumpAnimation(TINT a_iMove)
{
    if (m_oComponents.m_pMotor->GetCurrentSpeed() >= lbl_801959C0) {
        switch (a_iMove) {
        case 20:
            return lbl_801970EC;
        case 22:
            return lbl_801970CC;
        case 23:
            return lbl_801970D8;
        }
    } else {
        switch (a_iMove) {
        case 20:
            return lbl_801970F4;
        case 22:
            return lbl_801970D4;
        case 23:
            return lbl_801970E0;
        }
    }
    return TPString8();
}

// Plays the animation of a state (slot 133) unless it already plays.
void ANTCharEntity::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 20:
        if (!m_pAnimD0->IsPlayingAnimation(GetJumpAnimation(20)))
            m_pAnimD0->PlayAnimation(GetJumpAnimation(a_iState));
        break;
    case 22:
        if (!m_pAnimD0->IsPlayingAnimation(GetJumpAnimation(22))) {
            m_pAnimD0->PlayAnimation(GetJumpAnimation(a_iState));
            AAnimatableObject *pAnim = m_pAnimD0;
            AToshiAnimationRef *pRef = pAnim->m_oUnk18.FindAnimationRef(GetJumpAnimation(a_iState));
            if (pRef)
                pRef->SetSpeed(1.3f);
        }
        break;
    case 23:
        if (!m_pAnimD0->IsPlayingAnimation(GetJumpAnimation(23))) {
            m_pAnimD0->PlayAnimation(GetJumpAnimation(a_iState));
            AToshiAnimationRef *pRef = m_pAnimD0->m_oUnk18.GetMainAnimation();
            if (pRef) {
                pRef->SetWeight(1.0f);
                pRef->m_pSkeleton->UpdateState();
            }
        }
        break;
    case 3:
        if (!m_pAnimD0->IsPlayingAnimation(lbl_801971D8)) {
            m_pAnimD0->PlayAnimation(lbl_801971D8);
            SetStateTimeOut(m_pAnimD0->GetAnimationDuration(lbl_801971D8));
        }
        break;
    case 1:
        if (!m_pAnimD0->IsPlayingAnimation(lbl_801971EC))
            m_pAnimD0->PlayAnimation(lbl_801971EC);
        break;
    case 14:
        if (!m_pAnimD0->IsPlayingAnimation(lbl_80196FF0))
            m_pAnimD0->PlayAnimation(lbl_80196FF0);
        break;
    case 0:
        if (!m_pAnimD0->IsPlayingAnimation(lbl_801972C4))
            m_pAnimD0->PlayAnimation(lbl_801972C4);
        break;
    case 11:
        if (!m_pAnimD0->IsPlayingAnimation(s_strANTCharEntityKnockDown.m_oString) && m_pAnimD0->HasAnimation(s_strANTCharEntityKnockDown.m_oString) == TTRUE)
            m_pAnimD0->PlayAnimation(s_strANTCharEntityKnockDown.m_oString);
        break;
    case 12:
    case 0x81:
        if (!m_pAnimD0->IsPlayingAnimation(lbl_80197104))
            m_pAnimD0->PlayAnimation(lbl_80197104);
        break;
    case 13:
        switch (m_iUnk280) {
        case 5:
        case 6:
            if (!m_pAnimD0->IsPlayingAnimation(lbl_80197104))
                m_pAnimD0->PlayAnimation(lbl_80197104);
            break;
        case 8:
        case 9:
            if (!m_pAnimD0->IsPlayingAnimation(lbl_80197108))
                m_pAnimD0->PlayAnimation(lbl_80197108);
            break;
        }
        break;
    case 2:
    case 5:
        if (!m_pAnimD0->IsPlayingAnimation(lbl_801970A8)) {
            m_pAnimD0->PlayAnimation(lbl_801970A8);
            m_pAnimD0->StopAnimation(lbl_801972C4);
            m_pAnimD0->StopAnimation(lbl_801971EC);
        }
        break;
    }
}

void ANTCharEntity::OnStateTimedOut()
{
    if (GetState() == 6)
        ReturnToIdle(1);
}

void ANTCharEntity::UpdateStateAnimation(TFLOAT)
{
    AMotorComponentView *pMotor = m_oComponents.m_pMotor;
    switch (GetState()) {
    case 1:
    case 14: {
        TPString8 strAnim;
        if (GetState() == 1)
            strAnim = lbl_801971EC;
        else
            strAnim = lbl_80196FF0;
        if (m_pAnimD0->IsPlayingAnimation(strAnim) != 0) {
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
            TFLOAT fSpeed = TMath::Max(fRatio, lbl_801959C4);
            m_pAnimD0->SetAnimationSpeed(strAnim, fSpeed);
        } else {
            m_pAnimD0->PlayAnimation(strAnim);
        }
        return;
    }
    case 0:
        if (m_pAnimD0->IsPlayingAnimation(lbl_801972C4) != 0) {
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
            TFLOAT fSpeed = TMath::Max(fRatio, lbl_801959C8);
            m_pAnimD0->SetAnimationSpeed(lbl_801972C4, fSpeed);
            return;
        }
        m_pAnimD0->PlayAnimation(lbl_801972C4);
        return;
    case 2:
        TBOOL bPlaying = m_pAnimD0->m_oUnk18.GetMainAnimation() != TNULL;
        if (bPlaying == 0)
            m_pAnimD0->PlayAnimation(lbl_801970A8);
        break;
    }
}

void ANTCharEntity::SetScale(TFLOAT a_fScale)
{
    TFLOAT fCurrent = m_fUnk240;
    if (a_fScale != fCurrent) {
        TBOOL bGrow = a_fScale > fCurrent;
        m_fUnk238 = fCurrent;
        m_fUnk260 = 0.0f;
        m_fUnk23C = a_fScale;
        if (bGrow) {
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk23C;
                m_pUnk20->m_vHalfSize = vScaled;
            }
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk23C;
                ANTWorldEntity::SetHalfSize(vScaled);
            }
            UpdateRadius();
        }
    }
}

TINT ANTCharEntity::CanGrow()
{
    TVector4 vStart = m_vTranslation;
    TVector4 *pExtent = &m_vUnk250;
    AGroundSearchFunctorBase oFilter;
    vStart.y -= pExtent->y;
    return ACollisionManager2::ms_pSingleton->CollideAABB(vStart, pExtent, m_pUnk20, &oFilter, 0, -0xB1, 0x27) == TNULL;
}

// The scripted sequence instructions (slot 5): 0 places the character, 2
// walks it to a position (through its actor component), 1 turns it.
TBOOL ANTCharEntity::StartInstruction(TINT a_iType, void *a_pInstruction)
{
    if (!IsIdle())
        return TFALSE;
    switch (a_iType) {
    case 0: {
        ASSeq::PlaceInstruction *pPlace = (ASSeq::PlaceInstruction *)a_pInstruction;
        TVector4 vPos(pPlace->m_fX, pPlace->m_fY, pPlace->m_fZ, 1.0f);
        vPos.Multiply(-1.0f);
        vPos.x = -vPos.x;
        SetMatrix(TMatrix44::IDENTITY);
        SetPosition(vPos);
        m_vUnk2D0 = vPos;
        m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
        TMatrix44 mTransform = GetTransform();
        mTransform.RotateY2(pPlace->m_fYaw * 0.017453294f);
        SetMatrix(mTransform);
        m_oComponents.m_pMotor->SetFacing(GetFacing());
        m_iUnk30 = a_iType;
        break;
    }
    case 2: {
        ASSeq::WalkInstruction *pWalk = (ASSeq::WalkInstruction *)a_pInstruction;
        TVector4 vPos(pWalk->m_fX, pWalk->m_fY, pWalk->m_fZ, 1.0f);
        vPos.Multiply(-1.0f);
        vPos.x = -vPos.x;
        FindComponent<AActorComponent>()->StartMove(vPos.x, vPos.y, vPos.z, pWalk->m_iUnk18 == 1);
        m_iUnk30 = 1;
        break;
    }
    case 1: {
        ASSeq::TurnInstruction *pTurn = (ASSeq::TurnInstruction *)a_pInstruction;
        ((AActorComponent *)m_oComponents.m_pUnk14)->StartTurn(pTurn->m_fAngle, pTurn->m_fTime);
        m_iUnk30 = 2;
        break;
    }
    default:
        return ANTWorldEntityAnimated::StartInstruction(a_iType, a_pInstruction);
    }
    return TTRUE;
}

// Slot 6, as ACrocker's and ACalamitous's: a scripted sequence takes
// (a_iUnk1 != 0) or gives back control. It first drops the attachments and
// particle effects, as ANTWorldEntityAnimated's does.
TBOOL ANTCharEntity::SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_pEntity = TNULL;
        m_aAttachments[i].m_iBone = -1;
    }
    m_iNumAttachments = 0;
    for (TINT j = 0; j < 5; j++) {
        if (m_aParticles[j].m_pSystem)
            m_aParticles[j].m_pSystem->Kill();
        m_aParticles[j].m_pSystem = TNULL;
        m_aParticles[j].m_iBone = -1;
    }
    m_iNumParticles = 0;
    if (a_iUnk1 != 0) {
        if (FindComponent<AActorComponent>()->m_iUnk10 == 0) {
            m_pUnk2C = ASSeqController::ms_pSingleton->TakeSlot();
            if (IsVisible())
                m_ucUnkB8 |= 8;
            else
                m_ucUnkB8 &= ~8;
            SetState(5, -1.0f);
            m_pUnk2C->m_oUnk10 = GetTransform();
            m_pUnk2C->m_iUnk54 = m_iUnk24;
            m_iUnk24 = 0x240;
            SetVisible(1);
            m_iUnk30 = 0;
            TINT i = 0;
            T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
            for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
                m_pUnk2C->m_oUnk50.SetBit(i, it->m_iUnk10);
                it->SetUnk10(0);
                i++;
            }
            FindComponent<AGndMotorComponent>()->SetUnk10(1);
            FindComponent<AActorComponent>()->SetUnk10(1);
            return TTRUE;
        }
    } else if (FindComponent<AActorComponent>()->m_iUnk10 != 0) {
        m_iUnk30 = 0;
        TINT i = 0;
        T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
        for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
            it->SetUnk10(m_pUnk2C->m_oUnk50.IsBitSet(i));
            i++;
        }
        if (!ASSeqController::ms_pSingleton->IsActorFlagSet(a_iUnk3, 0)) {
            SetMatrix(m_pUnk2C->m_oUnk10);
            TVector4 vDirection = m_pUnk2C->m_oUnk10.AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            SetFacingDirection(vDirection);
            m_oComponents.m_pMotor->SetFacing(vDirection);
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->SetPositionAndDirection(m_vTranslation, GetFacing());
        }
        m_pAnimD0->KillAllAnimations();
        SetState(2, -1.0f);
        FindComponent<AActorComponent>()->SetUnk10(0);
        m_oComponents.GetNavigator()->Stop(1);
        SetVisible(TestUnkB8(8));
        m_iUnk24 = m_pUnk2C->m_iUnk54;
        ASSeqController::ms_pSingleton->FreeSlot(m_pUnk2C);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ANTCharEntity::UpdateInstruction(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk)
{
    TINT iValue;
    switch (m_iUnk30) {
    case 1:
        iValue = *(TINT *)((TUINT8 *)m_oComponents.m_pUnk14 + 0x44);
        if (iValue == 0) {
            m_iUnk30 = iValue;
            return TTRUE;
        }
        break;
    case 2:
        iValue = *(TINT *)((TUINT8 *)m_oComponents.m_pUnk14 + 0x18);
        if (iValue == 0) {
            m_iUnk30 = iValue;
            return TTRUE;
        }
        break;
    default:
        return ANTWorldEntityAnimated::UpdateInstruction(a_iMode, a_pInstance, a_fUnk);
    }
    return TFALSE;
}

void ANTCharEntity::UpdatePendingLife(TFLOAT a_fDeltaTime)
{
    TFLOAT fTimer = m_fUnk290;
    if (fTimer < 0.0f || (m_fUnk290 = fTimer - a_fDeltaTime, (m_fUnk290 < 0.0f))) {
        m_fUnk290 = m_fUnk290 + 0.01f;
        if (m_iUnk294 > 0) {
            if (m_iUnk294 >= (TINT)GetLifeStep()) {
                m_iUnk180 += (TINT)GetLifeStep();
                m_iUnk294 -= (TINT)GetLifeStep();
            } else {
                m_iUnk180 += m_iUnk294;
                m_iUnk294 = 0;
            }
        } else if (m_iUnk294 < 0) {
            if (m_iUnk294 > -(TINT)GetLifeStep()) {
                m_iUnk180 += m_iUnk294;
                m_iUnk294 = 0;
            } else {
                m_iUnk180 -= (TINT)GetLifeStep();
                m_iUnk294 += (TINT)GetLifeStep();
            }
        }
    }
    if (m_iUnk180 < 0)
        m_iUnk180 = 0;
    if (m_iUnk180 > m_iUnk17C)
        m_iUnk180 = m_iUnk17C;
}

void ANTCharEntity::AddLife(TINT a_iUnk)
{
    m_iUnk294 += a_iUnk;
    m_fUnk178 = 0.75f;
}

TVector4 ANTCharEntity::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (a_rcVec.y > 0.0f) {
        ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(a_pMotor->m_pUnk0C);
        TVector4 vDir = pOwner->GetTranslation() - GetTranslation();
        vDir.NormaliseXZ();
        return vDir;
    }
    return TVector4::VEC_ZERO;
}

TBOOL ANTCharEntity::SetInvulnerable(TINT a_iUnk)
{
    m_fUnk2AC = a_iUnk == 1 ? m_fUnk2A8 : 0.0f;
    if (m_iUnk22C == 1 && a_iUnk == 0) {
        m_iUnk22C = a_iUnk;
        return 1;
    }
    m_iUnk22C = a_iUnk;
    return 0;
}

TBOOL ANTCharEntity::IsGuarded()
{
    if (m_pUnk2B8 != TNULL)
        return reinterpret_cast<ANTCharEntity *>(m_pUnk2B8)->IsGuarded();
    return 0;
}

TINT ANTCharEntity::ChooseKnockbackState(TINT a_iState, TINT a_iSet, const TVector4 *a_pTarget)
{
    if (a_iState >= 7 && a_iState <= 9) {
        if (CanBeLaunched() == 0)
            a_iState -= 3;
    }
    if (a_iState >= 4 && a_iState <= 6) {
        if (CanBeKnockedDown() == 0)
            a_iState = 1;
    }
    if (a_iSet != 0) {
        m_iUnk280 = a_iState;
        if (a_pTarget != TNULL)
            m_vUnk270 = *a_pTarget - GetTranslation();
    }
    return a_iState;
}

// Slot 98: starts the move of state a_iState towards a_pTarget (flattened;
// the facing when it is zero): the jumps 1-3 give the motor their speed
// along it, the others go to slot 102.
void ANTCharEntity::StartKnockback(TINT a_iState, const TVector4 *a_pTarget)
{
    if (!CanBeKnockedBack())
        return;
    TVector4 vTarget = *a_pTarget;
    vTarget.y = 0.0f;
    if (vTarget.MagnitudeSq() == 0.0f)
        vTarget = GetFacing();
    TINT iState = ChooseKnockbackState(a_iState, 1, &vTarget);
    switch (iState) {
    case 1: {
        m_iUnk280 = iState;
        m_vUnk270 = vTarget;
        StartKnockback1();
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk00 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk00);
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk00, -15.0f);
        m_oComponents.m_pMotor->SetSteeringEnabled(0);
        break;
    }
    case 2: {
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk04 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk04);
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk04, -15.0f);
        m_oComponents.m_pMotor->Push(vJump * 0.1f, 0.0f, -15.0f);
        m_oComponents.m_pMotor->SetSteeringEnabled(0);
        StartKnockback2(vJump);
        break;
    }
    case 3: {
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk08 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk08);
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk08, -15.0f);
        m_oComponents.m_pMotor->Push(vJump * 0.1f, 0.0f, -15.0f);
        TVector4 vFacing = vJump;
        vFacing.Negate3(vFacing);
        vFacing.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vFacing);
        m_oComponents.m_pMotor->SetSteeringEnabled(0);
        StartKnockback3(vJump);
        break;
    }
    case 4:
        StartKnockbackFall(4, vTarget);
        break;
    case 5:
        StartKnockbackFall(5, vTarget);
        break;
    case 6:
        StartKnockbackFall(6, vTarget);
        break;
    case 7:
        StartKnockbackFall(7, vTarget);
        break;
    case 8:
        StartKnockbackFall(8, vTarget);
        break;
    case 9:
        StartKnockbackFall(9, vTarget);
        break;
    }
}

void ANTCharEntity::StartKnockback1()
{
    if (IsPlayerControlled() == 1) {
        SetState(3, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->StartSchedule(4);
}

void ANTCharEntity::StartKnockback2(const TVector4 &a_rcDirection)
{
    if (IsPlayerControlled() == 1) {
        SetState(0x81, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->StartSchedule(5);
}

void ANTCharEntity::StartKnockback3(const TVector4 &a_rcDirection)
{
    if (IsPlayerControlled() == 1) {
        SetState(0xB, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->StartSchedule(6);
}

void ANTCharEntity::StartKnockbackFall(TINT a_iState, const TVector4 &a_rcTarget)
{
    m_iUnk280 = a_iState;
    m_vUnk270 = a_rcTarget;
    if (IsPlayerControlled() == 1) {
        switch (a_iState) {
        case 4:
        case 7:
            SetState(0xC, -1.0f);
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            SetState(0xD, -1.0f);
            break;
        }
    } else {
        switch (a_iState) {
        case 4:
        case 7:
            FindComponent<AAISchedule>()->StartSchedule(9);
            break;
        case 5:
        case 8:
            FindComponent<AAISchedule>()->StartSchedule(0xA);
            break;
        case 6:
        case 9:
            FindComponent<AAISchedule>()->StartSchedule(0xB);
            break;
        }
    }
}

TFLOAT ANTCharEntity::GetCameraDistance()
{
    TVector4 vCamera = ACameraManager::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
    TVector4 vPosition = GetTranslation();
    TVector4 vDelta = vPosition - vCamera;
    return vDelta.Magnitude();
}

TVector4 ANTCharEntity::GetCameraOffset()
{
    return GetTranslation() - ACameraManager::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
}

TBOOL ANTCharEntity::IsKnockedBack()
{
    if (GetState() == 3 || GetState() == 0x81 || GetState() == 0xB || GetState() == 0xC
        || GetState() == 0xD)
        return 1;
    return m_oComponents.m_pMotor->GetPushTime() > 0.0f;
}

TINT ANTCharEntity::GetTouchAttack(TINT) { return -1; }

TBOOL ANTCharEntity::CanJumpBetween(const TVector4 &a_rcStart, const TVector4 &a_rcGoal)
{
    const TFLOAT fMaxRise = 1.7f;
    TFLOAT fDx = a_rcGoal.x - a_rcStart.x;
    TFLOAT fDz = a_rcGoal.z - a_rcStart.z;
    TFLOAT fDistSq = fDx * fDx + fDz * fDz;
    if (fDistSq > 6.25f || fDistSq < 0.09f)
        return 0;
    return TMath::Abs(a_rcStart.y - a_rcGoal.y) <= fMaxRise;
}

TBOOL ANTCharEntity::CanStandOn(ANTWorldEntity *a_pOther)
{
    if (a_pOther->IsA(&APropTramp::ms_oClass) || a_pOther->IsA(&APropTrampPlatform::ms_oClass))
        return 0;
    return 1;
}

// Samples trail a_iIndex: when its timer runs out, the oldest node takes
// the current position and time and goes to the front, and the trail's
// direction becomes the weighted mean of the steps between the samples.
void ANTCharEntity::UpdateTrail(TINT a_iIndex, TFLOAT a_fDeltaTime)
{
    TUnkTrailState *pState = m_apUnk298[a_iIndex];
    pState->m_fTimer -= a_fDeltaTime;
    if (pState->m_fTimer > 0.0f)
        return;
    pState->m_fTimer = g_aTrailTimes[a_iIndex][0];
    TINT iCount = 0;
    AWeaponTrail *pNode = static_cast<AWeaponTrail *>(m_apUnk2A0[a_iIndex]->PopBack());
    pNode->m_vUnk10 = m_vTranslation;
    pNode->m_fUnk20 = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime;
    pNode->InsertAfter(&m_apUnk2A0[a_iIndex]->m_oRoot);
    T2SList<AWeaponTrail>::Iterator it = m_apUnk2A0[a_iIndex]->Begin();
    T2SList<AWeaponTrail>::Iterator itPrev = it;
    T2SList<AWeaponTrail>::Iterator itEnd = m_apUnk2A0[a_iIndex]->End();
    it++;
    pState->m_vUnk10 = TVector4::VEC_ZERO;
    TFLOAT fWeight = 1.0f;
    while (it != itEnd) {
        TVector4 vStep;
        vStep = itPrev->m_vUnk10 - it->m_vUnk10;
        if (vStep.MagnitudeSq() > 0.01f) {
            pState->m_vUnk10.Add((itPrev->m_vUnk10 - it->m_vUnk10) * fWeight);
            fWeight -= g_aTrailTimes[a_iIndex][1];
            fWeight = TMath::Max(0.0f, fWeight);
            iCount++;
        }
        it++;
        itPrev++;
    }
    if (iCount != 0) {
        pState->m_vUnk10.Divide(iCount);
        if (pState->m_vUnk10.MagnitudeSqXZ() > 0.01f) {
            pState->m_vUnk20 = pState->m_vUnk10;
            pState->m_vUnk20.y = 0.0f;
        }
    }
}

void ANTCharEntity::EnableTrail(TINT a_iIndex, TINT a_iOn)
{
    if (m_apUnk298[a_iIndex] == TNULL && a_iOn != 0) {
        TUINT8 *pState = new TUINT8[0x30];
        TUtil::MemClear(pState, 0x30);
        m_apUnk298[a_iIndex] = (TUnkTrailState *)pState;
        m_apUnk2A0[a_iIndex] = new T2SList<AWeaponTrail>;
        for (TINT i = 0; i < 0x14; i++) {
            AWeaponTrail *pNode = new AWeaponTrail;
            pNode->m_vUnk10 = m_vTranslation;
            pNode->m_fUnk20 = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime;
            m_apUnk2A0[a_iIndex]->PushBack(pNode);
        }
        m_apUnk298[a_iIndex]->m_iOn = 1;
        return;
    }
    TUnkTrailState *pState = m_apUnk298[a_iIndex];
    if (pState != TNULL && pState->m_iOn != 0 && a_iOn == 0) {
        T2SList<AWeaponTrail> *pList = m_apUnk2A0[a_iIndex];
        pList->DeleteAll();
        if (m_apUnk2A0[a_iIndex] != TNULL)
            delete m_apUnk2A0[a_iIndex];
        m_apUnk2A0[a_iIndex] = TNULL;
        delete (TUINT8 *)m_apUnk298[a_iIndex];
        m_apUnk298[a_iIndex] = TNULL;
    }
}

// Slot 103: points the character along the offset to its target (0x270)
// and gives the motor a jump of type a_iType (the state at 0x280 when 0):
// the offset's direction scaled by the type's speed ratio, with the type's
// upward speed.
void ANTCharEntity::LaunchKnockback(TINT a_iType)
{
    TVector4 vJump = m_vUnk270;
    vJump.Normalise();
    TINT iType;
    if (a_iType != 0)
        iType = a_iType;
    else
        iType = m_iUnk280;
    switch (iType) {
    case 1:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk00 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk00);
        vJump.y = 0.0f;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk00, -15.0f);
        break;
    case 4:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fEscortDistance / AGameplayData::ms_pSingleton->m_pUnk18->m_fEscortDistance);
        vJump.y = -AGameplayData::ms_pSingleton->m_pUnk20->m_fUnk28;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fEscortDistance, -15.0f);
        break;
    case 5:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk10 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk10);
        vJump.y = -AGameplayData::ms_pSingleton->m_pUnk20->m_fUnk2C;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk10, -15.0f);
        break;
    case 6:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk14 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk14);
        vJump.y = -AGameplayData::ms_pSingleton->m_pUnk20->m_fUnk30;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk14, -15.0f);
        break;
    case 7:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk18 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk18);
        vJump.y = -AGameplayData::ms_pSingleton->m_pUnk20->m_fUnk34;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk18, -15.0f);
        break;
    case 8:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk1C / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk1C);
        vJump.y = -AGameplayData::ms_pSingleton->m_pUnk20->m_fUnk38;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk1C, -15.0f);
        break;
    case 9:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pUnk14->m_fUnk20 / AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk20);
        vJump.y = -AGameplayData::ms_pSingleton->m_pUnk20->m_fUnk3C;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pUnk18->m_fUnk20, -15.0f);
        break;
    default:
        return;
    }
    TVector4 vFacing;
    vFacing.Set(m_vUnk270.AsVector3());
    vFacing.Negate3();
    vFacing.w = 1.0f;
    vFacing.NormaliseXZ();
    m_oComponents.m_pMotor->SetFacing(vFacing);
    m_oComponents.m_pMotor->SetFaceVelocity(0);
    m_oComponents.m_pMotor->SetSteeringEnabled(0);
    m_oComponents.m_pMotor->SetGravityDisabled(0);
}

void ANTCharEntity::SetPhasedOut(TINT a_iUnk)
{
    if (m_pUnk224 != (void *)a_iUnk) {
        if (IsVisible() != 0)
            AGlowManagerView::ms_pSingleton->StartGlow(this);
    }
    m_pUnk224 = (void *)a_iUnk;
}

void ANTCharEntity::ConnectAnimationEvents()
{
    m_oListener210.Disconnect();
    m_oListener210.Connect(&m_pAnimD0->m_oEmitter44, this, AnimationEventCallback, 0);
}

void ANTCharEntity::ShowPhased(TINT a_iUnk)
{
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        AModelInstance *pModel = oModel;
        if (a_iUnk != 0)
            pModel->m_uiUnk14 |= 8;
        else
            pModel->m_uiUnk14 &= ~8;
    }
    if (m_ucUnkB8 & 0x10) {
        if (a_iUnk != 0)
            AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetFollowerSize());
        else
            AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
    }
}

void ANTCharEntity::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);
    TBOOL bFlag;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        if (!(oModel->m_uiUnk14 & 8))
            bFlag = 0;
        else
            bFlag = 1;
    }
    if (bFlag) {
        if (a_bOn != 0)
            AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetFollowerSize());
        else
            AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
    }
}

void ANTCharEntity::GetTargetPosition(TVector4 &a_rOut)
{
    if (m_iUnk2C0 == -1) {
        ANTWorldEntity::GetTargetPosition(a_rOut);
    } else {
        GetTargetBonePosition(a_rOut);
    }
}

void ANTCharEntity::GetTargetBonePosition(TVector4 &a_rOut)
{
    TMatrix44 oMatrix;
    if (m_iUnk2C0 == -1) {
        GetPosition(a_rOut);
        return;
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->GetBoneMatrix(m_iUnk2C0, oMatrix);
    }
    a_rOut = oMatrix.GetTranslation();
}

TFLOAT ANTCharEntity::GetFollowerSize()
{
    return GetHalfSize()->y * 3.0f;
}

TFLOAT ANTCharEntity::GetAcceleration() { return 8.0f; }

TFLOAT ANTCharEntity::GetDeceleration() { return 16.0f; }

TBOOL ANTCharEntity::IsNearPathEnd()
{
    return m_oComponents.m_pNavigator->GetNumWaypointsLeft() <= 1;
}

void ANTCharEntity::StartHitFlash()
{
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        SetModelScale(oModel, GetHitFlashColour());
    }
    m_fUnk2C8 = 0.2f;
}

// Slot 112: a_iOn 1 hands the character to a_pOther (0x2B4/0x2B8) and
// stops its schedule, behaviour, navigator and motor; 0 gives it back.
void ANTCharEntity::SetControlled(TINT a_iOn, TObject *a_pOther)
{
    if (!CanBeControlled())
        return;
    if (a_iOn == 1) {
        m_iUnk2B4 = a_iOn;
        m_pUnk2B8 = a_pOther;
        FindComponent<AAISchedule>()->SetUnk10(0);
        FindComponent<AAIBehaviour>()->SetUnk10(0);
        FindComponent<AAINavigator>()->SetUnk10(0);
        FindComponent<AMotorComponent>()->SetGroundFriction(10.0f);
        ResetComponents();
    } else {
        m_iUnk2B4 = 0;
        m_pUnk2B8 = TNULL;
        FindComponent<AAISchedule>()->SetUnk10(1);
        FindComponent<AAIBehaviour>()->SetUnk10(1);
        FindComponent<AAINavigator>()->SetUnk10(1);
        FindComponent<AMotorComponent>()->SetGroundFriction(0.0f);
        ResetComponents();
    }
}

void ANTCharEntity::ReturnToSafePosition()
{
    SetPosition(m_vUnk2D0);
    m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
}

inline TBOOL ANTCharEntity::IsPlayerControlled() { return m_iUnk284; }

inline TINT ANTCharEntity::IsDead() { return m_iUnk180 + m_iUnk294 <= 0; }

inline TINT ANTCharEntity::IsInvulnerable() { return m_iUnk22C; }

inline void *ANTCharEntity::GetPhasedOut() { return m_pUnk224; }

inline TFLOAT ANTCharEntity::GetSteerTime() { return 1.5f; }

inline TINT ANTCharEntity::GetMoveProbeFlags() { return m_iUnk164; }

inline TINT ANTCharEntity::IsAttacking() { return 0; }

inline TBOOL ANTCharEntity::SetWeapon(TINT a_iState) { m_iUnk174 = a_iState; return 1; }

inline bool ANTCharEntity::IsResizing() { return m_fUnk240 != m_fUnk23C; }

inline TINT ANTCharEntity::IsResized() { return m_fUnk240 != 1.0f && !IsResizing(); }

inline TINT ANTCharEntity::IsShielding() { return 0; }

inline TBOOL ANTCharEntity::CanBeKnockedDown() { return 0; }

inline TBOOL ANTCharEntity::CanBeLaunched() { return 0; }

inline TINT ANTCharEntity::Unk7F080474() { return 0; }

inline void ANTCharEntity::Unk7F08047C(TFLOAT a_fUnk) { m_fUnk228 = a_fUnk; }

inline TINT ANTCharEntity::CanBeControlled() { return 0; }

inline void ANTCharEntity::PossessedAttack() {}

inline void ANTCharEntity::PossessedChargeAttack(TINT) {}

inline TFLOAT ANTCharEntity::GetChargeTime() { return -1.0f; }

inline TBOOL ANTCharEntity::AttackDrawsHelp() { return 1; }

inline TINT ANTCharEntity::IsCallingForHelp() { return m_iUnk2C4; }

inline void ANTCharEntity::SetCallingForHelp(TINT a_iUnk) { m_iUnk2C4 = a_iUnk; }

inline TINT ANTCharEntity::CanBeKnockedBack() { return 1; }

inline void ANTCharEntity::OnPossessed() {}

inline void ANTCharEntity::StartHitCooldown() { m_fUnk178 = lbl_80197CDC; }

// The word at 0x24 of the object at 0xC of the tuning-data singleton: the
// other units read it as a float (ADannyBehaviour), this one as a word.
inline void *ANTCharEntity::GetLifeStep()
{
    return *reinterpret_cast<void **>(&AGameplayData::ms_pSingleton->m_pUnk0C->m_fUnk24);
}

inline TFLOAT ANTCharEntity::Unk7F0804E0() { return 0.001f; }

inline TFLOAT ANTCharEntity::Unk7F0804EC() { return 0.001f; }

inline TFLOAT ANTCharEntity::GetTurnTolerance() { return 0.05f; }

inline TVector4 ANTCharEntity::GetHitFlashColour() { return TVector4(1.0f, -1.0f, -1.0f, 1.0f); }

inline TINT ANTCharEntity::IsPlayer() { return 0; }

inline void ANTCharEntity::OnAnimationBreakpoint(AAnimationBreakpoint *, void *) {}

inline void ANTCharEntity::OnEntityBreakpoint(AAnimationBreakpoint *, void *) {}

inline void ANTCharEntity::StopActions(TINT, TINT, TINT) {}

inline TBOOL ANTCharEntity::IsCharacter() { return 1; }

inline TINT ANTCharEntity::Unk7F080548() { return 0; }

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT ANTCharEntity_StrippedConstant()
{
    return -1.0f;
}
