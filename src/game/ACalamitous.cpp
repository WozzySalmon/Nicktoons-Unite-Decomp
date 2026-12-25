// Unit 0x7F11399C-0x7F11A790: ACalamitous (include/game/ACalamitous.h),
// the final boss with four turrets and four shields.
#include <new>
// The original's .rodata has this header's "[ERROR]" message and the HAL
// names between "bad_alloc" and this unit's strings.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ACalamitous.h"
#include "game/ACalamitousTurret.h"
#include "game/ACalamitousCollisionEntity.h"
#include "game/ANTEntityManager.h"
#include "game/AMotorComponentView.h"
#include "game/AActorComponent.h"
#include "game/ASSeqController.h"
#include "game/AShield.h"
#include "game/AShieldCalamitous.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/AShieldCalamitousPlankton.h"
#include "game/AShieldCalamitousVlad.h"
#include "game/ACalamitousBehaviour.h"
#include "game/ACalamitousSchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AProjectileManager.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AEnemyManager.h"
#include "game/APlayerManager.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "toshi/TStringManager.h"
#include "game/ASpawnedEnemyView.h"
#include "game/AMarkerView.h"
#include "toshi/TMemory.h"
#include "toshi/TRandom.h"
#include "toshi/TMath.h"
#include "game/ABossData.h"
#include "game/AProjectileVlad.h"
#include "game/AProjectileAirBlastGrenade.h"
#include "game/AProjectilePlanktonPulseGrenade.h"
#include "game/AGameplayData.h"
#include "game/AVladFistAttack.h"
#include "game/AShrinkRayEffect.h"
#include "game/ACameraController.h"
#include "toshi/TBitField.h"
#include "game/AAttackSlots.h"
#include "game/ACollisionObject.h"
#include "game/AApplication.h"
#include "game/AFloatHudElement.h"
#include "game/APropDoorManual.h"
#include "game/APropShieldGenerator.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AModelMarker.h"
#include "game/AVoiceData.h"

TClass ACalamitous::ms_oClass("ACalamitous", &AEnemyBoss::ms_oClass, ACalamitous::CreateTObject, ACalamitous::CreateTObjectInPlace,
                              ACalamitous::InitialiseClass, ACalamitous::DeinitialiseClass, 0x10000, sizeof(ACalamitous), 16);

// The pooled strings at 0x80129D0C..0x80129DA8, built in this unit's
// static initialiser.
TPString8Static s_strACalamitousBoss("calamitousboss");

TPString8Static s_strACalamitousVladIn("Vlad_In");

TPString8Static s_strACalamitousVladOut("Vlad_Out");

TPString8Static s_strACalamitousPlanktonIn("Plankton_In");

TPString8Static s_strACalamitousPlanktonOut("Plankton_Out");

TPString8Static s_strACalamitousCrockerIn("Crocker_In");

TPString8Static s_strACalamitousCrockerOut("Crocker_Out");

TPString8Static s_strACalamitousCalamitousIn("Calamitous_In");

TPString8Static s_strACalamitousCalamitousOut("Calamitous_Out");

TPString8Static s_strACalamitousB1("calamitousb1");

TPString8Static s_strACalamitousB2("calamitousb2");

TPString8Static s_strACalamitousB3("calamitousb3");

TPString8Static s_strACalamitousB4("calamitousb4");

TPString8Static s_strACalamitousInteraction("Interaction");

extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

extern const TFLOAT g_fPi __asm__("g_fPi");

extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf");

TFLOAT atan2f(TFLOAT a_fY, TFLOAT a_fX) __asm__("__ieee754_atan2f");

// AProjectileCrockerPowerDrain::SetVelocity (sets the missile's velocity).
void SetVelocity(AProjectileShotView *a_pShot, const TVector4 &a_rVelocity) __asm__("SetVelocity__28AProjectileCrockerPowerDrainRC8TVector4");

void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");

TBOOL IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");

TINT GetAttackDamage(TINT a_iUnk) __asm__("GetAttackDamage__Fi");

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

// AShrinkRayEffect::Start on the helper at 0x560 (it starts the shrink ray).
void Start(void *a_pHelper, const TVector4 &a_rTarget) __asm__("Start__16AShrinkRayEffectRC8TVector4");

void Update(void *a_pHelper, TFLOAT a_fDeltaTime) __asm__("Update__16AShrinkRayEffectf");

// The entity's model, through its animated object (an inline the original
// expands with its own copy of the base pointer).
static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimatable->GetModelRef();
}

// The boss's behaviour, through the entity (an inline the original expands
// with its own copy of the base pointer).
static inline ACalamitousBehaviour *GetBehaviour(ANTCharEntity *a_pEntity)
{
    return (ACalamitousBehaviour *)a_pEntity->m_oComponents.GetBehaviour();
}

inline ACalamitousSchedule *ACalamitous::GetSchedule()
{
    return FindComponent<ACalamitousSchedule>();
}

// The entity's animated object, through the base pointer.
static inline AAnimatableObject *GetAnim(ANTWorldEntityAnimated *a_pEntity) { return a_pEntity->m_pAnimatable; }

// Sets or clears bit 3 of the entity's flag byte at 0xB8.
static inline void SetUnkB8Bit3(ANTWorldEntity *a_pEntity, TBOOL a_bSet)
{
    if (a_bSet)
        a_pEntity->m_ucEntityBits |= 8;
    else
        a_pEntity->m_ucEntityBits &= ~8;
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

// The squared distance between two points, ignoring the height.
static inline TFLOAT DistanceSqXZ(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    TFLOAT fX = a_rcA.x - a_rcB.x;
    TFLOAT fZ = a_rcA.z - a_rcB.z;
    return fX * fX + fZ * fZ;
}

void TMath_NormaliseAngle(TFLOAT *a_pValue) __asm__("NormaliseAngle__5TMathRf");

TINT GetSpawnLimit(TINT a_iUnk);

TINT GetSpawnGroupSize(TINT a_iUnk);

TINT GetSpawnsLeft(TINT a_iUnk);

// The enemy types each spawn round can bring in, row m_iUnk4A8.
static const TINT s_aiCalamitousSpawns[3][8] = {
    { 0, 0, 0, 0, 0, 0, 0, 0 },
    { 8, 8, 0, 0, 0, 0, 0, 0 },
    { 0x17, 0, 0, 0, 0, 0, 0, 0 },
};

void UpdateBillboards(void *a_pOut) __asm__("UpdateBillboards__15AVladFistAttack");

// The sign of a_fValue (-1, 0 or 1).
TFLOAT TMath_Sign(TFLOAT a_fValue) __asm__("Sign__5TMathf");

// External helpers from other units. They keep the names of their addresses.
void RotateY2(TMatrix44 &a_rMatrix, TFLOAT a_fAngle) __asm__("RotateY2__9TMatrix44f");

TFLOAT atan2f(TFLOAT a_fX, TFLOAT a_fY) __asm__("__ieee754_atan2f");

extern const TFLOAT g_fPi;


// Written out rather than TDEFINE_CLASS: the constructor and destructor sit
// between the create functions and the initialise functions in this unit.
TClass *ACalamitous::GetClass() const { return &ms_oClass; }

TObject *ACalamitous::CreateTObject() { return new ACalamitous(); }

TObject *ACalamitous::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitous(); }

void ACalamitous::InitialiseClass() {}

void ACalamitous::DeinitialiseClass() {}

TINT GetSpawnLimit(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 8: return 2;
    case 0x17: return 1;
    default: return 8;
    }
}

ACalamitous::ACalamitous()
    : AEnemyBoss(s_strACalamitousBoss.m_oString)
    , m_iCharacter(0)
    , m_vecCharacterPosition(TVector4::VEC_ZERO)
    , m_oFistAttack(this)
    , m_pCollision854(TNULL)
    , m_vBasePosition(m_vTranslation)
{
    {
        ANTCharEntity *pChar = this;
        pChar->CreateBaseComponents();
        pChar->CreateAIComponents();
        pChar->ResetComponents();
        pChar->SetPlayerControlled(0);
        m_fHealthFraction = 1.0f;
        m_fShownHealthFraction = 1.0f;
        pChar->ANTCharEntity::SetHalfSize(TVector4(0.7f, 0.875f, 0.7f, 1.0f));

        TINT iHealth = g_pBossData->m_piHealth[6];
        pChar->m_iMaxHealth = iHealth;
        m_iHealth = iHealth;
        for (TINT i = 0; i < 4; i++) {
            m_aiCharacterHealth[i] = m_iMaxHealth;
            m_aiGeneratorsOn[i] = 0;
            m_afTurretTimes[i] = 0.0f;
        }
    }

    SetHudElement((AHarvesterWalkBar *)new ACalamitousWalkBar(static_cast<ANTCharEntity *>(this)));
    m_oComponents.m_pMotor->SetEnabled(0);
    GetModelRef(this)->SetCallback(UpdateAttachmentsCallback, this);
    ANTCharEntity *pChar = this;
    m_aiTurretBones[0] = GetModelRef(pChar)->GetBone(TString8("c_boss01"));
    m_aiTurretBones[2] = GetModelRef(pChar)->GetBone(TString8("c_boss03"));
    m_aiTurretBones[1] = GetModelRef(pChar)->GetBone(TString8("c_boss02"));
    m_aiTurretBones[3] = GetModelRef(pChar)->GetBone(TString8("c_boss04"));
    pChar->m_fEntityRadius = 5.0f;

    m_apTurret[0] = new ACalamitousTurret(s_strACalamitousB2.m_oString);
    m_apTurret[2] = new ACalamitousTurret(s_strACalamitousB3.m_oString);
    m_apTurret[1] = new ACalamitousTurret(s_strACalamitousB4.m_oString);
    m_apTurret[3] = new ACalamitousTurret(s_strACalamitousB1.m_oString);
    m_apTurret[0]->SetVisible(1);
    m_apTurret[2]->SetVisible(1);
    m_apTurret[1]->SetVisible(1);
    m_apTurret[3]->SetVisible(1);
    m_aiMuzzleBones[0] = GetModelRef(m_apTurret[0])->GetBone(TString8("ch_turret02"));
    m_aiMuzzleBones[2] = GetModelRef(m_apTurret[2])->GetBone(TString8("ch_turret03"));
    m_aiMuzzleBones[1] = GetModelRef(m_apTurret[1])->GetBone(TString8("ch_turret04"));
    m_aiMuzzleBones[3] = GetModelRef(m_apTurret[3])->GetBone(TString8("ch_turret01"));

    m_iShotsFired = 3;
    m_apShield[0] = new AShieldCalamitousVlad((TINT)m_apTurret[0], TVector4(0.0f, 0.75f, 0.0f, 1.0f));
    m_apShield[0]->Raise();
    m_afShieldTimes[0] = 0.0f;
    m_apShield[1] = new AShieldCalamitousPlankton(m_apTurret[1], TVector4(0.0f, 0.75f, 0.0f, 1.0f));
    m_apShield[1]->Raise();
    m_afShieldTimes[1] = 0.0f;
    m_apShield[2] = new AShieldCalamitousCrocker(m_apTurret[2], TVector4(0.0f, 0.75f, 0.0f, 1.0f));
    m_apShield[2]->Raise();
    m_afShieldTimes[2] = 0.0f;
    m_apShield[3] = new AShieldCalamitous(m_apTurret[3], TVector4(0.0f, 0.75f, 0.0f, 1.0f));
    m_apShield[3]->Raise();
    m_afShieldTimes[3] = 0.0f;
    m_oShrinkRay.m_pWeapon = (TUINT8 *)pChar;

    AEnemyBoss::Reset(1);
    m_pBossBar->ShowElement(0);
    m_strActorName = "CalamitousBoss";
    m_apTurret[0]->SetActorName("CalamitousB1");
    m_apTurret[1]->SetActorName("CalamitousB2");
    m_apTurret[2]->SetActorName("CalamitousB3");
    m_apTurret[3]->SetActorName("CalamitousB4");
    m_pCollision854 = (ACalamitousCollisionEntity *)ANTEntityManager::ms_pSingleton->CreateEntity(&ACalamitousCollisionEntity::ms_oClass);
    m_pCollision854->SetPosition(m_vBasePosition);
    GetModelRef(pChar)->Unk7F05D0AC();
    pChar->ANTWorldEntity::AddMarker(new AModelMarker(5, s_strACalamitousInteraction.m_oString, 1.0f));
    CreateVoice();
    SetBossIdleCue(0x267);
    SetIdleSound(AVoiceData::ms_pSingleton->m_pCalamitous->m_iIdleChance, AVoiceData::ms_pSingleton->m_pCalamitous->m_fMinIdleDelay,
                AVoiceData::ms_pSingleton->m_pCalamitous->m_fMaxIdleDelay);
}

ACalamitous::~ACalamitous()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apShield[i])
            delete m_apShield[i];
        if (m_apTurret[i])
            delete m_apTurret[i];
    }
    m_pCollision854 = TNULL;
}

// Slot 35 (the level has loaded): hooks the boss up to its four shield
// generators and the iris door, resets the cages and sets the spawn counts.
void ACalamitous::PostCreate()
{
    m_vBasePosition = m_vTranslation;
    ANTWorldEntityAnimated::PostCreate();
    m_iCharacterChanges = 0;

    TString8 oName((T2Allocator *)TNULL);
    APropShieldGenerator *pGenerator;

    oName.Format("generator_01");
    pGenerator = (APropShieldGenerator *)ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
    pGenerator->m_pUnk1D4 = (void (*)(void *, TINT))OnGeneratorDestroyed;
    pGenerator->m_iUnk1D8 = (TINT)this;
    pGenerator->m_iToggledCallback = (TINT)OnGeneratorToggled;
    pGenerator->m_iToggledOwner = (TINT)this;

    oName.Format("generator_02");
    pGenerator = (APropShieldGenerator *)ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
    pGenerator->m_pUnk1D4 = (void (*)(void *, TINT))OnGeneratorDestroyed;
    pGenerator->m_iUnk1D8 = (TINT)this;
    pGenerator->m_iToggledCallback = (TINT)OnGeneratorToggled;
    pGenerator->m_iToggledOwner = (TINT)this;

    oName.Format("generator_03");
    pGenerator = (APropShieldGenerator *)ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
    pGenerator->m_pUnk1D4 = (void (*)(void *, TINT))OnGeneratorDestroyed;
    pGenerator->m_iUnk1D8 = (TINT)this;
    pGenerator->m_iToggledCallback = (TINT)OnGeneratorToggled;
    pGenerator->m_iToggledOwner = (TINT)this;

    oName.Format("generator_04");
    pGenerator = (APropShieldGenerator *)ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
    pGenerator->m_pUnk1D4 = (void (*)(void *, TINT))OnGeneratorDestroyed;
    pGenerator->m_iUnk1D8 = (TINT)this;
    pGenerator->m_iToggledCallback = (TINT)OnGeneratorToggled;
    pGenerator->m_iToggledOwner = (TINT)this;

    m_vLowPosition = m_vBasePosition;
    m_vHighPosition = m_vLowPosition;
    m_vHighPosition.y += 10.0f;

    oName.Format("irisdoor");
    m_pArenaDoor = (APropDoorManual *)ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
    m_pArenaDoor->CloseManuallyAtOnce();

    // The cages and switches whose models are reset when the fight starts
    // (a static of this function: the original writes it with the function).
    static const TCHAR *const s_apszCages[] = {
        "timmycage", "bubblecage", "dannycage", "slamcage", "qbslamswitch", "irisdoor", TNULL
    };
    for (TINT i = 0; s_apszCages[i]; i++) {
        oName.Format(s_apszCages[i]);
        ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        if (pEntity)
            GetModelRef((ANTWorldEntityAnimated *)pEntity)->Unk7F05D0AC();
    }

    AEnemyManager::ms_pSingleton->CreateEnemies(0, GetSpawnLimit(0));
    AEnemyManager::ms_pSingleton->CreateEnemies(8, GetSpawnLimit(8));
    AEnemyManager::ms_pSingleton->CreateEnemies(0x17, GetSpawnLimit(0x17));
}

void *ACalamitous::CreateBehaviour()
{
    ACalamitousBehaviour *pBehaviour = (ACalamitousBehaviour *)ACalamitousBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pOwner = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ACalamitous::CreateSchedule()
{
    ACalamitousSchedule *pSchedule = (ACalamitousSchedule *)ACalamitousSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pOwner = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void ACalamitous::Tick(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 4; i++)
        m_apTurret[i]->Tick(a_fDeltaTime);
    if (g_oTheApp.m_iPR == 1)
        return;

    m_fHitDelay -= a_fDeltaTime;
    ((AAttackSlots *)&m_aUnk304[0xC])->UpdateSlots(a_fDeltaTime);
    if (GetState() == 0xA1 || GetState() == 0xA9 || GetState() == 0xA2)
        UpdateFacing(a_fDeltaTime);
    if (GetState() == 0xA6 || GetState() == 0xA7 || GetState() == 0xA8 ||
        GetState() == 0xA9)
        UpdateMoveStates(a_fDeltaTime);
    MoveToCurrentCharacter();
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    if (pChar->m_iPendingLife != 0)
        pChar->UpdatePendingLife(a_fDeltaTime);
    m_pBossBar->Update(a_fDeltaTime);
    TVector4 vUnk = GetCentre();
    m_pCollision->m_vCentre = vUnk;
    UpdateShields(a_fDeltaTime);
    UpdateTurretFire(a_fDeltaTime);
    m_oFistAttack.Update(a_fDeltaTime);
    Update(&m_oShrinkRay, a_fDeltaTime);
    UpdateAimBlend(a_fDeltaTime);
    UpdateShrinkRayGrenades(a_fDeltaTime);
    if (GetState() != 0xA1 && pChar->m_iPendingLife != m_aiCharacterHealth[m_iCharacter] - m_iHealth) {
        pChar->m_iPendingLife = 0;
        AddLife(m_aiCharacterHealth[m_iCharacter] - m_iHealth);
    }
}

void ACalamitous::MoveToCurrentCharacter()
{
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiTurretBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(m_vecCharacterPosition);
    SetPosition(m_vecCharacterPosition);
}

void ACalamitous::UpdateAttachments()
{
    ANTCharEntity *pChar = this;
    for (TINT i = 0; i < 4; i++) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_aiTurretBones[i], oMatrix);
        }
        RotateY2(oMatrix, g_fPi);
        m_apTurret[i]->SetMatrix(oMatrix);
    }
}

void ACalamitous::UpdateAttachmentsCallback(void *a_pArg)
{
    static_cast<ACalamitous *>(a_pArg)->UpdateAttachments();
}

// A hit: the current character's shield takes it when it is up; otherwise
// the character loses health (m_aiUnk4F0) and the boss reacts. The behaviour
// always hears about it.
void ACalamitous::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_fHitDelay <= 0.0f && IsPlayerAttack(a_iUnk) && GetState() != 0xA1 && GetState() != 0xA2 &&
        GetState() != 0xA9 && !((TObject *)a_pUnk)->IsA(&ACalamitous::ms_oClass)) {
        TBOOL bShieldUp = m_apShield[m_iCharacter]->IsUp();
        if (bShieldUp) {
            m_apShield[m_iCharacter]->HandleMessage(a_pUnk, a_iUnk, a_pOut);
        } else {
            TINT iCharacter = m_iCharacter;
            m_fHitDelay = 0.5f;
            m_aiCharacterHealth[iCharacter] -= GetAttackDamage(a_iUnk);
            if (m_aiCharacterHealth[m_iCharacter] < 0)
                m_aiCharacterHealth[m_iCharacter] = 0;
            ANTCharEntity *pChar = this;
            pChar->m_iPendingLife = 0;
            AddLife(m_aiCharacterHealth[m_iCharacter] - m_iHealth);
            m_apTurret[m_iCharacter]->PlayHitAnimation();
            PlayCharacterSound(m_iCharacter, (const TVector3 *)a_pOut);
        }
    }
    ((ACalamitousBehaviour *)m_oComponents.GetBehaviour())->HandleMessage((TObject *)a_pUnk, a_iUnk, *a_pOut);
}

void ACalamitous::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) {}

// An inline: it sets the order of the stores around the test. Name made up.
static inline bool IsChangingCharacter(const ACalamitous *a_pEntity)
{
    return a_pEntity->m_fHealthFraction != 0.0f;
}

// Animation events: when a character's "_Out" animation ends, the next
// character (chosen by the behaviour) comes in; when its "_In" animation
// ends, the boss takes that character's health.
void ACalamitous::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);

    if (GetState() == 0xA1 || GetState() == 0xA2) {
        if (s_strACalamitousVladOut.m_oString == pFrame->m_strName ||
            s_strACalamitousCrockerOut.m_oString == pFrame->m_strName ||
            s_strACalamitousPlanktonOut.m_oString == pFrame->m_strName ||
            s_strACalamitousCalamitousOut.m_oString == pFrame->m_strName) {
            m_iCharacterChanges = 0;
            if (IsChangingCharacter(this) || GetBehaviour(this)->m_oUsedAttacks.IsBitSet(m_iCharacter)) {
                ANTCharEntity *pChar = this;
                TBOOL bUsed = GetBehaviour(this)->m_oUsedAttacks.IsBitSet(m_iCharacter);
                m_iCharacter = GetBehaviour(this)->PickNextCharacter();
                m_fHealthFraction = 1.0f;
                if (bUsed) {
                    pChar->m_iPendingLife = 0;
                    AddLife(m_aiCharacterHealth[m_iCharacter] - m_iHealth);
                }
            }
            switch (m_iCharacter) {
            case 0:
                m_pAnimatable->PlayAnimation(s_strACalamitousVladIn.m_oString);
                break;
            case 2:
                m_pAnimatable->PlayAnimation(s_strACalamitousCrockerIn.m_oString);
                break;
            case 1:
                m_pAnimatable->PlayAnimation(s_strACalamitousPlanktonIn.m_oString);
                break;
            case 3:
                m_pAnimatable->PlayAnimation(s_strACalamitousCalamitousIn.m_oString);
                break;
            }
            m_iOutAnimationDone = 1;
        } else if (s_strACalamitousVladIn.m_oString == pFrame->m_strName ||
                   s_strACalamitousCrockerIn.m_oString == pFrame->m_strName ||
                   s_strACalamitousPlanktonIn.m_oString == pFrame->m_strName ||
                   s_strACalamitousCalamitousIn.m_oString == pFrame->m_strName) {
            if (GetState() == 0xA2) {
                if (m_iOutAnimationDone != 0)
                    m_iStateFinished = 1;
            } else {
                SetState(2, -1.0f);
                ANTCharEntity *pChar = this;
                pChar->m_iPendingLife = 0;
                m_iHealth = m_aiCharacterHealth[m_iCharacter];
            }
        }
    }

    if (s_strACalamitousVladOut.m_oString == pFrame->m_strName ||
        s_strACalamitousCrockerOut.m_oString == pFrame->m_strName ||
        s_strACalamitousPlanktonOut.m_oString == pFrame->m_strName ||
        s_strACalamitousCalamitousOut.m_oString == pFrame->m_strName)
        ((ACalamitousWalkBar *)m_pBossBar)->StopWheelSpin();
}

// Enters a state: resets the timers and counters of the attack or move it
// starts. 0xA5 also tells SetMarkersFlag to pass the flag on.
void ACalamitous::SetState(TINT a_iState, TFLOAT a_fTime)
{
    TINT iFlag = 0;
    switch (a_iState) {
    case 0xAA:
        UpdateShields(0.0f);
        break;
    case 0xA2: {
        m_iOutAnimationDone = 0;
        m_fGrenadeTime = 0.0f;
        TFLOAT fTwoPi = g_fTwoPi;
        m_fNextGrenadeTime = g_pBossData->m_pTuning->m_fFirstShrinkRayTime;
        m_iStateFinished = 0;
        m_fRandomFacing = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
        break;
    }
    case 0xA1:
        ((ACalamitousWalkBar *)m_pBossBar)->StartWheelSpin();
        break;
    case 0xA3:
        m_iStateFinished = 0;
        m_iCharacterChanges++;
        if (m_iCharacter == 0) {
            if (m_iCharacterChanges > 1)
                m_iStateFinished = 1;
            m_iShotsFired = 0;
            m_fShotTime = 0.4f;
            AimAtPlayer(0.0f, g_pBossData->m_pAttackRanges->m_fCalamitousAimMax);
            m_fShotAngle -= g_pBossData->m_pTuning->m_fCrockerGunSpread * g_fPi * (1.0f / 360.0f);
        } else if (m_iCharacter == 2) {
            m_fShotTime = 0.4f;
            m_aiShotAt[0] = -1;
            m_aiShotAt[1] = -1;
            m_aiShotAt[2] = -1;
            m_iShotsFired = 0;
        } else if (m_iCharacter == 1) {
            FireTurretAtPlayer();
        } else {
            LobAirBlastGrenade();
        }
        break;
    case 0xA4:
        m_iStateFinished = 0;
        if (m_iCharacter == 0) {
            m_iLastTarget = -1;
            m_fShotTime = 2.0f;
        } else if (m_iCharacter == 2) {
            m_iLastTarget = -1;
            m_fShotTime = 0.5f;
            m_iShotsFired = 0;
            AimAtPlayer(g_pBossData->m_pAttackRanges->m_fCalamitousAimMin, 100.0f);
            m_fShotAngle -= g_pBossData->m_pTuning->m_fVladGunSpread * g_fPi * (1.0f / 360.0f);
        } else if (m_iCharacter == 1) {
            m_iLastTarget = -1;
            m_fShotTime = 2.0f;
            m_iTurretShots = 0;
        } else {
            m_iLastTarget = -1;
            m_fShotTime = 2.0f;
        }
        break;
    case 0xA5:
        iFlag = 1;
        break;
    case 0xA6:
        m_fMoveTime = 0.0f;
        m_pArenaDoor->OpenManually();
        break;
    case 0xA7:
        m_iSpawnEntry = 0;
        m_fMoveTime = 0.0f;
        m_fSpawnTime = 0.0f;
        m_iSpawnRow = ARandom::GetSingleton()->m_oRandom.GetInt(3);
        break;
    case 0xA9: {
        TVector4 vPath = m_vLowPosition - m_vHighPosition;
        TVector4 vDirection = vPath;
        vDirection.Normalise();
        TFLOAT fLength = vPath.Magnitude();
        const TVector4 &rPosition = m_vBasePosition;
        TVector4 vOffset = rPosition - m_vHighPosition;
        m_fMoveTime = vOffset.DotProduct3(vDirection) * 3.0f / fLength;
        m_fMoveBackDelay = g_pBossData->m_pTuning->m_fCalamitousMoveBackDelay;
        m_pArenaDoor->CloseManually();
        break;
    }
    case 0xA8:
        m_fMoveTime = 0.0f;
        m_pArenaDoor->CloseManually();
        m_fMoveBackDelay = g_pBossData->m_pTuning->m_fCalamitousMoveBackDelay;
        break;
    }
    SetMarkersFlag(iFlag);
    AEnemyBoss::SetState(a_iState, a_fTime);
}

void ACalamitous::PlayStateAnimation(TINT a_iUnk)
{
    // Locals, not literals: the original tests 0xA5 (bgt), 0xA3 (bge) and
    // 0xA1 (blt), which GCC would fold into > 0xA2 and <= 0xA0 for literals.
    TINT iFirst = 0xA1;
    TINT iLast = 0xA3;
    if (a_iUnk <= 0xA5) {
        if (a_iUnk < iLast) {
            if (a_iUnk >= iFirst) {
                switch (m_iCharacter) {
                case 0:
                    m_pAnimatable->PlayAnimation(s_strACalamitousVladOut.m_oString);
                    break;
                case 2:
                    m_pAnimatable->PlayAnimation(s_strACalamitousCrockerOut.m_oString);
                    break;
                case 1:
                    m_pAnimatable->PlayAnimation(s_strACalamitousPlanktonOut.m_oString);
                    break;
                case 3:
                    m_pAnimatable->PlayAnimation(s_strACalamitousCalamitousOut.m_oString);
                    break;
                }
            }
        }
    }
}

void ACalamitous::UpdateStateAnimation(TFLOAT a_fDeltaTime) {}

// Turns the boss: along its aim angle (m_fUnk870) in state 0xA2, otherwise
// towards the camera's point (ACameraController::m_vUnk1A0).
void ACalamitous::UpdateFacing(TFLOAT a_fDeltaTime)
{
    {
        TVector4 vDirection;
        if (GetState() == 0xA2) {
            vDirection.y = 0.0f;
            vDirection.w = 1.0f;
            TMath::SinCos(m_fRandomFacing, vDirection.z, vDirection.x);
        } else {
            const TVector4 &rPosition = m_vBasePosition;
            vDirection = ACameraController::ms_pSingleton->GetLookAtCopy() - rPosition;
            vDirection.y = 0.0f;
            vDirection.NormaliseXZ();
        }
        TVector4 vTuning;
        memset(&vTuning, 0, sizeof(vTuning));
        vTuning.x = g_fPi;
        vTuning.y = 0.1f;
        vTuning.z = 9.0f;
        vTuning.w = 18.0f;
        if (TurnToDirection(vDirection, a_fDeltaTime, m_fTurnElapsed, 0.05f, vTuning.x, vTuning.y, vTuning.z, vTuning.w) == 1)
            m_fTurnElapsed = 0.0f;
    }
    TRef<AModelInstance> oModel(GetModelRef(this));
    oModel->SetPositionAndDirection(m_vBasePosition, GetFacing());
}

APlayerEntity *ACalamitous::FindClosestFreePlayer()
{
    APlayerEntity *pClosest = TNULL;
    TINT iClosest = -1;
    TFLOAT fClosest = g_fMaxFloat;
    TVector4 vPosition;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);

    for (TINT i = 0; i <= 3; i++) {
        TBOOL bTaken = TFALSE;
        for (TINT j = 0; j <= 2; j++) {
            if (m_aiShotAt[j] == i) {
                bTaken = TTRUE;
                break;
            }
        }
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (pPlayer != TNULL && bTaken != TTRUE) {
            TFLOAT fDistance = DistanceSqXZ(pPlayer->m_vTranslation, vPosition);
            if (fDistance < fClosest) {
                fClosest = fDistance;
                pClosest = pPlayer;
                iClosest = i;
            }
        }
    }

    for (TINT j = 0; j <= 2; j++) {
        if (m_aiShotAt[j] == -1) {
            m_aiShotAt[j] = iClosest;
            break;
        }
    }
    return pClosest;
}

void ACalamitous::FireTurretShot()
{
    TVector4 vPosition;
    TVector4 vDirection;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    vDirection = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    vDirection.Multiply(10.0f);
    APlayerEntity *pPlayer = FindClosestFreePlayer();
    TVector4 vToPlayer = pPlayer->m_vTranslation - vPosition;
    if (vToPlayer.MagnitudeSq() > g_pBossData->m_pAttackRanges->m_fCalamitousNear * g_pBossData->m_pAttackRanges->m_fCalamitousNear) {
        m_iStateFinished = 1;
    } else {
        AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(0x1A, vPosition, vDirection);
        if (pShot) {
            pShot->m_iUnk54 = (TINT)pPlayer;
            pShot->m_iUnk50 = (TINT) static_cast<ANTCharEntity *>(this);
            ASoundManager::ms_pSingleton->PlayCue3D(0x9E, vPosition.AsVector3(), -1.0f);
        }
    }
}

// Updates the four shields: counts down their cooldowns, flickers the
// shields whose m_aiUnk47C flag is set, and raises the others again.
void ACalamitous::UpdateShields(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_afShieldTimes[i] > 0.0f) {
            m_afShieldTimes[i] -= a_fDeltaTime;
            if (m_afShieldTimes[i] < 0.0f)
                m_afShieldTimes[i] = 0.0f;
        }
        if (m_afShieldTimes[i] == 0.0f &&
            !GetBehaviour(this)->m_oUsedAttacks.IsBitSet(i)) {
            if (m_aiGeneratorsOn[i] == 1) {
                m_afTurretTimes[i] -= a_fDeltaTime;
                if (m_afTurretTimes[i] < 0.0f) {
                    if (m_apShield[i]->IsUp() == TTRUE)
                        m_apShield[i]->Lower();
                    else
                        m_apShield[i]->Raise();
                    m_afTurretTimes[i] = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.05f, 0.2f);
                }
            } else if (m_apShield[i]->IsUp() == TFALSE && GetState() != 0xA5 &&
                       GetState() != 0xA9 && GetState() != 0xA2) {
                m_apShield[i]->Raise();
                m_fHealthFraction = 1.0f;
            }
        } else if (m_apShield[i]->IsUp() == TTRUE) {
            m_apShield[i]->Lower();
        }
        m_apShield[i]->Tick(a_fDeltaTime);
    }
}

// Fires the active turret's gun while the boss is in its attack states
// (0xA3 and 0xA4), with m_fUnk464 as the time to the next shot.
void ACalamitous::UpdateTurretFire(TFLOAT a_fDeltaTime)
{
    switch (m_iCharacter) {
    case 0:
        if (GetState() == 0xA3) {
            if (m_iShotsFired < g_pBossData->m_pTuning->m_iCrockerGunShots) {
                m_fShotTime -= a_fDeltaTime;
                if (m_fShotTime <= 0.0f) {
                    m_iShotsFired++;
                    m_fShotTime = 0.2f;
                    FireStraightShot();
                    ABossTuning *pSettings = g_pBossData->m_pTuning;
                    if (pSettings->m_iCrockerGunShots > 1)
                        m_fShotAngle += pSettings->m_fCrockerGunSpread * g_fPi * (1.0f / 180.0f) / (TFLOAT)(pSettings->m_iCrockerGunShots - 1);
                }
            }
        } else if (GetState() == 0xA4) {
            if (m_fShotTime > 0.0f) {
                m_fShotTime -= a_fDeltaTime;
                if (m_fShotTime <= 0.0f) {
                    AVladFistAttack *pAttack = &m_oFistAttack;
                    if (pAttack->m_iRunning != 0) {
                        pAttack->Stop();
                    } else if (m_fHealthFraction > 0.0f) {
                        pAttack->Start();
                        m_fShotTime = 1.8f;
                    }
                }
            }
        }
        break;
    case 2:
        if (GetState() == 0xA3) {
            if (m_iShotsFired <= 2) {
                m_fShotTime -= a_fDeltaTime;
                if (m_fShotTime <= 0.0f) {
                    m_iShotsFired++;
                    m_fShotTime = 0.4f;
                    FireTurretShot();
                }
            }
        } else if (GetState() == 0xA4) {
            if (m_iShotsFired < g_pBossData->m_pTuning->m_iVladGunShots) {
                m_fShotTime -= a_fDeltaTime;
                if (m_fShotTime <= 0.0f) {
                    m_fShotTime = 0.4f;
                    FireArcShot();
                    m_iShotsFired++;
                    ABossTuning *pSettings = g_pBossData->m_pTuning;
                    if (pSettings->m_iVladGunShots > 1)
                        m_fShotAngle += pSettings->m_fVladGunSpread * g_fPi * (1.0f / 180.0f) / (TFLOAT)(pSettings->m_iVladGunShots - 1);
                }
            }
        }
        break;
    case 1:
        if (GetState() != 0xA3 && GetState() == 0xA4 && m_iTurretShots <= 2) {
            if (m_fShotTime > 0.0f) {
                m_fShotTime -= a_fDeltaTime;
                if (m_fShotTime <= 0.0f) {
                    m_iTurretShots++;
                    m_fShotTime = 0.8f;
                    LobPulseGrenade();
                }
            }
        }
        break;
    case 3:
        if (GetState() != 0xA3 && GetState() == 0xA4) {
            if (m_fShotTime > 0.0f) {
                m_fShotTime -= a_fDeltaTime;
                if (m_fShotTime <= 0.0f)
                    StartTurretLaser(a_fDeltaTime);
            } else if (m_oShrinkRay.m_iState != 1) {
                m_iStateFinished = 1;
            }
        }
        break;
    }
}

// Fires a shot along the boss's aim angle (m_fUnk864), turned so it never
// points behind the boss, with an arc set from the target's distance.
void ACalamitous::FireArcShot()
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    TVector4 vDirection(cosf(m_fShotAngle), 0.3f, sinf(m_fShotAngle), 1.0f);
    TFLOAT fDot = vDirection.DotProduct3(GetFacing());
    if (fDot < 0.0f) {
        TVector4 vOffset = GetFacing() * fDot;
        vDirection.Substract(vOffset);
    }
    vDirection.Normalise();
    TVector4 vVelocity = vDirection;
    vVelocity.y = 0.0f;
    vVelocity.Normalise();
    vVelocity.Multiply(3.0f);
    vVelocity.y = m_fTargetDistance * -0.3f;
    AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(0x1D, vPosition, vDirection);
    if (pShot) {
        pShot->m_pBoss = static_cast<ANTCharEntity *>(this);
        SetVelocity(pShot, vVelocity);
        ASoundManager::ms_pSingleton->PlayCue3D(0x9E, vPosition.AsVector3(), -1.0f);
    }
}

// Picks a random player that is within a_fAngle of the boss's facing and
// between a_fMinRange and a_fRange of the active turret's gun. Avoids the
// player picked last time unless it is the only one; falls back to range only.
APlayerEntity *ACalamitous::PickTargetPlayer(TFLOAT a_fAngle, TFLOAT a_fMinRange, TFLOAT a_fRange)
{
    TUINT uiMask = 0xF;

    for (TINT i = 0; i <= 3; i++) {
        const TVector4 &rTarget = APlayerManager::ms_pSingleton->GetPlayer(i)->m_vTranslation;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
        }
        TVector4 vToTarget;
        oMatrix.GetTranslation(vToTarget);
        vToTarget = rTarget - vToTarget;
        if (vToTarget.GetAngleBetweenVector(GetFacing()) > a_fAngle)
            uiMask &= ~(1 << i);
        TFLOAT fDistance = vToTarget.MagnitudeSq();
        if (fDistance < a_fMinRange * a_fMinRange)
            uiMask &= ~(1 << i);
        else if (fDistance > a_fRange * a_fRange)
            uiMask &= ~(1 << i);
    }

    if (m_iLastTarget >= 0) {
        TUINT uiLast = 1 << m_iLastTarget;
        if (uiLast != uiMask)
            uiMask &= ~uiLast;
    }
    if (uiMask == 0)
        uiMask = 0xF;

    for (TINT i = 0; i <= 3; i++) {
        const TVector4 &rTarget = APlayerManager::ms_pSingleton->GetPlayer(i)->m_vTranslation;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
        }
        TVector4 vToTarget;
        oMatrix.GetTranslation(vToTarget);
        vToTarget = rTarget - vToTarget;
        TFLOAT fDistance = vToTarget.MagnitudeSq();
        if (fDistance < a_fMinRange * a_fMinRange)
            uiMask &= ~(1 << i);
        else if (fDistance > a_fRange * a_fRange)
            uiMask &= ~(1 << i);
    }

    if (uiMask == 0)
        return TNULL;

    TINT iPick;
    do {
        iPick = ARandom::GetSingleton()->m_oRandom.GetInt(4);
    } while (!(uiMask & (1 << iPick)));
    m_iLastTarget = iPick;
    return APlayerManager::ms_pSingleton->GetPlayer(iPick);
}

void ACalamitous::FireStraightShot()
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    TVector4 vDirection(cosf(m_fShotAngle), 0.0f, sinf(m_fShotAngle), 1.0f);
    vDirection.Multiply(g_pBossData->m_pEffects->m_fVladShotSpeed);
    AProjectileVlad *pProjectile =
        (AProjectileVlad *)AProjectileManager::ms_pSingleton->Fire(0x13, vPosition, vDirection);
    if (pProjectile) {
        pProjectile->SetActor((AActor *)static_cast<ANTCharEntity *>(this));
        ASoundManager::ms_pSingleton->PlayCue3D(0x268, vPosition.AsVector3(), -1.0f);
    }
}

void ACalamitous::StartTurretLaser(TFLOAT a_fDeltaTime)
{
    TVector4 vPosition;
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    Start(&m_oShrinkRay, vPosition);
    ASoundManager::ms_pSingleton->PlayCue3D(0x48, vPosition.AsVector3(), -1.0f);
}

// Lobs an air-blast grenade at a player in front of the boss.
void ACalamitous::LobAirBlastGrenade()
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    TFLOAT fAngle = DegreesToRadians(60.0f);
    APlayerEntity *pTarget = PickTargetPlayer(fAngle, g_pBossData->m_pAttackRanges->m_fCalamitousTargetMin1, 100.0f);
    if (pTarget == TNULL) {
        m_iStateFinished = 1;
        return;
    }
    TVector4 vDirection;
    GetDirectionAndDistance(vDirection, vPosition, pTarget->m_vTranslation);
    ClampDirection(vDirection, GetFacing(), fAngle);
    TFLOAT fSpeed = GetDistanceAlong(vDirection, vPosition, pTarget->m_vTranslation);
    TiltDirection(vDirection, AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadePitch);
    TVector4 vVelocity = vDirection * fSpeed * 0.4f;
    TVector4 vUp = vDirection * AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeSpeed;
    vVelocity.Add(vUp);
    vVelocity.w = 1.0f;
    AProjectileAirBlastGrenade *pGrenade =
        (AProjectileAirBlastGrenade *)AProjectileManager::ms_pSingleton->Fire(9, vPosition, vVelocity);
    if (pGrenade) {
        TFLOAT fTwoPi = g_fTwoPi;
        pGrenade->Start(static_cast<ANTCharEntity *>(this), 100, fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat());
        // A plain cast, not AsVector3(): the inline's this register would
        // stand in for the position's address here.
        ASoundManager::ms_pSingleton->PlayCue3D(0x9C, reinterpret_cast<TVector3 &>(vPosition), -1.0f);
    }
}

void ACalamitous::FireTurretAtPlayer()
{
    TVector4 vVelocity;
    TVector4 vPosition;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    TFLOAT fAngle = DegreesToRadians(60.0f);
    APlayerEntity *pTarget = PickTargetPlayer(fAngle, 0.0f, g_pBossData->m_pAttackRanges->m_fCalamitousTargetMax);
    if (pTarget == TNULL) {
        m_iStateFinished = 1;
        return;
    }
    TVector4 vDirection;
    GetDirectionAndDistance(vDirection, vPosition, pTarget->m_vTranslation);
    vDirection.y = 0.0f;
    ClampDirection(vDirection, GetFacing(), fAngle);
    vVelocity = vDirection * 12.0f;
    AProjectileManager::ms_pSingleton->Fire(0x15, vPosition, vVelocity);
    ASoundManager::ms_pSingleton->PlayCue3D(0x9F, vPosition.AsVector3(), -1.0f);
}

// Lobs a pulse grenade at a player in front of the boss; it follows the
// turret's gun bone.
void ACalamitous::LobPulseGrenade()
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    TFLOAT fAngle = DegreesToRadians(60.0f);
    APlayerEntity *pTarget = PickTargetPlayer(fAngle, g_pBossData->m_pAttackRanges->m_fCalamitousTargetMin2, 100.0f);
    if (pTarget == TNULL) {
        m_iStateFinished = 1;
        return;
    }
    TVector4 vDirection;
    GetDirectionAndDistance(vDirection, vPosition, pTarget->m_vTranslation);
    ClampDirection(vDirection, GetFacing(), fAngle);
    TFLOAT fSpeed = GetDistanceAlong(vDirection, vPosition, pTarget->m_vTranslation);
    TiltDirection(vDirection, AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadePitch);
    TVector4 vVelocity = vDirection * fSpeed * 0.5f;
    TVector4 vUp = vDirection * AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeSpeed;
    vVelocity.Add(vUp);
    vVelocity.w = 1.0f;
    AProjectilePlanktonPulseGrenade *pGrenade =
        (AProjectilePlanktonPulseGrenade *)AProjectileManager::ms_pSingleton->Fire(0x1F, vPosition, vVelocity);
    if (pGrenade) {
        pGrenade->m_pShooter = (APulseGrenadeTargetView *)static_cast<ANTCharEntity *>(this);
        pGrenade->SetUp(m_aiMuzzleBones[m_iCharacter], (TINT)m_apTurret[m_iCharacter]->m_pAnimatable);
        pGrenade->Launch(vVelocity);
        ASoundManager::ms_pSingleton->PlayCue3D(0x9F, vPosition.AsVector3(), -1.0f);
    }
}

void ACalamitous::PlayTurretDestroyed()
{
    m_apTurret[m_iCharacter]->PlayDestroyedAnimation();
}

TMatrix44 ACalamitous::GetGunMatrix()
{
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    return oMatrix;
}

void ACalamitous::UpdateVisibility(void *a_pUnk, TINT a_iUnk)
{
    this->AEnemyBoss::UpdateVisibility(a_pUnk, a_iUnk);
    for (TINT i = 0; i < 4; i++) {
        if (m_apShield[i] && m_apShield[i]->IsUp())
            m_apShield[i]->PreRenderUpdate();
    }
    UpdateBillboards(&m_oFistAttack);
}

// A generator was destroyed: the boss switches to the character whose
// generator it was (unless that attack is used up) and its schedule gets
// event 0xA5.
void ACalamitous::OnGeneratorDestroyed(ANTWorldEntity *a_pGenerator, ACalamitous *a_pBoss)
{
    AVladFistAttack *pAttack = &a_pBoss->m_oFistAttack;
    if (pAttack->m_iRunning != 0)
        pAttack->Stop();

    if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer, "generator_01") == 0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(1) == TTRUE)
            return;
        a_pBoss->m_afShieldTimes[1] = g_pBossData->m_pTuning->m_fCalamitousShieldTime;
        a_pBoss->m_iCharacter = 1;
    } else if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer, "generator_02") ==
               0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(2) == TTRUE)
            return;
        a_pBoss->m_afShieldTimes[2] = g_pBossData->m_pTuning->m_fCalamitousShieldTime;
        a_pBoss->m_iCharacter = 2;
    } else if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer, "generator_03") ==
               0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(0) == TTRUE)
            return;
        a_pBoss->m_afShieldTimes[0] = g_pBossData->m_pTuning->m_fCalamitousShieldTime;
        a_pBoss->m_iCharacter = 0;
    } else if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer, "generator_04") ==
               0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(3) == TTRUE)
            return;
        a_pBoss->m_afShieldTimes[3] = g_pBossData->m_pTuning->m_fCalamitousShieldTime;
        a_pBoss->m_iCharacter = 3;
    }
    a_pBoss->m_fHealthFraction = 0.0f;
    a_pBoss->GetSchedule()->StartSchedule(0xA5);
}

// A generator was switched on or off: the shield of its character (unless
// that attack is used up) flickers while it is on (m_aiUnk47C) or comes
// back when it is off.
void ACalamitous::OnGeneratorToggled(ANTWorldEntity *a_pGenerator, TINT a_iOn, ACalamitous *a_pBoss)
{
    TINT iCharacter = -1;
    if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer,
                                             "generator_01") == 0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(1) == TTRUE)
            return;
        iCharacter = 1;
    } else if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer,
                                                    "generator_02") == 0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(2) == TTRUE)
            return;
        iCharacter = 2;
    } else if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer,
                                                    "generator_03") == 0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(0) == TTRUE)
            return;
        iCharacter = 0;
    } else if (TStringManager::String8CompareNoCase(((const TString8 *)TPString8(a_pGenerator->m_strEntityName))->m_pBuffer,
                                                    "generator_04") == 0) {
        if (((ACalamitousBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->m_oUsedAttacks.IsSet(3) == TTRUE)
            return;
        iCharacter = 3;
    }
    if (iCharacter == -1)
        return;

    a_pBoss->m_aiGeneratorsOn[iCharacter] = a_iOn;
    if (a_iOn == 0 && a_pBoss->m_apShield[iCharacter]->IsUp() == TFALSE)
        a_pBoss->m_apShield[iCharacter]->Raise();
    else
        a_pBoss->m_afTurretTimes[iCharacter] = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.05f, 0.2f);
}

TINT GetSpawnGroupSize(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 8: return 2;
    case 0x17: return 3;
    default: return 1;
    }
}

TINT GetSpawnsLeft(TINT a_iUnk)
{
    TINT iValue = GetSpawnLimit(a_iUnk);
    return iValue - AEnemyManager::ms_pSingleton->GetNumWaiting(a_iUnk);
}

// Whether the current spawn row has entries left (the name is a guess).
static inline TBOOL HasSpawnsLeft(ACalamitous *a_pBoss)
{
    return a_pBoss->m_iSpawnEntry < 8;
}

// The move states: 0xA6 moves the boss from m_vecUnk4B0 to m_vecUnk4C0 over
// three seconds; 0xA7 waits there and brings in enemies from the spawn
// table while fewer than eight are around; 0xA8 and 0xA9 move it back.
void ACalamitous::UpdateMoveStates(TFLOAT a_fDeltaTime)
{
    switch (GetState()) {
    case 0xA6: {
        m_fMoveTime += a_fDeltaTime;
        TVector4 vPosition;
        vPosition.Lerp3(m_vLowPosition, m_vHighPosition, m_fMoveTime * (1.0f / 3.0f));
        MoveShrinkRay(vPosition);
        if (m_fMoveTime >= 3.0f)
            SetState(0xA7, -1.0f);
        break;
    }
    case 0xA7: {
        m_fMoveTime += a_fDeltaTime;
        TINT iCount = GetSpawnGroupSize(0) * GetSpawnsLeft(0);
        iCount += GetSpawnGroupSize(8) * GetSpawnsLeft(8);
        iCount += GetSpawnGroupSize(0x17) * GetSpawnsLeft(0x17);
        m_fSpawnTime += a_fDeltaTime;
        if (m_fSpawnTime >= 0.5f) {
            while (HasSpawnsLeft(this)) {
                TINT iType = s_aiCalamitousSpawns[m_iSpawnRow][m_iSpawnEntry++];
                if (AEnemyManager::ms_pSingleton->GetNumWaiting(iType) > 0 && iCount + GetSpawnGroupSize(iType) <= 7) {
                    iCount += GetSpawnGroupSize(iType);
                    AEnemyManager::GetSingleton()->SpawnEnemy(iType, GetRandomSpawnPosition(), g_oIdentityQuat, 1, 1, TNULL, 1,
                                                              TNULL, 1);
                    break;
                }
            }
            m_fSpawnTime = 0.0f;
        }
        if (m_fMoveTime >= 14.0f)
            SetState(0xA8, -1.0f);
        break;
    }
    case 0xA8:
    case 0xA9:
        if (m_fMoveBackDelay > 0.0f) {
            m_fMoveBackDelay -= a_fDeltaTime;
            if (m_fMoveBackDelay > 0.0f)
                break;
        }
        m_fMoveTime += a_fDeltaTime;
        if (m_fMoveTime > 3.0f)
            m_fMoveTime = 3.0f;
        TVector4 vPosition;
        vPosition.Lerp3(m_vHighPosition, m_vLowPosition, m_fMoveTime * (1.0f / 3.0f));
        MoveShrinkRay(vPosition);
        break;
    }
}

TVector4 ACalamitous::GetRandomSpawnPosition()
{
    TINT iIndex = ARandom::GetSingleton()->m_oRandom.GetInt(50) + 1;
    TString8 oName;
    if (iIndex <= 9)
        oName.Format("spawn_0%d", iIndex);
    else
        oName.Format("spawn_%d", iIndex);
    ANTWorldEntity *pEntity;
    {
        TPString8 oString = TPString8::Create(TStringPools::GetTPString8Pool(), oName);
        pEntity = ANTWorldEntity::FindEntity(oString);
    }
    return pEntity->m_vTranslation;
}

TBOOL ACalamitous::HasReachedMoveStart()
{
    const TVector4 &rPosition = m_vBasePosition;
    TVector4 vDiff = rPosition - m_vLowPosition;
    return vDiff.MagnitudeSq() < 0.1f * 0.1f;
}

// Slot 6: a scripted sequence takes (a_iStart != 0) or gives back control.
// Taking it saves the transform and which components were on in an
// ASSeqController slot and turns them off; giving it back restores them,
// and the transform unless actor a_iActor keeps its sequence position.
TBOOL ACalamitous::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    if (a_iStart != 0) {
        if (FindComponent<AActorComponent>()->m_iEnabled == 0) {
            m_pActorSlot = ASSeqController::ms_pSingleton->TakeSlot();
            SetUnkB8Bit3(this, IsVisible());
            SetState(5, -1.0f);
            m_pActorSlot->m_oSavedTransform = GetTransform();
            SetVisible(1);
            m_iSeqAction = SEQACTION_NONE;
            TINT i = 0;
            T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
            for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
                m_pActorSlot->m_oSavedComponents.SetBit(i, it->m_iEnabled);
                it->SetEnabled(0);
                i++;
            }
            FindComponent<AActorComponent>()->SetEnabled(1);
            return TTRUE;
        }
    } else if (FindComponent<AActorComponent>()->m_iEnabled != 0) {
        m_iSeqAction = SEQACTION_NONE;
        TINT i = 0;
        T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
        for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
            it->SetEnabled(m_pActorSlot->m_oSavedComponents.IsBitSet(i));
            i++;
        }
        if (!ASSeqController::ms_pSingleton->IsActorFlagSet(a_iActor, ASSeq::ACTOR_FLAG_NORESTOREPOS)) {
            SetMatrix(m_pActorSlot->m_oSavedTransform);
            TVector4 vDirection = m_pActorSlot->m_oSavedTransform.AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            SetFacingDirection(vDirection);
            m_oComponents.m_pMotor->SetFacing(vDirection);
            GetModelRef(this)->SetPositionAndDirection(m_vBasePosition, GetFacing());
        }
        GetAnim(this)->KillAllAnimations();
        SetState(2, -1.0f);
        FindComponent<AActorComponent>()->SetEnabled(0);
        ASSeqController::ms_pSingleton->FreeSlot(m_pActorSlot);
        return TTRUE;
    }
    return TFALSE;
}

void ACalamitous::SetPosition(const TVector4 &a_rPosition)
{
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::SetPosition(a_rPosition);
    TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
    oModel->SetPosition(m_vBasePosition);
}

void ACalamitous::UpdateAimBlend(TFLOAT a_fDeltaTime)
{
    TFLOAT fDiff = m_fHealthFraction - m_fShownHealthFraction;
    if (TMath::Abs(fDiff) < a_fDeltaTime)
        m_fShownHealthFraction = m_fHealthFraction;
    else
        m_fShownHealthFraction = TMath_Sign(fDiff) * a_fDeltaTime + m_fShownHealthFraction;
}

// Aims the gun at a player and flags the attack as done (m_iUnk860) when the
// player is not between a_fMinRange and a_fMaxRange.
void ACalamitous::AimAtPlayer(TFLOAT a_fMinRange, TFLOAT a_fMaxRange)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iCharacter]->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiMuzzleBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vPosition);
    APlayerEntity *pTarget = PickTargetPlayer(DegreesToRadians(60.0f), 0.0f, 100.0f);
    TVector4 vToTarget = pTarget->m_vTranslation - vPosition;
    if (vToTarget.MagnitudeSq() > a_fMaxRange * a_fMaxRange)
        m_iStateFinished = 1;
    if (vToTarget.MagnitudeSq() <= a_fMinRange * a_fMinRange)
        m_iStateFinished = 1;
    m_fShotAngle = atan2f(vToTarget.z, vToTarget.x);
    m_fTargetDistance = vToTarget.Magnitude();
}

void ACalamitous::UpdateShrinkRayGrenades(TFLOAT a_fDeltaTime)
{
    if (GetState() != 0xA2)
        return;
    m_fGrenadeTime += a_fDeltaTime;
    if (m_fGrenadeTime < m_fNextGrenadeTime)
        return;
    do {
        DropAirBlastGrenade();
        TFLOAT fMin = g_pBossData->m_pTuning->m_fMinShrinkRayTime;
        TFLOAT fMax = g_pBossData->m_pTuning->m_fMaxShrinkRayTime;
        m_fNextGrenadeTime += ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
    } while (m_fGrenadeTime >= m_fNextGrenadeTime);
}

// Drops an air-blast grenade from the shrink ray's position (m_vecUnk880)
// towards a player. With no player around, the random direction it works out
// goes into a vector that nothing reads, so the grenade's direction is not
// set.
void ACalamitous::DropAirBlastGrenade()
{
    TVector4 vDirection;
    APlayerEntity *pTarget = PickTargetPlayer(g_fPi, 0.0f, 100.0f);
    if (pTarget == TNULL) {
        TFLOAT fTwoPi = g_fTwoPi;
        TFLOAT fAngle = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
        TVector4 vRandom(cosf(fAngle), -1.0f, sinf(fAngle), 1.0f);
        vRandom.Normalise();
    } else {
        vDirection = pTarget->m_vTranslation - GetTranslation();
        vDirection.y = -1.0f;
        vDirection.Normalise();
    }
    vDirection *= ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(6.0f, 7.0f);
    TVector4 vPosition;
    vPosition = m_vBasePosition;
    vPosition.y -= 3.0f;
    AProjectileAirBlastGrenade *pGrenade =
        (AProjectileAirBlastGrenade *)AProjectileManager::ms_pSingleton->Fire(9, vPosition, vDirection);
    if (pGrenade) {
        TFLOAT fTwoPi = g_fTwoPi;
        pGrenade->Start(static_cast<ANTCharEntity *>(this), 100, fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat());
        ASoundManager::ms_pSingleton->PlayCue3D(0x9C, vPosition.AsVector3(), -1.0f);
    }
}

// 0.3f and 1.0f follow DropAirBlastGrenade's constants in the original's .rodata,
// read by no code: constants of functions the linker removed (TSTRIPPED,
// include/toshi/Defines.h). These stand-ins give them.
static TSTRIPPED TFLOAT ACalamitous_StrippedConstant1()
{
    return 0.3f;
}

static TSTRIPPED TFLOAT ACalamitous_StrippedConstant2()
{
    return 1.0f;
}

// Moves the shrink ray's emitter (and its collision) to a_rPosition and the
// boss so that its current character's hand bone is there.
void ACalamitous::MoveShrinkRay(TVector4 &a_rPosition)
{
    m_vBasePosition = a_rPosition;
    m_pCollision854->SetPosition(m_vBasePosition);
    TVector4 vOffset;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_aiTurretBones[m_iCharacter], oMatrix);
    }
    oMatrix.GetTranslation(vOffset);
    TVector4 vModelPosition;
    {
        TRef<AModelInstance> oModel(GetModelRef(this));
        GetModelPosition(oModel, vModelPosition);
    }
    vOffset.Substract(vModelPosition);
    SetPosition(m_vBasePosition + vOffset);
}

TFLOAT ACalamitous::GetDirectionAndDistance(TVector4 &a_rOut, const TVector4 &a_rFrom, const TVector4 &a_rTo)
{
    TVector4 vDiff = a_rTo - a_rFrom;
    a_rOut = vDiff;
    TFLOAT fMagnitude = a_rOut.Magnitude();
    a_rOut.Divide(fMagnitude);
    return fMagnitude;
}

void ACalamitous::ClampDirection(TVector4 &a_rOut, const TVector4 &a_rDir, TFLOAT a_fAngle)
{
    TFLOAT fAngleOut = atan2f(a_rOut.z, a_rOut.x);
    TFLOAT fAngleDir = atan2f(a_rDir.z, a_rDir.x);
    TFLOAT fDiff = fAngleOut - fAngleDir;
    TMath_NormaliseAngle(&fDiff);
    TFLOAT fNeg = -a_fAngle;
    if (fDiff < fNeg)
        fDiff = fNeg;
    else if (fDiff > a_fAngle)
        fDiff = a_fAngle;
    TMath::SinCos(fAngleDir + fDiff, a_rOut.z, a_rOut.x);
    a_rOut.Normalise();
}

TFLOAT ACalamitous::GetDistanceAlong(const TVector4 &a_rDir, const TVector4 &a_rFrom, const TVector4 &a_rTo)
{
    TVector4 vDiff = a_rTo - a_rFrom;
    TFLOAT fResult = vDiff.DotProduct3(a_rDir);
    if (fResult < 0.0f)
        fResult = 0.0f;
    return fResult;
}

void ACalamitous::TiltDirection(TVector4 &a_rDir, TFLOAT a_fAngle)
{
    TMatrix44 oMatrix;
    oMatrix.LookAtDirection(a_rDir, TVector4::VEC_NEGY);
    oMatrix.RotateX2(a_fAngle);
    a_rDir = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
}

void ACalamitous::PlayCharacterSound(TINT a_iUnk, const TVector3 *a_pPosition)
{
    TINT iSound = -1;
    switch (a_iUnk) {
    case 0: iSound = 0x26B; break;
    case 1: iSound = 0x26A; break;
    case 2: iSound = 0x26C; break;
    case 3: iSound = 0x26D; break;
    }
    if (iSound != -1) {
        if (a_pPosition)
            ASoundManager::ms_pSingleton->PlayCue3D(iSound, *a_pPosition, -1.0f);
        else
            ASoundManager::ms_pSingleton->PlayCue3D(iSound, m_vTranslation.AsVector3(), -1.0f);
    }
}

ACalamitousTurret *ACalamitous::GetTurret(TINT a_iUnk)
{
    return m_apTurret[a_iUnk];
}

void ACalamitous::SetMarkersFlag(TINT a_iUnk)
{
    // The entity's two markers (0x3C, 0x40); kind 5 is this unit's node.
    AMarkerView *pNode = (AMarkerView *)m_pMarker;
    if (pNode && pNode->m_iKind == 5)
        pNode->Unk9(a_iUnk);
    pNode = (AMarkerView *)m_pMarker2;
    if (pNode && pNode->m_iKind == 5)
        pNode->Unk9(a_iUnk);
}

inline TINT ACalamitous::GetEnemyType() { return 0x1A; }

inline TVector4 ACalamitous::GetCentre()
{
    return m_vecCharacterPosition;
}

inline TFLOAT ACalamitous::GetBossHealthFraction() { return m_fShownHealthFraction; }

inline TINT ACalamitous::IsKnockedDown()
{
    return m_fHealthFraction == 0.0f;
}

// The original's last function constant, -1.0f, is read by no code (a
// TSTRIPPED stand-in, as above).
static TSTRIPPED TFLOAT ACalamitous_StrippedConstant3()
{
    return -1.0f;
}
