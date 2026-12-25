// APlayerEntity: the player character base class (ADanny, ATimmy, ABob, ...
// derive from it). Its constructor is __13APlayerEntityiRC9TPString8.
#pragma implementation "ASnapToCallback.h"
#pragma implementation "AEnemyInRangeCallbackPlayer.h"
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ABossData.h"
#include "game/AShieldInvulnerability.h"
#include "game/AGameplayData.h"
#include "game/AWeaponManager.h"
#include "game/ADizzyStars.h"
#include "game/AHudElementManager.h"
#include "game/AVibrationManager.h"
#include "game/AEnemy.h"
#include "game/AEnemyBoss.h"
#include "game/AJellyFishHarvester.h"
#include "game/AWeapon.h"
#include "game/AMotorComponent.h"
#include "game/AMotorComponentView.h"
#include "game/APropBomb.h"
#include "game/APlayerManager.h"
#include "game/AAbilityPod.h"
#include "game/APlayerInputComponent.h"
#include "game/APlayerBehaviour.h"
#include "game/AGndMotorComponent.h"
#include "game/AAINavigator.h"
#include "game/TMathAngleBetweenXZ.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/AVoiceData.h"
#include "game/AEntityHash.h"
#include "game/AFollowPositions.h"
#include "game/APropWater.h"
#include "game/APropInteractable.h"
#include "game/APropDoor.h"
#include "game/APropSnapTo.h"
#include "game/APropSwitch.h"
#include "game/APropLever.h"
#include "game/APropGoddard.h"
#include "game/APropTutorial.h"
#include "game/ABikiniBottomRebelEntity.h"
#include "game/AActorTokenMiniGame.h"
#include "game/AFairy.h"
#include "game/AInteractionMarkers.h"
#include "game/ACleftMarkers.h"
#include "game/AShrinkMarkers.h"
#include "game/APossessMarkers.h"
#include "game/AWaterMarkers.h"
#include "game/ALocationIcon.h"
#include "game/APowerupData.h"
#include "game/ACollisionObject.h"
#include "game/ASortedRef.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ACharCollisionHits.h"
#include "game/ARandomHelpers.h"
#include "game/ANTEntityManager.h"
#include "game/APickupNickToken.h"
#include "game/APickupSolid.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ACameraController.h"
#include "game/AAIBehaviour.h"
#include "game/AZombieBase.h"
#include "game/ABombManager.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ASnapToMarkers.h"
#include "game/APickupInvulnerability.h"
#include "game/APropSeesaw.h"
#include "game/APowerupEffect.h"
#include "game/AMissileEffect.h"
#include "game/ALivesManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/APlayerSchedule.h"
#include "toshi/TBoundingBox.h"
#include "game/ATokenManager.h"
#include "game/AGlowManagerView.h"
#include "game/AExplosionManager.h"
#include "game/AWorldStateView.h"
#include "game/APowerupEffectManager.h"
#include "game/AWalkerChains.h"
#include "game/APickup2.h"
#include "toshi/PPropertyReader.h"
#include "game/ACollisionManager2.h"
#include "game/AWorldPropAnimated.h"
#include "toshi/T2Allocator.h"
#include "toshi/TPString8Static.h"
#include "game/AConsoleVar.h"
#include "game/AEnemyManager.h"
#include "game/ASSeqController.h"
#include "game/APropPlayerTeleport.h"
#include "game/AHudData.h"

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ANTCharEntity, 0x10000, 1);

// The unit's .sdata, in address order (after GetClass, whose name the static
// initialiser's wrappers take). No code reads the first two words,
// 0x80195A08 and 0x80195A18.
TINT lbl_801959FC = 0;
const TCHAR *g_szSelectArrow = "SelectArrow";
TINT g_iInvulnerable = 0;
TINT lbl_80195A08 = 0;
TINT g_iInfinitePower = 0; // the infinite ability power toggle (Unk7F009F24's menu)
TINT g_iCutJumpOnRelease = 0;
TINT g_iRibbonShotCheat = 0;
TINT lbl_80195A18 = 0;
TINT g_iPodPlaceSteps = 18;
TFLOAT g_fPodPlaceGap = 0.15f;
// How many directions, and how far past both boxes, slot 145 tries when it
// puts a held prop down.
TINT g_iPutDownSteps = 16;
TFLOAT g_fPutDownLift = 0.3f;
TFLOAT g_fMinPlayerRunAnimSpeed = 0.4f;
TFLOAT g_fMinPlayerWalkAnimSpeed = 0.4f;
TFLOAT g_fDropBombLift = 0.3f;
TFLOAT g_fCommandTapTime = 0.3f;
TINT g_iRegroupMaxNodes = 150; // how many nodes APlayerEntity::FindRegroupPosition searches

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// The animation and event names the player looks up (the static table at
// 0x80127410).
TPString8Static s_strAPlayerEntityRestart = "restart";
TPString8Static s_strAPlayerEntityKnockdown = "knockdown";
TPString8Static s_strAPlayerEntityDeathStart = "death_start";
TPString8Static s_strAPlayerEntityDeathIdle = "death_idle";
TPString8Static s_strAPlayerEntityDefendLp = "defend_lp";
TPString8Static s_strAPlayerEntityDefendLeft = "defend_left";
TPString8Static s_strAPlayerEntityDefendRight = "defend_right";
TPString8Static s_strAPlayerEntityPlayerJumpAttackApex = "jumpAttack_Apex";
TPString8Static s_strAPlayerEntityPlayerJumpAttackEnd = "jumpAttack_End";
TPString8Static s_strAPlayerEntityPickupStart = "pickup_start";
TPString8Static s_strAPlayerEntityPickupIdle = "pickup_idle";
TPString8Static s_strAPlayerEntityPickupRun = "pickup_run";
TPString8Static s_strAPlayerEntityPickupEnd = "pickup_end";
TPString8Static s_strAPlayerEntityPickupThrow = "pickup_throw";
TPString8Static s_strAPlayerEntityTouchObject = "touchObject";
TPString8Static s_strAPlayerEntityReleaseObject = "releaseObject";
TPString8Static s_strAPlayerEntitySkid = "skid";
TPString8Static s_strAPlayerEntitySkidTurn = "skidTurn";
TPString8Static s_strAPlayerEntityAllowRotation = "allowRotation";
TPString8Static s_strAPlayerEntityLeverPull = "lever_pull";
TPString8Static s_strAPlayerEntityActivateLever = "activateLever";
TPString8Static s_strAPlayerEntityJumpButtonTest = "JumpButtonTest";
TPString8Static s_strAPlayerEntityShakeCamera = "ShakeCamera";
TPString8Static s_strAPlayerEntityEndJumpAttack = "EndJumpAttack";
// The colour of the "LocationIcon" frame (0xFFC4007F), set by the static initialiser.
static TINT s_iIconColour = MakeColour(0xFF, 0xC4, 0x00, 0x7F);

// The original's callers leave the argument of these virtuals in r4; their
// code reads it, so they are written as functions that take it.
void SwitchToPlayerImpl(APlayerEntity *a_pPlayer, TINT a_iPlayer);

TINT OnShieldButtonImpl(APlayerEntity *a_pPlayer, TINT a_iOn, TINT a_iRetry);

// The dot product of the x and z parts.
static inline TFLOAT DotXZ(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    return a_rcA.x * a_rcB.x + a_rcA.z * a_rcB.z;
}

// The state kinds (game/AEntityComponentList's free functions), and the debug
// toggle that triples the ribbon effect's size.
TBOOL IsMoveState(TINT a_iState);

TBOOL IsJumpState(TINT a_iState);

// The collision flag constants (ACalamitousCollisionEntity uses them too).
extern const TINT g_uiSolidCollisionFlags;

extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

extern const TFLOAT g_fTwoPi;

// The pooled animation names "run", "walk" and "idle" (game/APooledStrings.cpp's
// table), and the slowest a walk or run animation plays.
extern TPString8 g_strRunLp __asm__("g_strRunLp");

extern TPString8 g_strWalkLp __asm__("g_strWalkLp");

extern TPString8 g_strIdleLp __asm__("g_strIdleLp");

extern TPString8 g_strChained __asm__("g_strChained");

// "chained_struggle" and the particle effect "dust_skid".
extern TPString8 g_strChainedStruggle __asm__("g_strChainedStruggle");

extern TPString8 g_strDustSkid __asm__("g_strDustSkid");

// The player's animation a_rcName if it is playing, else TNULL.
static inline AToshiAnimationRef *FindPlayingAnimation(APlayerEntity *a_pPlayer, const TPString8 &a_rcName)
{
    return a_pPlayer->m_pAnimatable->m_oAnimations.FindRef(a_pPlayer->m_pAnimatable->m_oAnimations.m_llAnimRefs, a_rcName);
}

// The animation's ref in either of the player's animation lists.
static inline AToshiAnimationRef *FindAnimation(AAnimatableObject *a_pAnim, const TPString8 &a_rcName)
{
    AToshiAnimationRef *pRef = a_pAnim->m_oAnimations.FindRef(a_pAnim->m_oAnimations.m_llAnimRefs, a_rcName);
    if (pRef == TNULL) {
        pRef = a_pAnim->m_oAnimations.FindRef(a_pAnim->m_oAnimations.m_llOverlayAnimRefs, a_rcName);
    }
    return pRef;
}

// The query record slot 173 fills in: the best target so far (0x8) is
// the result of the finder. m_fUnk0 is the best facing (the motor's facing
// dotted with the direction to it), m_fRadius the best distance.
struct ATargetQuery {
    TFLOAT m_fBestDot;
    TFLOAT m_fRadius;
    ANTWorldEntity *m_pBest;
    TINT m_iBestIgnored;
};

TBOOL HasLineOfSight(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius) __asm__("HasLineOfSight__FP14ANTWorldEntityRC8TVector4T0f");

using TMath::AABBVsAABB;

// The game's "PowerupData" (game/APowerupDataFile.cpp): the energy floats.
extern TFLOAT *g_pfPowerupData __asm__("g_pfPowerupData");

TINT ToggleInfiniteEnergy();

TFLOAT sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf");

extern T2GlobalAllocator g_oGlobalAllocator;

extern const TFLOAT g_fTwoPi;

// The entity-state tests (the original's small functions in ANTCharEntity's
// unit).
TBOOL IsEnemyAttackEvent(TINT a_iEvent) __asm__("IsEnemyAttack__Fi");

TBOOL IsPropAttackEvent(TINT a_iEvent) __asm__("IsPropAttack__Fi");

TBOOL IsPickupEvent(TINT a_iEvent) __asm__("IsPickupMessage__Fi");

// The seesaw whose TObject part is a_pObject (no null check in the original).
static inline APropSeesaw *SeesawOf(TObject *a_pObject)
{
    return (APropSeesaw *)((TUINT8 *)a_pObject - 0x18);
}

// ADanny's TClass (ADanny.h's includes would put the "[ERROR]" header string
// before the unit's "" in .rodata).
extern TClass g_oDannyClass __asm__("_6ADanny.ms_oClass");

// The largest float (the first path's cost always wins in APlayerEntity::FindRegroupPosition).
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

// The box test of the collision object's mesh list (as in ACollisionManager2.cpp).
TBOOL TestBox(ACollisionModelInstance *a_pList, const TVector4 &a_rCentre, TVector4 *a_pHalf, TINT a_iType,
                  void *a_pFilter) __asm__("TestBox__23ACollisionModelInstanceiiii");

extern TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

// The original has these small virtuals after the static initialiser, as
// inline functions (written out with the vtable), so they are defined inline.
// The search callbacks' Unk1 functions follow them for the same reason.

// Slot 94.
inline TINT APlayerEntity::IsAttacking()
{
    return m_iAttackState != 0;
}

// Slot 97.
inline TINT APlayerEntity::IsShielding()
{
    return m_iShielding;
}

// Slot 104.
inline TBOOL APlayerEntity::CanBeKnockedDown()
{
    return 1;
}

// Slot 105.
inline TBOOL APlayerEntity::CanBeLaunched()
{
    return 1;
}

// Slot 159.
inline void APlayerEntity::OnKilledEnemy()
{
}

// Slot 82.
inline TINT APlayerEntity::IsInvulnerable()
{
    TINT iResult = 0;
    if (g_iInvulnerable != 0 || m_iInDeathZone != 0) {
        iResult = 1;
    }
    return iResult;
}

// Slot 84.
inline TBOOL APlayerEntity::IsGuarded()
{
    TBOOL bResult = 0;
    if (m_pInvulnerability != TNULL) {
        if (m_pInvulnerability->IsUp()) {
            bResult = 1;
        }
    }
    return bResult;
}

// Slot 50.
inline TINT APlayerEntity::IsPlayer()
{
    return 1;
}

// Slot 162.
inline void APlayerEntity::Attack(TINT)
{
}

// Slot 167.
inline void APlayerEntity::PlayChargeAnimation()
{
}

// Slot 168.
inline void APlayerEntity::SetWeaponVisible(TINT)
{
}

// Slot 170.
inline TINT APlayerEntity::IsFiringShrinker()
{
    return m_iFiringShrinker;
}

// Slot 171.
inline void APlayerEntity::UpdateAttackState()
{
}

// Slot 172.
inline TINT APlayerEntity::IgnoresTarget(ANTWorldEntity *a_pOther)
{
    return 0;
}

// Slot 188.
inline void APlayerEntity::PlaySpecialSound()
{
}

// Slot 192.
inline TBOOL APlayerEntity::CanUseSpecial()
{
    return 0;
}

// Slot 193.
inline void APlayerEntity::UseSpecial(TINT)
{
}

// Slot 194.
inline AWeapon *APlayerEntity::GetCurrentWeapon()
{
    return m_pWeaponInUse;
}

// Slot 196.
inline TINT APlayerEntity::GetNumIdleAnimations()
{
    return 0;
}

// Slot 197.
inline TINT APlayerEntity::PlayIdleAnimation(TINT)
{
    return 0;
}

// Slot 198.
inline TINT APlayerEntity::PlaysPhaseSound()
{
    return 1;
}

APlayerEntity::APlayerEntity(TINT a_iPlayer, const TPString8 &a_rName)
    : ANTCharEntity(a_rName)
    , m_iMaxEnergy(100)
    , m_iEnergy(100)
    , m_iFreeEnergy(0)
    , m_fRechargeTimer(0.0f)
    , m_fPendingEnergyTimer(0.01f)
    , m_iPendingEnergy(0)
    , m_iInfiniteEnergy(0)
    , m_fInfiniteEnergyDuration(10.0f)
    , m_fInfiniteEnergyTime(0.0f)
    , m_iDamageBoost(0)
    , m_fDamageBoostDuration(10.0f)
    , m_fDamageBoostTime(0.0f)
    , m_iHudElement(0)
    , m_iCharacterId(4)
    , m_iPlayerIndex(a_iPlayer)
    , m_iAttackState(0)
    , m_pHeldProp(TNULL)
    , m_vHeldOffset(TVector4::VEC_ZERO)
    , m_iHoldingProp(0)
    , m_iCarryingBox(0)
    , m_iCharging(0)
    , m_fChargeTime(0.0f)
    , m_iFiringShrinker(0)
    , m_fTimeSinceAttackButton(0.0f)
    , m_iAttackOnRelease(1)
    , m_iCommandHeld(0)
    , m_fCommandHoldTime(0.0f)
    , m_iUnk39C(0)
    , m_iChosenPlayer(5)
    , m_iShielding(0)
    , m_pShield(TNULL)
    , m_pInvulnerability(TNULL)
    , m_pRibbonEffect(TNULL)
    , m_iChargeAnimation(0)
    , m_iIdleCue(-1)
    , m_iVoice(-1)
    , m_iOutOfEnergyCue(-1)
    , m_iVoiceCue(-1)
    , m_iQueuedVoice(-1)
    , m_fQueuedVoiceTime(0.0f)
    , m_iLowHealthVoiceReady(1)
    , m_fLowHealthRumbleTime(0.0f)
    , m_iVibration(-1)
    , m_fChargeRumbleTime(0.0f)
    , m_iWalkFinished(1)
    , m_iWalkReached(0)
    , m_fWalkTime(0.0f)
    , m_iPodUseStep(0)
    , m_pAbilityPod(TNULL)
    , m_iPullingLever(0)
    , m_pLever(TNULL)
    , m_fUnk43C(0.0f)
    , m_iPowerupEffect(0)
    , m_pWeaponInUse(TNULL)
    , m_iUsingSpecial(0)
    , m_pPossessedCharacter(TNULL)
    , m_iPossessionLocked(0)
    , m_pPlayerMarker(TNULL)
    , m_iTokens(0)
    , m_pChains(TNULL)
    , m_iJumped(0)
    , m_iTeamRespawning(0)
    , m_iShieldQueued(0)
    , m_fUnk4F4(0.0f)
    , m_iTeamRespawnStep(2)
    , m_pLocationIcon(TNULL)
    , m_fRespawnTime(0.0f)
    , m_iWaitingToRespawn(0)
    , m_fPossessionTime(0.0f)
    , m_pFollowPositions(TNULL)
    , m_fIdleTime(0.0f)
    , m_iPlayingIdle(0)
    , m_uiFlags528(0)
    , m_fQueuedJumpTime(0.0f)
    , m_fActionDelay(0.0f)
{
    m_ucEntityBits |= 0x40;
    EnableTrail(0, 1);
    TBOOL bTuning = APowerupData::ms_pSingleton != TNULL;
    if (bTuning == 1) {
        m_fInfiniteEnergyDuration = APowerupData::ms_pSingleton->GetValue(7);
        m_fDamageBoostDuration = APowerupData::ms_pSingleton->GetValue(8);
    }
    m_fIdleVoiceDelay = GetIdleDelay();
    m_iMoveProbeFlags = 1;
    m_pTargetMarkers = new T2DynamicVector<ATargetMarkers *>(&g_oGlobalAllocator, 4, 1);
    ATargetMarkers *pComponent;
    pComponent = new AInteractionMarkers(this);
    pComponent->CreateMarkers();
    AddComponent(pComponent);
    pComponent = new ACleftMarkers(this);
    pComponent->CreateMarkers();
    AddComponent(pComponent);
    pComponent = new AShrinkMarkers(this);
    pComponent->CreateMarkers();
    AddComponent(pComponent);
    pComponent = new APossessMarkers(this);
    pComponent->CreateMarkers();
    AddComponent(pComponent);
    pComponent = new AWaterMarkers(this);
    pComponent->CreateMarkers();
    AddComponent(pComponent);
    m_pCollision->m_iFlags = (g_uiSolidCollisionFlags & ~0x10) | 0x100;
    m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x108;
    m_pFollowPositions = new AFollowPositions(this);
    SetWeapon(0);
}

// Slot 35: the player's setup once the level is loaded: an invulnerability
// shield when the level has invulnerability pickups, the snap-to component
// when it has snap-to points, and the "LocationIcon" picture (in the AI
// colour) when the character has a name.
void APlayerEntity::PostCreate()
{
    if (ANTEntityManager::ms_pSingleton->HasEntityOfClass(&APickupInvulnerability::ms_oClass)) {
        m_pInvulnerability = new AShieldInvulnerability(this);
    }
    if (ANTEntityManager::ms_pSingleton->HasEntityOfClass(&APropSnapTo::ms_oClass)) {
        ASnapToMarkers *pComponent = new ASnapToMarkers(this);
        pComponent->CreateMarkers();
        AddComponent(pComponent);
    }
    if (GetCharacterName() != TNULL) {
        m_pLocationIcon = new ALocationIcon(this, GetCharacterName());
        m_pLocationIcon->SetFrameColour(s_iIconColour);
    }
    ANTWorldEntityAnimated::PostCreate();
}

inline void APlayerEntity::ClearComponents()
{
    m_pTargetMarkers->Clear();
}

APlayerEntity::~APlayerEntity()
{
    if (m_pLocationIcon)
        delete m_pLocationIcon;
    if (m_pInvulnerability)
        delete m_pInvulnerability;
    if (m_pFollowPositions)
        m_pFollowPositions->Destruct(3);
    if (m_iHudElement) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox((AHudElement *)m_iHudElement);
        if (m_iHudElement)
            delete (AHudElement *)m_iHudElement;
    }
    if (m_pPlayerMarker) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pPlayerMarker);
        if (m_pPlayerMarker)
            delete m_pPlayerMarker;
    }
    if (m_iPowerupEffect) {
        ((APowerupEffect *)m_iPowerupEffect)->Stop();
        m_iPowerupEffect = 0;
    }
    T2DynamicVector<ATargetMarkers *>::Iterator oIt = m_pTargetMarkers->Begin();
    while (oIt != m_pTargetMarkers->End()) {
        ATargetMarkers *pComponent = oIt.Value();
        if (pComponent)
            delete pComponent;
        ++oIt;
    }
    ClearComponents();
    if (m_pTargetMarkers)
        delete m_pTargetMarkers;
}

void APlayerEntity::AddComponent(ATargetMarkers *a_pComponent)
{
    m_pTargetMarkers->PushBack(a_pComponent);
}

// Slot 135.
void *APlayerEntity::CreateMotor()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
    pMotor->SetOwner(this);
    pMotor->m_pOwner = this;
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pMotor);
    m_oComponents.m_pMotor->SetGroundFriction(7.0f);
    return FindComponent<AMotorComponent>();
}

// Slot 148: the action button (a_iUnk 1: released, which ends the charge
// started at 0x448). Holding a prop, the player throws it towards the
// nearest target (kind 9) when it is in front, else straight ahead; otherwise
// the player uses the nearest usable thing (slot 164), or with nothing to use
// starts a charge (slot 192) when not possessing.
void APlayerEntity::OnActionButton(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iUsingSpecial != 0) {
            UseSpecial(1);
            m_iUsingSpecial = 0;
        }
        return;
    }
    if (IsDead() != 0 || m_iShielding == 1 || m_iCharging == 1 || m_fActionDelay > 0.0f) {
        return;
    }
    if (m_iHoldingProp == 1) {
        switch (GetState()) {
        case 0:
        case 1:
        case 2: {
            TVector4 vDirection;
            ANTWorldEntity *pTarget = FindTarget(9, 1);
            if (pTarget != TNULL) {
                vDirection = pTarget->m_vTranslation - GetTranslation();
                vDirection.NormaliseXZ();
                if (DotXZ(vDirection, GetFacing()) < 0.0f) {
                    vDirection = GetFacing();
                }
            } else {
                vDirection = GetFacing();
            }
            if (CanPlaceBomb(&vDirection) == 1) {
                SetState(9, -1.0f);
            }
            break;
        }
        }
        return;
    }
    if (IsBusy()) {
        return;
    }
    if (APlayerManager::ms_pSingleton->RespawnDead() == 1) {
        DropTokens(this);
        return;
    }
    TINT iUsed = 0;
    ANTWorldEntity *pTarget = FindTarget(0, 0);
    if (pTarget != TNULL) {
        switch (GetState()) {
        case 0:
        case 1:
        case 2:
        case 15:
        case 16:
            if (m_iCharging == 0) {
                iUsed = UseTarget(pTarget);
            }
            break;
        }
    }
    if (iUsed != 0) {
        return;
    }
    TBOOL bCharge = CanUseSpecial();
    if (bCharge == 1 && a_iUnk == 0 && (m_pPossessedCharacter == TNULL || m_iPossessionLocked == 0)) {
        UseSpecial(0);
        m_iUsingSpecial = bCharge;
    }
}

// Slot 18.
void APlayerEntity::SetVisible(TINT a_iUnk)
{
    if (IsDead() != 0) {
        if (a_iUnk == 1 && m_pPlayerDizzyStars->m_iShown == 0) {
            m_pPlayerDizzyStars->Start();
        } else if (a_iUnk == 0 && m_pPlayerDizzyStars->m_iShown == 1) {
            m_pPlayerDizzyStars->Stop();
        }
    }
    ANTCharEntity::SetVisible(a_iUnk);
}

// Slot 164: the player tries to use a_pTarget (a lever, a door, a pod ...).
TINT APlayerEntity::UseTarget(void *a_pTargetVoid)
{
    ANTWorldEntity *a_pTarget = static_cast<ANTWorldEntity *>(a_pTargetVoid);
    TClass *pSwitch = &APropSwitch::ms_oClass;
    TClass *pLever;
    if (a_pTarget->GetClass()->IsA(pSwitch) || (pLever = &APropLever::ms_oClass, a_pTarget->GetClass()->IsA(pLever))) {
        TVector4 *pTargetPos = &a_pTarget->m_vTranslation;
        if (TVector4::Distance(*pTargetPos, m_vTranslation) > m_fEntityRadius + a_pTarget->m_fEntityRadius) {
            return 0;
        }
        TClass *pLever2 = &APropLever::ms_oClass;
        if (a_pTarget->GetClass()->IsA(pLever2)) {
            TVector4 vDirection = a_pTarget->GetFacing();
            vDirection.Normalise();
            TVector4 vPosition = *pTargetPos;
            TVector4 vOffset = vDirection * 0.655f;
            vPosition.Substract(vOffset);
            WalkTo(&vPosition, &vDirection);
            m_pLever = a_pTarget;
            m_iPullingLever = 1;
        }
        return 1;
    }
    TClass *pGoddard = &APropGoddard::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pGoddard)) {
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x72, TNULL);
        return 1;
    }
    TClass *pTutorial = &APropTutorial::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pTutorial)) {
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x73, TNULL);
        return 1;
    }
    TClass *pRebel = &ABikiniBottomRebelEntity::ms_oClass;
    TClass *pToken;
    if (a_pTarget->GetClass()->IsA(pRebel) || (pToken = &AActorTokenMiniGame::ms_oClass, a_pTarget->GetClass()->IsA(pToken))) {
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8D, TNULL);
        return 1;
    }
    TClass *pPod = &AAbilityPod::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pPod)) {
        AAbilityPod *pAbilityPod = static_cast<AAbilityPod *>(a_pTarget);
        if (pAbilityPod->IsForAnyPlayer() == 1) {
            a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x75, TNULL);
        } else {
            TINT i = 0;
            TVector4 vStep = GetTranslation() - a_pTarget->GetTranslation();
            vStep.NormaliseXZ();
            while (m_iWalkFinished == 1 && i < g_iPodPlaceSteps) {
                i++;
                m_vPodPosition = a_pTarget->GetTranslation() + vStep * (a_pTarget->m_fEntityRadius + g_fPodPlaceGap);
                TVector4 vFace = a_pTarget->GetTranslation() - m_vPodPosition;
                vFace.NormaliseXZ();
                WalkTo(&m_vPodPosition, &vFace);
                vStep.RotateY(g_fTwoPi / (TFLOAT)g_iPodPlaceSteps);
            }
            if (i == g_iPodPlaceSteps && m_iWalkFinished == 1) {
                m_iPodUseStep = 0;
                m_pAbilityPod = TNULL;
            } else {
                m_iPodUseStep = 1;
                m_pAbilityPod = static_cast<AAbilityPod *>(a_pTarget);
            }
        }
        return 1;
    }
    if (a_pTarget->IsPlayer() != 0 && a_pTarget->IsDead() != 0) {
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x84, TNULL);
        return 1;
    }
    if (a_pTarget->CanBePickedUpBy(this) != 0 && m_pHeldProp == TNULL && m_pPossessedCharacter == TNULL) {
        TVector4 vTargetPos = a_pTarget->m_vTranslation;
        TFLOAT fDistance = TVector4::Distance(vTargetPos, m_vTranslation);
        TFLOAT fHeight = TMath::Abs(vTargetPos.y - GetTranslation().y);
        if (fDistance > m_fEntityRadius + a_pTarget->m_fEntityRadius || fHeight > 0.3f) {
            return 0;
        }
        TVector4 vDirection = vTargetPos - m_vTranslation;
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        m_vHeldOffset = *GetHalfSize();
        m_pHeldProp = static_cast<APropBomb *>(a_pTarget);
        if (GetPhasedOut() == (void *)1) {
            m_pHeldProp->SetHeldLook(1);
        }
        m_pHeldProp->m_pCollision->m_iFlags = 0;
        SetState(8, -1.0f);
        SetWeaponVisible(0);
        m_pHeldProp->HandleMessage(static_cast<TObject *>(this), 0x88, TNULL);
        return 1;
    }
    TClass *pFairy = &AFairy::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pFairy)) {
        TFLOAT fDz = m_vTranslation.z - a_pTarget->m_vTranslation.z;
        TFLOAT fDx = m_vTranslation.x - a_pTarget->m_vTranslation.x;
        if (fDx * fDx + fDz * fDz >= 0.5625f) {
            return 0;
        }
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8E, TNULL);
        return 1;
    }
    a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8E, TNULL);
    return 0;
}

// Slot 163.
// Slot 153: uses the weapon in hand on a_pOther when slot 163 allows it (an
// enemy target is told first, through its slot 155); otherwise the aiming
// stops (slot 176, or just the flag at 0x380).
TBOOL APlayerEntity::TryAttack(TINT a_iUnk, ANTWorldEntity *a_pOther)
{
    if (!CanAttack((TINT)a_pOther)) {
        if (m_iChargeAnimation != 0) {
            StopAttack();
        } else {
            m_iCharging = 0;
        }
        return 0;
    }
    TClass *pEnemyClass;
    if (a_pOther != TNULL && (pEnemyClass = &AEnemy::ms_oClass, a_pOther->GetClass()->IsA(pEnemyClass))) {
        AEnemy &rEnemy = static_cast<AEnemy &>(*a_pOther);
        rEnemy.OnPlayerAttack(this, m_iWeapon);
    }
    Attack(a_iUnk);
    return 1;
}

// Slot 174.
void APlayerEntity::ResetCharge()
{
    m_fChargeTime = 0.0f;
}

TBOOL APlayerEntity::CanAttack(TINT)
{
    if (m_iAttackState != 1 && m_iShielding != 1 && m_iPullingLever == 0 && m_iPodUseStep == 0) {
        switch (GetState()) {
        case 0:
        case 1:
        case 2:
        case 15:
        case 16:
            return 1;
        }
    }
    return 0;
}

// Slot 175.
TBOOL APlayerEntity::CanCharge()
{
    if (GetCurrentWeapon() != TNULL) {
        if (HasEnergy(GetCurrentWeapon()->GetShotCost(1, 0)) == 1) {
            return GetCurrentWeapon()->IsUnlocked();
        }
    }
    return 0;
}

void APlayerEntity::StruggleAgainstChains()
{
    static_cast<AWalkerChains *>(m_pChains)->Struggle();
    if (m_pChains != TNULL) {
        if (GetState() != 0x11) {
            if (GetState() != 3) {
                SetState(0x11, -1.0f);
            }
        }
    }
}

// Slot 149: called every frame with 1 while the player is holding the
// action button and with 0 otherwise.
void APlayerEntity::UpdateAttackButton(TINT a_iPressed)
{
    const TFLOAT fMinCharge = 0.1f;
    if (m_pPossessedCharacter != TNULL) {
        UpdatePossessedAttackButton(a_iPressed);
        return;
    }
    if (IsResized() != 0) {
        if (a_iPressed == 0) {
            TINT iReady = 0;
            if (m_iUnk52C != 0 && CanGrow() != 0) {
                iReady = 1;
            }
            if (iReady == 0) {
                return;
            }
            SetScale(1.0f);
        }
    }
    if (a_iPressed != 0) {
        if (m_iAttackPressIgnored != 0) {
            if (m_iCharging == 1) {
                StopAttack();
            }
            return;
        }
        if (m_iCharging != 0) {
            m_iCharging = m_iAttackPressIgnored;
            if (IsDead() == 0 && m_iAttackOnRelease == 1) {
                PickTarget(m_fChargeTime > 1.2f);
            }
        }
        if (m_iAttackOnRelease == 0) {
            m_iAttackOnRelease = 1;
        }
        m_iChargeAnimation = 0;
        m_fChargeTime = 0.0f;
        return;
    }
    m_iAttackPressIgnored = a_iPressed;
    if (m_fTimeSinceAttackButton < fMinCharge || m_iShielding == 1) {
        m_iAttackPressIgnored = 1;
        return;
    }
    TINT iBusy = IsDead();
    if (iBusy != 0) {
        m_iAttackPressIgnored = 1;
        return;
    }
    if ((m_oComponents.m_pMotor->IsOnGround() == 0 && m_oComponents.m_pMotor->FindGroundContact(0.5f, TNULL) == 0)
        || GetState() == 0x8E) {
        if (CanAirAttack() == 1) {
            StartJumpAttack();
            return;
        }
        if (CanCharge() != 0) {
            m_iCharging = 1;
            m_fChargeTime = 0.0f;
            return;
        }
        m_iAttackPressIgnored = 1;
        return;
    }
    TFLOAT fZero = 0.0f;
    m_fTimeSinceAttackButton = fZero;
    if (m_iHoldingProp == 1) {
        TFLOAT fReach = TMath::Max(m_vHeldOffset.x, m_vHeldOffset.z);
        TINT iOut;
        TVector4 vHit;
        TVector4 vForward = GetFacing();
        vForward.NormaliseXZ();
        TVector4 vBomb = m_pHeldProp->GetCentre();
        vBomb.y = m_pHeldProp->GetHalfSize()->y;
        ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
        if (pWorld->CollideSweptAABB(
                m_pHeldProp->GetCentre(), *m_pHeldProp->GetHalfSize(), vForward, &fReach, &vHit, fZero, &iOut,
                m_pCollision, TNULL, 0, m_pHeldProp->GetCollisionFlags(), 0x27) != TNULL) {
            return;
        }
        if (GetState() == 8) {
            return;
        }
        TClass *pAnimated = &AWorldPropAnimated::ms_oClass;
        if (m_pHeldProp->GetClass()->IsA(pAnimated) != 1) {
            return;
        }
        if (m_pHeldProp->CanBeThrown() == 1) {
            SetState(10, -1.0f);
            return;
        }
        ANTWorldEntity *pFound = FindTarget(9, 1);
        TVector4 vFace;
        if (pFound != TNULL) {
            {
                TVector4 vToFound = pFound->m_vTranslation - GetTranslation();
                vFace = vToFound;
            }
            vFace.NormaliseXZ();
            TVector4 vAhead = GetFacing();
            if (vFace.x * vAhead.x + vFace.z * vAhead.z < fZero) {
                vFace = GetFacing();
            }
        } else {
            vFace = GetFacing();
        }
        if (CanPlaceBomb(&vFace) == 1) {
            SetState(9, -1.0f);
        }
        return;
    }
    if (m_iAttackState == 1 || GetState() == 0x84) {
        if (CanCharge() != 0) {
            m_fChargeTime = fZero;
            m_iCharging = 1;
        } else {
            m_iAttackPressIgnored = 1;
        }
    } else {
        if (CanCharge() != 0) {
            m_fChargeTime = fZero;
            m_iCharging = 1;
        } else {
            PickTarget(0);
            m_iAttackPressIgnored = 1;
        }
    }
}

// Slot 147: TTRUE when the player can use the weapon in hand: not aiming
// (0x380), slot 94 off, the motor's slot 15 on, something left to pay with,
// no prop held, not in the slot 42 state unless 0x52C and the base test
// allow it, in a standing or running state, and the invulnerability shield
// not up.
TBOOL APlayerEntity::CanUseWeapon()
{
    if (m_iCharging == 1 || IsAttacking() == 1 || !m_oComponents.m_pMotor->IsOnGround() || IsEmpty() == TTRUE ||
        m_iHoldingProp == 1) {
        return 0;
    }
    if (IsResized()) {
        TBOOL bAllowed = TFALSE;
        if (m_iUnk52C != 0 && ANTCharEntity::CanGrow()) {
            bAllowed = TTRUE;
        }
        if (!bAllowed) {
            return 0;
        }
    }
    switch (GetState()) {
    case 0:
    case 1:
    case 2:
    case 15:
    case 16: {
        TBOOL bResult = TFALSE;
        if (m_pInvulnerability == TNULL || !m_pInvulnerability->IsUp()) {
            bResult = TTRUE;
        }
        return bResult;
    }
    }
    return 0;
}

// Slot 150.
TINT OnShieldButtonImpl(APlayerEntity *a_pPlayer, TINT a_iOn, TINT a_iRetry)
{
    if (a_iOn == 1) {
        if (a_pPlayer->m_iShielding == 0) {
            a_pPlayer->m_iShieldQueued = 0;
        } else {
            a_pPlayer->SetShielding(0);
            a_pPlayer->SetState(2, -1.0f);
            a_pPlayer->m_pShield->Lower();
        }
    } else if (a_pPlayer->GetState() != 0x92 && a_pPlayer->m_iShielding == 0) {
        if (a_pPlayer->CanUseWeapon() == 0) {
            if (a_iRetry != 0) {
                a_pPlayer->m_iShieldQueued = 1;
            }
            return 0;
        }
        a_pPlayer->SetState(0x92, -1.0f);
        a_pPlayer->SetShielding(1);
        a_pPlayer->m_pShield->Raise();
    }
    return 1;
}

// Slot 165: picks the target for the weapon in hand (when it can pay for
// a_iUnk's shot, else slot 185): the current one at 0x16C if it is still in
// the behaviour's range (slot 25), within 60 degrees of the motor's facing,
// not busy (slot 45) and a target (slot 52 or 47), else a new one (kind 5);
// then slot 153 with it.
void APlayerEntity::PickTarget(TINT a_iUnk)
{
    if (GetCurrentWeapon() != TNULL && !HasEnergy(GetCurrentWeapon()->GetShotCost(a_iUnk, 0))) {
        SayOutOfEnergy();
        return;
    }
    TFLOAT fMin;
    TFLOAT fMax;
    m_oComponents.m_pBehaviour->GetAttackRange(&fMin, &fMax);
    if (m_pAttackTarget != TNULL) {
        TVector4 vDirection = m_pAttackTarget->m_vTranslation - GetTranslation();
        TFLOAT fDistance = vDirection.NormaliseXZ();
        TFLOAT fDot = DotXZ(m_oComponents.m_pMotor->GetFacing(), vDirection);
        if (fDistance > fMax || fDistance < fMin || fDot < 0.5f || m_pAttackTarget->IsDead() != 0 ||
            (m_pAttackTarget->IsHostile() == 0 && m_pAttackTarget->IsAttackableProp() == 0)) {
            m_pAttackTarget = FindTarget(5, 0);
        }
    } else {
        m_pAttackTarget = FindTarget(5, 0);
    }
    TryAttack(a_iUnk, m_pAttackTarget);
}

// Slot 173: a_pEntity becomes the query's best target when it is closer (and,
// unless it is a slot 51 target or a_iMode is 1, faced more) than the one so
// far. a_iMode 1 also takes ignored entities but needs their boxes to touch;
// a_iFlag 1 needs a clear line to it.
// NonMatching: 7 words off. bIgnored and bAnyFacing swap registers (r24 and
// r25); everything else matches. decomp-permuter only matched it by wrapping
// `bIgnored = TTRUE` in a do-while(0), which makes GCC weight that variable
// higher; no natural form found yet.
void APlayerEntity::ConsiderTarget(ANTWorldEntity *a_pEntity, ATargetQuery *a_pQuery, TINT a_iMode, TINT a_iFlag)
{
    if (IsIgnored(a_pEntity) == TFALSE && a_iMode != 1)
        return;
    TBOOL bIgnored = TFALSE;
    if ((((AAIBehaviour *)m_pEnemyBehaviour)->IsTargetValid((ANTCharEntity *)a_pEntity) != 0 || a_pEntity->IsAttackableProp() ||
         IgnoresTarget(a_pEntity) != 0) &&
        !a_pEntity->CanBePickedUpBy(this)) {
        bIgnored = TTRUE;
    }
    if (!bIgnored && a_pQuery->m_iBestIgnored != 0 && a_iMode == 0)
        return;
    if (a_iFlag == 1) {
        TVector4 vPosition = GetEyePosition();
        if (!HasLineOfSight(this, vPosition, a_pEntity, -1.0f))
            return;
    }
    TVector4 vDirection = a_pEntity->GetTranslation() - GetTranslation();
    TFLOAT fDistance = vDirection.NormaliseMag();
    TFLOAT fDot = m_oComponents.m_pMotor->GetFacing().DotProduct3(vDirection);
    TBOOL bAnyFacing = TFALSE;
    if (a_pEntity->IsWater() == 1 || a_iMode == 1) {
        bAnyFacing = TTRUE;
    }
    if (a_iMode == 1) {
        if (fDistance >= a_pQuery->m_fRadius)
            return;
        if (!AABBVsAABB(m_vTranslation, *GetHalfSize(), a_pEntity->m_vTranslation, *a_pEntity->GetHalfSize(), TNULL))
            return;
    } else if (fDistance < m_fEntityRadius + a_pEntity->m_fEntityRadius && fDistance < a_pQuery->m_fRadius) {
        // Touching and in range: taken whatever the facing.
        a_pQuery->m_fBestDot = fDot;
        a_pQuery->m_fRadius = fDistance;
        a_pQuery->m_pBest = a_pEntity;
        a_pQuery->m_iBestIgnored = bIgnored;
        return;
    } else {
        if (!bAnyFacing && fDot <= a_pQuery->m_fBestDot)
            return;
        if (fDistance >= a_pQuery->m_fRadius)
            return;
    }
    a_pQuery->m_fBestDot = fDot;
    a_pQuery->m_fRadius = fDistance;
    a_pQuery->m_pBest = a_pEntity;
    a_pQuery->m_iBestIgnored = bIgnored;
}

// Slot 169: TTRUE if the player ignores a_pEntity (its behaviour says so,
// slots 47, 48, 49, 172 or 40, water, snap-to points, zombies, or a slot 50
// entity that is busy).
TBOOL APlayerEntity::IsIgnored(ANTWorldEntity *a_pEntity)
{
    TBOOL bIgnore = TFALSE;
    TClass *pWater;
    TClass *pSnapTo;
    TClass *pZombie;
    if (static_cast<AAIBehaviour *>(m_pEnemyBehaviour)->IsTargetValid(static_cast<ANTCharEntity *>(a_pEntity)) != 0 ||
        a_pEntity->IsAttackableProp() || a_pEntity->CanInteract() || a_pEntity->CanBePickedUpBy(this) ||
        IgnoresTarget(a_pEntity) != 0 || a_pEntity->CanBeShrunk() != 0 ||
        (pWater = &APropWater::ms_oClass, a_pEntity->GetClass()->IsA(pWater)) ||
        (pSnapTo = &APropSnapTo::ms_oClass, a_pEntity->GetClass()->IsA(pSnapTo)) ||
        (pZombie = &AZombieBase::ms_oClass, a_pEntity->GetClass()->IsA(pZombie)) ||
        (a_pEntity->IsPlayer() != 0 && a_pEntity->IsDead() != 0)) {
        bIgnore = TTRUE;
    }
    return bIgnore;
}

// Slot 55.
void APlayerEntity::UpdateAttachments()
{
    if (m_iHoldingProp == 1) {
        MoveCarriedBomb();
    }
    MoveAttachments();
}

// Slot 11: the player's update.
void APlayerEntity::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pLocationIcon != TNULL) {
        TINT iVisible = 0;
        if (!ASSeqController::ms_pSingleton->IsPlaying() && ACameraController::ms_pSingleton->m_iMode != 4)
            iVisible = 1;
        m_pLocationIcon->m_iEnabled = iVisible;
    }
    m_pFollowPositions->UpdatePositions();
    if (m_fActionDelay > 0.0f)
        m_fActionDelay -= a_fDeltaTime;
    UpdatePossession(a_fDeltaTime);

    if (IsDead() && GetState() != 0x83) {
        if (m_iHudElement != 0)
            ((ACharacterHudElement *)m_iHudElement)->ShowCharacterPicture();
        AWorldStateView::ms_pSingleton->StartPlayerHudFades(5);
        AWorldStateView::ms_pSingleton->ShowHUD();
        FindComponent<AAISchedule>()->SetEnabled(1);
        FindComponent<AAIBehaviour>()->SetEnabled(1);
        FindComponent<AAINavigator>()->SetEnabled(1);
        ResetComponents();
        FindComponent<APlayerSchedule>()->StartSchedule(0x75);
    }

    if (IsDead()) {
        if (m_iWaitingToRespawn == 0) {
            m_fRespawnTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fRespawnTime;
            m_iWaitingToRespawn = 1;
        } else if (m_fRespawnTime > 0.0f) {
            m_fRespawnTime -= a_fDeltaTime;
        } else {
            m_pPlayerMarker->ShowMarker(0);
            Respawn(TNULL);
        }
    }
    if (m_iCarryingBox == 1)
        UpdateCarryBox(0);
    m_fTimeSinceAttackButton += a_fDeltaTime;
    if (m_iPendingLife != 0)
        UpdatePendingLife(a_fDeltaTime);
    if (m_iPendingEnergy != 0)
        UpdatePendingEnergy(a_fDeltaTime);
    if (IsAttacking())
        UpdateAttackState();

    if (m_iCharging != 0) {
        m_fChargeTime += a_fDeltaTime;
        if (m_iChargeAnimation == 0 && m_fChargeTime > 0.2f) {
            TINT iResult;
            if (m_iAttackState == 0 && GetState() != 0x84 &&
                (iResult = m_oComponents.m_pMotor->FindGroundContact(0.5f, TNULL)) == 1 && !IsJumpState(GetState())) {
                PlayChargeAnimation();
                m_iChargeAnimation = iResult;
            } else {
                m_fChargeTime = 0.0f;
            }
        }
        if (m_iChargeAnimation == 1) {
            m_fChargeRumbleTime += a_fDeltaTime;
            if (m_fChargeTime > 1.2f)
                SetChargeRumble(1);
            if (AGameplayData::ms_pSingleton->m_pGeneral->m_fChargeRumbleTime + 1.2f < m_fChargeRumbleTime)
                SetChargeRumble(0);
        }
    } else {
        SetChargeRumble(0);
        m_fChargeRumbleTime = 0.0f;
    }

    if (m_iShielding != 0) {
        FindComponent<AGndMotorComponent>()->SetMovementLocked(1);
        m_pShield->Tick(a_fDeltaTime);
        if (IsEmpty() == TTRUE)
            OnShieldButton(1, 1);
    } else if (m_iPendingEnergy == 0) {
        if (m_iEnergy < g_pfPowerupData[4] * 100.0f) {
            m_fRechargeTimer -= a_fDeltaTime;
            if (m_iRecharging != 0 && m_fRechargeTimer < 0.0f) {
                m_fRechargeTimer = g_pfPowerupData[5] * 0.01f + m_fRechargeTimer;
                AddEnergy(1);
            } else if (m_fRechargeTimer < -g_pfPowerupData[3]) {
                m_iRecharging = 1;
                m_fRechargeTimer = 0.0f;
            }
        } else if (m_iRecharging != 0) {
            m_iRecharging = 0;
        }
    }

    TBOOL bUnk294 = m_iPendingLife != 0;
    if (!bUnk294 && !IsDead()) {
        if (m_iHealth < m_iMaxHealth * AHudData::ms_pSingleton->m_pBars->m_fLowEnergy) {
            if (m_fLowHealthRumbleTime < AGameplayData::ms_pSingleton->m_pGeneral->m_fLowEnergyTime) {
                m_fLowHealthRumbleTime += a_fDeltaTime;
            } else {
                m_fLowHealthRumbleTime = 0.0f;
                AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 2, 2, 3, 0);
            }
            PlayVoiceCue();
        } else {
            m_iLowHealthVoiceReady = 1;
            m_fLowHealthRumbleTime = 0.0f;
        }
    }

    if (m_iQueuedVoice != -1) {
        if (m_fQueuedVoiceTime > 0.0f) {
            m_fQueuedVoiceTime -= a_fDeltaTime;
        } else {
            ASoundManager *pSound = ASoundManager::ms_pSingleton;
            if (!pSound->IsCueActive(m_iVoice)) {
                m_iVoice = pSound->PlayCue3D(m_iQueuedVoice, m_vTranslation.AsVector3(), -1.0f);
                pSound->SetCueCallback(m_iVoice, 1, VoiceEndedCallback, this);
            }
            m_fQueuedVoiceTime = 0.0f;
            m_iQueuedVoice = -1;
        }
    }
    if (m_fInfiniteEnergyTime > 0.0f) {
        m_fInfiniteEnergyTime -= a_fDeltaTime;
    } else {
        m_fInfiniteEnergyTime = 0.0f;
        if (SetInfiniteEnergy(0) == 1 && m_iPowerupEffect != 0) {
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
            m_iPowerupEffect = 0;
        }
    }
    if (m_fDamageBoostTime > 0.0f) {
        m_fDamageBoostTime -= a_fDeltaTime;
    } else {
        m_fDamageBoostTime = 0.0f;
        if (SetDamageBoost(0) == 1 && m_iPowerupEffect != 0) {
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
            m_iPowerupEffect = 0;
        }
    }
    if (m_fInvulnerableTime > 0.0f) {
        m_fInvulnerableTime -= a_fDeltaTime;
    } else {
        m_fInvulnerableTime = 0.0f;
        SetInvulnerable(0);
    }
    m_pRibbonEffect->Update(a_fDeltaTime);
    m_pPlayerDizzyStars->Update(a_fDeltaTime);
    if (m_iWalkFinished == 0)
        UpdateWalkTo(a_fDeltaTime);

    TVector4 vRight = GetTransform().AsBasisVector4(BASISVECTOR_RIGHT);
    ANTCharEntity::Tick(a_fDeltaTime);

    if (GetState() == 0x85) {
        TVector4 vVelocity;
        FindComponent<AGndMotorComponent>()->GetVelocity(vVelocity);
        if (m_oComponents.m_pMotor->IsOnGround() || (m_oComponents.m_pMotor->IsGravityEnabled() && vVelocity.y <= 0.2f))
            SetState(0x86, -1.0f);
    }

    if (m_iShieldQueued != 0 && GetState() != 0x92 && CanUseWeapon() == TTRUE) {
        m_iShieldQueued = 0;
        if (IsPlayerControlled() == TTRUE) {
            SetState(0x92, -1.0f);
            SetShielding(1);
            m_pShield->Raise();
        }
    }

    if (m_iShielding != 0) {
        TVector4 vForward = GetFacing();
        TFLOAT fSide = vForward.x * vRight.x + vForward.z * vRight.z;
        if (fSide < -0.01f) {
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendRight.m_oString);
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLp.m_oString);
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendLeft.m_oString))
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendLeft.m_oString);
        } else if (fSide > 0.01f) {
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLeft.m_oString);
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLp.m_oString);
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendRight.m_oString))
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendRight.m_oString);
        } else {
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendRight.m_oString);
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLeft.m_oString);
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendLp.m_oString))
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendLp.m_oString);
        }
    }

    if (m_iTeamRespawning != 0) {
        switch (m_iTeamRespawnStep) {
        case 2:
            ANickToonsWorldState::ms_pSingleton->m_fFade = 0.0f;
            ANickToonsWorldState::ms_pSingleton->SetColourIndex(1);
            ANickToonsWorldState::ms_pSingleton->m_iFadeMode = 2;
            m_iTeamRespawnStep = 1;
            break;
        case 0:
            ANickToonsWorldState::ms_pSingleton->m_iFadeMode = 1;
            m_iTeamRespawnStep = 2;
            m_iTeamRespawning = 0;
            break;
        case 1:
            if (ANickToonsWorldState::ms_pSingleton->m_iFadeMode == 0) {
                APropPlayerTeleport oTeleport;
                oTeleport.SetRespawnPoint(APlayerManager::ms_pSingleton->m_vSpawnPosition);
                oTeleport.TeleportAll();
                APlayerManager::ms_pSingleton->RespawnDead();
                m_iTeamRespawnStep = 0;
            }
            break;
        }
    }

    if (m_fIdleVoiceDelay > 0.0f) {
        m_fIdleVoiceDelay -= a_fDeltaTime;
    } else {
        if (ShouldPlayIdleAnimation() == TTRUE && !ASSeqController::ms_pSingleton->IsPlaying())
            OnIdleAnimation();
        m_fIdleVoiceDelay = GetIdleDelay();
    }
    if (m_fTimeSinceAttack > AGameplayData::ms_pSingleton->m_pGeneral->m_fAttackMemory)
        SetCallingForHelp(1);
    if (m_iPodUseStep != 0)
        UpdatePodUse();
    if (m_iPullingLever != 0) {
        if (m_iPullingLever == 1) {
            if (m_iWalkFinished == 1) {
                if (m_iWalkReached != 0) {
                    SetState(6, -1.0f);
                    m_iPullingLever = 0;
                } else {
                    m_iPullingLever = 0;
                    m_pLever = TNULL;
                }
            }
        } else {
            m_iPullingLever = 0;
            m_pLever = TNULL;
        }
    }
    if (m_fUnk4F4 > 0.0f)
        m_fUnk4F4 -= a_fDeltaTime;
    if (IsGuarded())
        m_pInvulnerability->Tick(a_fDeltaTime);

    for (T2DynamicVector<ATargetMarkers *>::Iterator oIt = m_pTargetMarkers->Begin(); oIt != m_pTargetMarkers->End(); ++oIt)
        oIt.Value()->UpdateTargets();

    if (m_pChains != TNULL) {
        m_oComponents.m_pMotor->SetMovementLocked(1);
        m_oComponents.m_pMotor->SetJumpDisabled(1);
    } else {
        m_oComponents.m_pMotor->SetJumpDisabled(0);
    }

    if (m_oComponents.GetUnk14()->m_iEnabled == 0 && GetState() == 2 && m_iPlayingIdle == 0 && m_iAttackState == 0) {
        m_fIdleTime += a_fDeltaTime;
        if (m_fIdleTime > 10.0f) {
            TINT iCount = GetNumIdleAnimations();
            if (iCount > 0) {
                TINT iPick = ARandom::ms_pSingleton->m_oRandom.GetInt(iCount);
                m_iPlayingIdle = PlayIdleAnimation(iPick);
            }
            m_fIdleTime = 0.0f;
        }
    } else if (m_fIdleTime > 0.0f) {
        m_fIdleTime = 0.0f;
    }

    if (m_fQueuedJumpTime > 0.0f) {
        TBOOL bResult = CanJumpAttack();
        if (bResult == TTRUE) {
            m_oComponents.m_pMotor->Jump(0);
            m_iJumped = bResult;
            m_fQueuedJumpTime = 0.0f;
        } else {
            m_fQueuedJumpTime -= a_fDeltaTime;
        }
    }

    if (AWeaponManager::ms_pSingleton->GetCurrentSlot(m_iPlayerIndex) != m_iWeapon && CanSwitchWeapon() == TTRUE)
        SetWeapon(AWeaponManager::ms_pSingleton->GetCurrentSlot(m_iPlayerIndex));
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE)
        m_pPlayerMarker->ShowMarker(0);
}

// Slot 141: the movement animation for the motor state (1 run, 0 walk,
// 2 idle): "chained" while held by a walker's chains, the pickup ones while
// carrying, else the plain ones; walk and run play at the motor's speed
// ratio, at least 0.4.

void APlayerEntity::SetChargeRumble(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iVibration == -1) {
            m_iVibration = AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 2, 2, 4, 1);
        }
    } else if (m_iVibration != -1) {
        AVibrationManager::ms_pSingleton->Stop(m_iVibration);
        m_iVibration = -1;
    }
}

// Moves the carried bomb to the player's right hand ("ch_r_locator"), no
// higher than the player's own position.
void APlayerEntity::MoveCarriedBomb()
{
    TINT iBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));
    TMatrix44 oHand;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(iBone, oHand);
    TMatrix44 oMatrix = GetTransform();
    TVector3 vHand = oHand.GetTranslation3();
    oMatrix.GetTranslation3() = vHand;
    if (oMatrix.m_f42 > m_vTranslation.y)
        oMatrix.m_f42 = m_vTranslation.y;
    m_pHeldProp->SetMatrix(oMatrix);
}

// Recomputes the box (centre at 0x370, half sizes at 0x360, offset at 0x350)
// that the player's collision object takes while it carries a_pUnk320. The
// box covers the player and the carried object.
void APlayerEntity::UpdateCarryBox(TINT a_iUnk)
{
    TVector4 vBase = GetTranslation() - TVector4(0.0f, m_vHeldOffset.y, 0.0f, 1.0f);
    TVector4 vOffset = m_pHeldProp->GetCentre();
    TVector4 vBox = *m_pHeldProp->GetHalfSize();
    if (m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupEnd.m_oString)) {
        vBox.Add(TVector4(0.1f, 0.1f, 0.1f, 1.0f));
        vOffset = TVector4(0.0f, 0.0f, 0.35f, 1.0f);
        vOffset.z += vBox.z;
        TVector4 vForward = GetFacing();
        TMatrix44 oMatrix;
        oMatrix.LookAtDirection(vForward, TVector4::VEC_NEGY);
        oMatrix.GetTranslation() = m_vTranslation;
        TMatrix44::TransformVector(vOffset, oMatrix, vOffset);
        vOffset.y -= vBox.y;
    }
    TVector4 vMax;
    TVector4 vMin;
    vMax.y = TMath::Min(vBase.y - m_vHeldOffset.y, vOffset.y - vBox.y);
    vMin.y = TMath::Max(vBase.y + m_vHeldOffset.y, vOffset.y + vBox.y);
    vMax.z = TMath::Max(vBase.z + m_vHeldOffset.z, vOffset.z + vBox.z);
    vMin.z = TMath::Min(vBase.z - m_vHeldOffset.z, vOffset.z - vBox.z);
    vMax.x = TMath::Max(vBase.x + m_vHeldOffset.x, vOffset.x + vBox.x);
    vMin.x = TMath::Min(vBase.x - m_vHeldOffset.x, vOffset.x - vBox.x);
    TVector4 vHalf = (vMax - vMin) / 2.0f;
    TVector4 vCenter = vMin + vHalf;
    vHalf.Abs4();
    vCenter.w = 1.0f;
    vHalf.w = 1.0f;
    if (a_iUnk != 1
        && ACollisionManager2::ms_pSingleton->CollideAABB(vCenter, &vHalf, m_pCollision, TNULL, 0, m_iCollisionFlags, 0x27) != TNULL) {
        TVector4 vSum = vBase + m_vCarryBoxOffset;
        m_vCollisionCentre = vSum;
    } else {
        m_vHalfSize = vHalf;
        m_vCollisionCentre = vCenter;
        TVector4 vDelta = m_vCollisionCentre - vBase;
        m_vCarryBoxOffset = vDelta;
    }
    UpdateRadius();
    m_pCollision->m_vHalfSize = m_vHalfSize;
    m_pCollision->m_vCentre = m_vCollisionCentre;
}

// Slot 28.
TVector4 *APlayerEntity::GetHalfSize()
{
    if (m_iCarryingBox == 1) {
        return &m_vHalfSize;
    }
    return &m_vEntityHalfSize;
}

// Slot 29.
TVector4 APlayerEntity::GetCentre()
{
    if (m_iCarryingBox == 1) {
        return m_vCollisionCentre;
    }
    return ANTWorldEntity::GetCentre();
}

// Slot 14.
void APlayerEntity::SetPosition(const TVector4 &a_rcPosition)
{
    if (m_iCarryingBox == 1) {
        TVector4 vOffset = m_vCollisionCentre - GetTranslation();
        vOffset.y += m_vHalfSize.y;
        TVector4 vNew = a_rcPosition - vOffset;
        ANTWorldEntityAnimated::SetPosition(vNew);
        UpdateCarryBox(0);
    } else {
        ANTWorldEntityAnimated::SetPosition(a_rcPosition);
    }
}

void APlayerEntity::CreateMessageBox()
{
    m_pPlayerMarker = new APlayerMarkerHudElement((TINT)this);
    AHudElementManager::ms_pSingleton->AddMessageBox(m_pPlayerMarker);
    m_pPlayerMarker->ShowMarker(0);
}

// Slot 6: a sequence takes (a_iStart != 0) or gives back the player. A held prop is put
// down where the player stands (a bomb goes back to the bomb manager, any
// other prop gets its slot 18), else the player picks the prop up again;
// then the collision flags, the model's offset, the HUD, the shield and the
// hand effect are reset before ANTCharEntity's slot 6.
TBOOL APlayerEntity::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    StopAttack();
    if (a_iStart == 1) {
        if (m_iHoldingProp == 1) {
            m_iHoldingProp = 0;
            m_iCarryingBox = 0;
            m_pCollision->m_vHalfSize = m_vHeldOffset;
            m_pCollision->m_vCentre = m_vTranslation;
            TClass *pBomb = &APropBomb::ms_oClass;
            if (m_pHeldProp->GetClass()->IsA(pBomb)) {
                ABombManager::ms_pSingleton->ReturnBomb(m_pHeldProp);
                m_pHeldProp = TNULL;
            } else {
                m_pHeldProp->SetVisible(0);
            }
        } else if (m_pHeldProp != TNULL) {
            m_pHeldProp = TNULL;
            m_pAnimatable->KillAllAnimations();
        }
    } else if (m_pHeldProp != TNULL) {
        m_iHoldingProp = 1;
        m_iCarryingBox = 1;
        m_pHeldProp->SetVisible(1);
        SetWeaponVisible(0);
    }
    m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x108;
    m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
    ResetPlayerState();
    m_iCharging = 0;
    if (m_pPlayerMarker != TNULL) {
        m_pPlayerMarker->ShowMarker(a_iStart ^ 1);
    }
    if (m_pShield->IsUp()) {
        m_pShield->Lower();
    }
    SetInvulnerable(0);
    if (m_pPlayerDizzyStars->m_iShown != 0) {
        m_pPlayerDizzyStars->Stop();
    }
    return ANTCharEntity::SetInSequence(a_iStart, a_pSeq, a_iActor);
}

// Slot 145: a_iUnk 1 hands the player to a human (the camera's key 5, the
// player's own icon colour), else to the AI: the HUD element hides, a jump
// attack stops, a possession ends, the AI walk starts, and a held prop is
// put down in the first of g_iPutDownSteps directions around the player where
// it fits (else dropped at the player's feet).
void APlayerEntity::SetHumanControlled(TINT a_iUnk)
{
    if (m_pShield != TNULL) {
        m_pShield->Lower();
    }
    if (m_iShielding == 1) {
        SetShielding(0);
    }
    if (a_iUnk == 1) {
        if (AWorldStateView::IsSingletonCreated() == TTRUE) {
            AWorldStateView::ms_pSingleton->StartPlayerHudFades(5);
            AWorldStateView::ms_pSingleton->ShowHUD();
        }
        if ((TINT)GetPhasedOut() == 1) {
            m_pCollision->m_iFlags = 0x10;
            m_iCollisionFlags = 0xD0;
        } else {
            m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x188;
        }
        if (m_pLocationIcon != TNULL) {
            m_pLocationIcon->SetFrameColour(APlayerManager::ms_pSingleton->GetColour(m_iCharacterId));
        }
    } else {
        if (m_pLocationIcon != TNULL) {
            m_pLocationIcon->SetFrameColour(s_iIconColour);
        }
        if (AWorldStateView::IsSingletonCreated() == TTRUE && m_iHudElement != 0) {
            ((ACharacterHudElement *)m_iHudElement)->ShowCharacterPicture();
        }
        m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x88;
        if ((TINT)GetPhasedOut() == 1) {
            m_pCollision->m_iFlags = 0x10;
            m_iCollisionFlags = 0x1D0;
        } else {
            m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x180;
        }
        if (m_iCharging != 0) {
            StopAttack();
        }
        if (GetState() == 0x85) {
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPlayerJumpAttackApex.m_oString);
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
            m_oComponents.m_pMotor->SetGravityScale(1.0f);
        }
        if (m_iPlayerIndex == 3 && m_iPossessionLocked == 0) {
            EndPossession();
        }
        if (m_iWalkFinished == 0) {
            EndWalkTo();
        }
        m_iPodUseStep = 0;
        m_iPullingLever = 0;
        if (m_pHeldProp != TNULL) {
            TVector4 vDirection = GetFacing();
            TBOOL bPlaced = TFALSE;
            vDirection.NormaliseXZ();
            for (TINT i = 0; i < g_iPutDownSteps; i++) {
                if (CanPlaceBomb(&vDirection)) {
                    bPlaced = TTRUE;
                    m_oComponents.m_pMotor->SetFacing(vDirection);
                    SetFacingDirection(vDirection);
                    SetState(9, -1.0f);
                    break;
                }
                vDirection.RotateY(g_fTwoPi / (TFLOAT)g_iPutDownSteps);
            }
            if (!bPlaced) {
                APropBomb *pProp = m_pHeldProp;
                ReleaseBomb(0);
                SetWeaponVisible(1);
                TVector4 vPosition = GetCentre();
                vPosition.y -= GetHalfSize()->y + pProp->GetHalfSize()->y + g_fPutDownLift;
                pProp->SetPosition(vPosition);
            }
        }
        m_iShieldQueued = 0;
        m_fQueuedJumpTime = 0.0f;
    }
    m_oComponents.m_pMotor->SetFaceVelocity(1);
    ANTCharEntity::SetPlayerControlled(a_iUnk);
}

void APlayerEntity::CreateHUD(AHudPair a_oPos, AHudPair a_oSize, TFLOAT a_f0, TFLOAT a_f1,
                                TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6)
{
    ACharacterHudElement *pElement = new ACharacterHudElement((TINT)this, a_oPos, a_oSize, a_f0, a_f1, a_f2, a_i4, a_i5, a_i6);
    m_iHudElement = (TINT)pElement;
    AHudElementManager::ms_pSingleton->AddMessageBox(pElement);
}

void APlayerEntity::AddEnergy(TINT a_iUnk)
{
    TINT bBusy = 0;
    if (m_iInfiniteEnergy != 0 || m_iFreeEnergy != 0 || g_iInfinitePower != 0) {
        bBusy = 1;
    }
    if (bBusy != 1 || a_iUnk >= 0) {
        m_iPendingEnergy += a_iUnk;
        if (a_iUnk <= 0 && m_iRecharging == 1) {
            m_iRecharging = 0;
        }
    }
}

void APlayerEntity::UpdatePendingEnergy(TFLOAT a_fDeltaTime)
{
    TINT bBusy = 0;
    if (m_iInfiniteEnergy != 0 || m_iFreeEnergy != 0 || g_iInfinitePower != 0) {
        bBusy = 1;
    }
    if (bBusy == 1 && m_iPendingEnergy < 0) {
        m_iPendingEnergy = 0;
        return;
    }
    // Every 0.01 seconds, move one step of the pending amount (0x2F4) into
    // 0x2E4, then keep 0x2E4 within 0..100.
    if (m_fPendingEnergyTimer < 0.0f || (m_fPendingEnergyTimer -= a_fDeltaTime) < 0.0f) {
        m_fPendingEnergyTimer += 0.01f;
        TINT iPending = m_iPendingEnergy;
        if (iPending > 0) {
            if (iPending < AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep) {
                m_iEnergy += iPending;
                m_iPendingEnergy = 0;
            } else {
                m_iEnergy += AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
                m_iPendingEnergy = iPending - AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
            }
        } else if (iPending < 0) {
            if (iPending > -AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep) {
                m_iEnergy += iPending;
                m_iPendingEnergy = 0;
            } else {
                m_iEnergy -= AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
                m_iPendingEnergy = iPending + AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
            }
        }
    }
    if (m_iEnergy < 0)
        m_iEnergy = 0;
    if (m_iEnergy > 100)
        m_iEnergy = 100;
}

TBOOL APlayerEntity::SetInfiniteEnergy(TINT a_iOn)
{
    if (a_iOn != 1) {
        m_fInfiniteEnergyTime = 0.0f;
        if (m_iInfiniteEnergy == 1) {
            m_iInfiniteEnergy = a_iOn;
            return 1;
        }
    } else {
        m_fInfiniteEnergyTime = m_fInfiniteEnergyDuration;
    }
    m_iInfiniteEnergy = a_iOn;
    return 0;
}

TBOOL APlayerEntity::SetDamageBoost(TINT a_iOn)
{
    m_fDamageBoostTime = (a_iOn == 1) ? m_fDamageBoostDuration : 0.0f;
    if (m_iDamageBoost == 1 && a_iOn == 0) {
        m_iDamageBoost = a_iOn;
        return 1;
    }
    m_iDamageBoost = a_iOn;
    return 0;
}

// Slot 133: the animation for the state a_iUnk (the pickup ones while a prop
// is held at 0x340); others go to ANTCharEntity's.
void APlayerEntity::PlayStateAnimation(TINT a_iUnk)
{
    if (m_iHoldingProp == 1) {
        switch (a_iUnk) {
        case 2:
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupIdle.m_oString))
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupIdle.m_oString);
            break;
        case 0:
        case 1:
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupRun.m_oString))
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
            break;
        case 9:
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPickupRun.m_oString);
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupEnd.m_oString);
            break;
        case 10:
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPickupRun.m_oString);
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupThrow.m_oString);
            break;
        default:
            ANTCharEntity::PlayStateAnimation(a_iUnk);
            break;
        }
        return;
    }
    switch (a_iUnk) {
    case 0x84:
        m_pAnimatable->StopAnimation(g_strWalkLp);
        m_pAnimatable->StopAnimation(g_strRunLp);
        break;
    case 0x83:
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDeathIdle.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDeathStart.m_oString))
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityDeathStart.m_oString);
        break;
    case 8:
        m_pAnimatable->StopAnimation(g_strWalkLp);
        m_pAnimatable->StopAnimation(g_strRunLp);
        m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupStart.m_oString);
        break;
    case 0x92:
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendLp.m_oString))
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendLp.m_oString);
        break;
    case 0x85:
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPlayerJumpAttackApex.m_oString))
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPlayerJumpAttackApex.m_oString);
        break;
    case 0x86:
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString)) {
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
            FindAnimation(m_pAnimatable, s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
        }
        break;
    case 0xF:
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntitySkid.m_oString)) {
            m_pAnimatable->PlayAnimation(s_strAPlayerEntitySkid.m_oString);
            AParticleManager::ms_pSingleton->StartEffect(g_strDustSkid, m_vTranslation, GetFacing(), TTRUE);
        }
        break;
    case 0x10:
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntitySkidTurn.m_oString)) {
            m_oComponents.m_pMotor->SetFaceVelocity(0);
            m_pAnimatable->PlayAnimation(s_strAPlayerEntitySkidTurn.m_oString);
            AParticleManager::ms_pSingleton->StartEffect(g_strDustSkid, m_vTranslation, GetFacing(), TTRUE);
        }
        break;
    case 6:
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityLeverPull.m_oString)) {
            SetWeaponVisible(0);
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityLeverPull.m_oString);
            SetStateTimeOut(m_pAnimatable->GetAnimationDuration(s_strAPlayerEntityLeverPull.m_oString));
        }
        break;
    case 0x11:
        if (!m_pAnimatable->IsPlayingAnimation(g_strChainedStruggle))
            m_pAnimatable->PlayAnimation(g_strChainedStruggle);
        break;
    case 0x12:
        if (!m_pAnimatable->IsPlayingAnimation(g_strIdleLp))
            m_pAnimatable->PlayAnimation(g_strIdleLp);
        break;
    default:
        ANTCharEntity::PlayStateAnimation(a_iUnk);
        break;
    }
}

// Slot 25: the player's state change. State 0x85 starts the jump attack
// (0x86 ends it, with the ribbon effect and a rumble), states 15 and 16
// (skids) are refused while a prop is held, and state 9 (throwing) turns
// the player to the nearest target in front.
// NonMatching: 59 words off, all in the state 9 block: the original keeps
// the facing fallback's temporary at 0x28 in r28 (and the state in r27);
// here the two swap. decomp-permuter found nothing that keeps the meaning.
void APlayerEntity::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState != GetState() && a_iState == 0x83) {
        OnDeath();
    }
    if (m_iShielding != 0) {
        OnShieldButton(1, 0);
    }
    if (a_iState == 0x85) {
        const TFLOAT fSpeed = 7.0f;
        m_fHoverTime = 0.25f;
        m_oComponents.m_pMotor->SetGravityScale(fSpeed);
        m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
        m_oComponents.m_pMotor->SetGravityDisabled(1);
        m_oComponents.m_pMotor->SetMovementLocked(1);
    }
    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB) {
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
    }
    if ((a_iState == 15 || a_iState == 16) && m_iHoldingProp == 1) {
        return;
    }
    if (!IsMoveState(a_iState) && !IsJumpState(a_iState) && a_iState != 2 && IsResized()) {
        TBOOL bAllowed = TFALSE;
        if (m_iUnk52C != 0 && ANTCharEntity::CanGrow()) {
            bAllowed = TTRUE;
        }
        if (bAllowed) {
            SetScale(1.0f);
        }
    }
    if (a_iState == 0x86) {
        m_oComponents.m_pMotor->SetGravityScale(1.0f);
        if (g_iRibbonShotCheat != 0) {
            m_pRibbonEffect->StartShot(m_vTranslation, (TINT)GetPhasedOut(), 3.0f);
        } else {
            m_pRibbonEffect->StartShot(m_vTranslation, (TINT)GetPhasedOut(), 1.0f);
        }
        AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 1, 2, 2, 0);
    }
    if (a_iState == 9) {
        m_oComponents.m_pMotor->StopImmediate();
        ANTWorldEntity *pTarget = FindTarget(9, 1);
        // The second test shares the no-target path; the facing test's
        // temporary lives until the end of the if statement, so the call in
        // the else branch gets a new slot.
        TVector4 vDirection;
        if (pTarget != TNULL) {
            vDirection = pTarget->m_vTranslation - GetTranslation();
            vDirection.NormaliseXZ();
        }
        if (pTarget != TNULL && DotXZ(vDirection, GetFacing()) > 0.0f) {
            SetFacingDirection(vDirection);
            m_oComponents.m_pMotor->SetFacing(vDirection);
        } else {
            m_oComponents.m_pMotor->SetFacing(GetFacing());
        }
        m_oComponents.m_pMotor->SetFaceVelocity(0);
        m_oComponents.m_pMotor->SetSlidingDisabled(1);
    }
    ANTCharEntity::SetState(a_iState, a_fTime);
}

TBOOL APlayerEntity::HasEnergy(TINT a_iCost)
{
    TBOOL bResult = 0;
    if (m_iFreeEnergy != 0 || m_iInfiniteEnergy != 0 || g_iInfinitePower != 0 || m_iEnergy >= a_iCost) {
        bResult = 1;
    }
    return bResult;
}

TINT ToggleInfiniteEnergy()
{
    g_iInfinitePower ^= 1;
    return 1;
}

// The entity-search callbacks that APlayerEntity::FindTarget passes to the hash (the
// target finder for each kind of target). Each holds the searching player
// at 4, and answers whether an entity is a valid target. GCC writes their
// inline functions after the static initialiser.
class AInteractableCallback : public AEntityHashCallback {
public:
    AInteractableCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class AOtherPlayerCallback : public AEntityHashCallback {
public:
    AOtherPlayerCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class AWaterCallback : public AEntityHashCallback {
public:
    AWaterCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class AAnyTouchableCallback : public AEntityHashCallback {
public:
    AAnyTouchableCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class AHostileCallback : public AEntityHashCallback {
public:
    AHostileCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class AAttackablePropCallback : public AEntityHashCallback {
public:
    AAttackablePropCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class AWeaponTargetCallback : public AEntityHashCallback {
public:
    AWeaponTargetCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

#include "game/ASnapToCallback.h"
#include "game/AEnemyInRangeCallbackPlayer.h"

// The inline callback functions.
inline TBOOL AInteractableCallback::Accept(ANTWorldEntity *a_pEntity)
{
    if (m_pPlayer == a_pEntity) {
        return 0;
    }
    TClass *pClass = &AAbilityPod::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass)) {
        TBOOL bResult = 0;
        AAbilityPod *pPod = static_cast<AAbilityPod *>(a_pEntity);
        if (pPod->IsForAnyPlayer() == 1 || m_pPlayer->m_iPlayerIndex == pPod->m_iAbilityOwner) {
            bResult = 1;
        }
        return bResult;
    }
    return a_pEntity->CanInteract();
}

inline TBOOL AOtherPlayerCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer == a_pEntity) {
        bResult = 0;
    } else {
        bResult = a_pEntity->IsPlayer();
    }
    return bResult;
}

inline TBOOL AWaterCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        TClass *pClass = &APropWater::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pClass)) {
            APropWater *pWater = static_cast<APropWater *>(a_pEntity);
            bResult = 0;
            if (pWater->m_iHasWater != 0) {
                bResult = pWater->m_iFrozen == 0;
            }
        } else {
            bResult = 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL AAnyTouchableCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->CanInteract() != 0 || a_pEntity->IsA(&APropInteractable::ms_oClass) ||
            a_pEntity->IsPlayer() != 0 || a_pEntity->IsHostile() != 0 || a_pEntity->IsWater() != 0 ||
            a_pEntity->IsA(&APropDoor::ms_oClass)) {
            bResult = 1;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL AHostileCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    TClass *pPlayer = &APlayerEntity::ms_oClass;
    if (m_pPlayer->GetClass()->IsA(pPlayer) && m_pPlayer->m_pPossessedCharacter == a_pEntity) {
        return 0;
    }
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->IsHostile() != 0) {
            bResult = a_pEntity->IsDead() == 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL AAttackablePropCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->IsAttackableProp() != 0) {
            bResult = a_pEntity->IsDead() == 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL AWeaponTargetCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->IsHostile() != 0 || a_pEntity->IsAttackableProp() != 0 || a_pEntity->CanInteract() != 0) {
            bResult = 1;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL ASnapToCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (a_pEntity == m_pPlayer) {
        bResult = 0;
    } else {
        TClass *pClass = &APropSnapTo::ms_oClass;
        bResult = a_pEntity->GetClass()->IsA(pClass);
    }
    return bResult;
}

// The enemies the player's search ability may pick (kind 7 of the target
// finder): in range, alive and not a boss, or a jellyfish harvester that
// is open.
inline TBOOL AEnemyInRangeCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TFLOAT fZ = m_pPlayer->m_vTranslation.z - a_pEntity->m_vTranslation.z;
    TFLOAT fX = m_pPlayer->m_vTranslation.x - a_pEntity->m_vTranslation.x;
    TFLOAT fDistance = sqrtf(fX * fX + fZ * fZ) - a_pEntity->m_fEntityRadius;
    if (AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkRange < fDistance || m_pPlayer == a_pEntity) {
        return 0;
    }
    TClass *pEnemy = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pEnemy)) {
        ANTWorldEntity &rEntity = *a_pEntity;
        AEnemy *pAsEnemy = static_cast<AEnemy *>(&rEntity);
        if (pAsEnemy->IsDead() != 0)
            return 0;
        TClass *pBoss = &AEnemyBoss::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pBoss)) {
            TClass *pHarvester = &AJellyFishHarvester::ms_oClass;
            if (a_pEntity->GetClass()->IsA(pHarvester))
                return !a_pEntity->IsResizing();
        } else {
            if (pAsEnemy->IsKnockedDown())
                return 1;
            return 0;
        }
    } else {
        return a_pEntity->CanBeShrunk();
    }
    return 0;
}

// The target finder: kind 0 is the nearest object to use, 6 the nearest
// grabbable one, 3 anything the player can touch, 5 and 10 a pickup (5
// prefers the one the player faces), 1 a switch, 7 an enemy, 8 water, 9
// a snap point. a_iMode goes on to slot 173, which scores each candidate.
ANTWorldEntity *APlayerEntity::FindTarget(TINT a_iKind, TINT a_iMode)
{
    TFLOAT fRadius = 2.0f;
    TINT iFlag = 0;
    if (IsResized() != 0) {
        TINT iReady = 0;
        if (m_iUnk52C != 0 && CanGrow() != 0) {
            iReady = 1;
        }
        if (iReady != 0) {
            SetScale(1.0f);
        }
    }
    TUINT32 uiCount = 0;
    AEntityHashResult *pFound = TNULL;
    if (a_iKind == 0) {
        AInteractableCallback oCallback(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 6) {
        AOtherPlayerCallback oCallback(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 3) {
        AAnyTouchableCallback oCallback(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 5) {
        TFLOAT fUnused = 0.0f;
        TFLOAT fReach = 0.0f;
        m_oComponents.m_pBehaviour->GetAttackRange(&fUnused, &fReach);
        fRadius = fReach;
        AHostileCallback oFirst(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oFirst, 0, 0x1F4, 0);
        if (uiCount != 0) {
            ATargetQuery oQuery = { 0.5f, fRadius };
            for (TUINT32 i = 0; i < uiCount; i++) {
                ConsiderTarget(pFound[i].m_pEntity, &oQuery, a_iMode, 0);
            }
            if (oQuery.m_pBest != TNULL) {
                return oQuery.m_pBest;
            }
        }
        if (m_iWeapon == 0 && m_iPlayerIndex == 1) {
            fRadius = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fTimmyTarget;
        }
        AAttackablePropCallback oSecond(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oSecond, 0, 0x1F4, 0);
    }
    if (a_iKind == 10) {
        TFLOAT fUnused = 0.0f;
        TFLOAT fReach = 0.0f;
        m_oComponents.m_pBehaviour->GetAttackRange(&fUnused, &fReach);
        fRadius = fReach;
        AAttackablePropCallback oFirst(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oFirst, 0, 0x1F4, 0);
        if (uiCount != 0) {
            ATargetQuery oQuery = { 0.5f, fRadius };
            for (TUINT32 i = 0; i < uiCount; i++) {
                ConsiderTarget(pFound[i].m_pEntity, &oQuery, a_iMode, 0);
            }
            if (oQuery.m_pBest != TNULL) {
                return oQuery.m_pBest;
            }
        }
        AHostileCallback oSecond(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oSecond, 0, 0x1F4, 0);
    }
    if (a_iKind == 1) {
        AWeaponTargetCallback oCallback(this);
        TFLOAT fUnused = 0.0f;
        TFLOAT fReach = 0.0f;
        m_oComponents.m_pBehaviour->GetAttackRange(&fUnused, &fReach);
        fRadius = fReach;
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 7) {
        AEnemyInRangeCallback oCallback(this);
        AWeaponTuning *pTuning = AGameplayData::ms_pSingleton->m_pWeapons;
        iFlag = 1;
        fRadius = pTuning->m_fShrinkRange + pTuning->m_fShrinkRangeExtra;
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 8) {
        AWaterCallback oCallback(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 9) {
        fRadius = 20.0f;
        ASnapToCallback oCallback(this);
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    if (uiCount != 0) {
        ATargetQuery oQuery = { 0.5f, fRadius };
        if (uiCount > 1) {
            TUnk7F076240List oResults(&g_oGlobalAllocator, uiCount, 0);
            PushRefs((ASortedRef *)pFound, uiCount, &oResults);
            for (TINT i = 0; i < oResults.Size(); i++)
                ConsiderTarget((ANTWorldEntity *)oResults.At(i)->m_pObject, &oQuery, a_iMode, iFlag);
        } else {
            ConsiderTarget(pFound[0].m_pEntity, &oQuery, a_iMode, iFlag);
        }
        return oQuery.m_pBest;
    }
    return TNULL;
}

// Slot 33: an entity (a pickup, an enemy...) tells the player what it did
// to it. a_pUnk is the other entity's TObject part.
void APlayerEntity::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_oComponents.m_pActorComponent->m_iEnabled == 1) {
        return;
    }
    TObject &rObject = *static_cast<TObject *>(a_pUnk);
    switch (a_iUnk) {
    case 4:
    case 0x6F:
        return;
    case 0x68:
        if (m_iHoldingProp == 1) {
            APropBomb *pBomb = m_pHeldProp;
            ReleaseBomb(0);
            SetWeaponVisible(1);
            pBomb->HandleMessage(a_pUnk, 0x68, a_pOut);
            PlayStateAnimation(2);
        }
        break;
    case 5:
        Shrink(1);
        return;
    case 0x65:
        Shrink(0);
        return;
    case 0x84:
        Respawn(&static_cast<ANTWorldEntity &>(rObject));
        break;
    case 0x79: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        AddLife(pPickup->GetAmount());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_iPlayerIndex) {
                APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
                if (pPlayer->IsDead() == 0) {
                    pPlayer->AddLife(5);
                }
            }
        }
        APowerupEffectManager::ms_pSingleton->StartEffect(4, this);
        break;
    }
    case 0x77: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        AddLife(pPickup->GetAmount());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_iPlayerIndex) {
                APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
                if (pPlayer->IsDead() == 0) {
                    pPlayer->AddLife(0x19);
                }
            }
        }
        APowerupEffectManager::ms_pSingleton->StartEffect(0xA, this);
        break;
    }
    case 0x7A: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        AddEnergy(pPickup->GetAmount());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_iPlayerIndex) {
                APlayerManager::ms_pSingleton->GetPlayer(i)->AddEnergy(5);
            }
        }
        APowerupEffectManager::ms_pSingleton->StartEffect(6, this);
        break;
    }
    case 0x78: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        AddEnergy(pPickup->GetAmount());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_iPlayerIndex) {
                APlayerManager::ms_pSingleton->GetPlayer(i)->AddEnergy(0x19);
            }
        }
        APowerupEffectManager::ms_pSingleton->StartEffect(0xB, this);
        break;
    }
    case 0x7C:
    case 0x7D:
    case 0x7E: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        ATokenManager *pCounters = ATokenManager::ms_pSingleton;
        ATaggedText *pText = &m_oMessage;
        TINT iPlayer = m_iCharacterId;
        pCounters->AddTokens(iPlayer, pPickup->GetAmount());
        {
            PPropertyValue oValue(ATokenManager::ms_pSingleton->GetTokens(m_iCharacterId));
            pText->FormatTagsValue(0x40, 0x5D, oValue);
        }
        m_pPlayerMarker->SetMarkerText(pText->m_wszText);
        m_pPlayerMarker->FlashText();
        break;
    }
    case 0x82: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        ALivesManager *pLives = ALivesManager::ms_pSingleton;
        pLives->AddLives(pPickup->GetAmount());
        AExplosionEffect *pEffect;
        {
            AExplosionManager *pEffects = AExplosionManager::ms_pSingleton;
            TVector4 vPosition = GetCentre();
            TString8 strEmpty("");
            TString8 strEffect("fx_lifepickupeffect");
            TVector4 vColour(0.52f, 0.96f, 0.0f, 1.0f);
            pEffect = pEffects->StartExplosion(vPosition, *(const TPString8 *)TNULL, *(const TPString8 *)TNULL,
                                            strEmpty, strEffect, -1, vColour, 0, 0.6f);
        }
        if (pEffect != TNULL) {
            pEffect->SetFollowed(this);
        }
        break;
    }
    case 0x80:
        SetInvulnerable(1);
        APowerupEffectManager::ms_pSingleton->StartEffect(8, this);
        if (m_iPowerupEffect != 0) {
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
            m_iPowerupEffect = 0;
        }
        m_iPowerupEffect = (TINT)APowerupEffectManager::ms_pSingleton->StartEffect(3, this);
        AGlowManagerView::ms_pSingleton->StartRing(this, 3, 0);
        break;
    case 0x7F:
        SetInfiniteEnergy(1);
        AddEnergy(0x64);
        APowerupEffectManager::ms_pSingleton->StartEffect(9, this);
        if (m_iPowerupEffect != 0) {
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
            m_iPowerupEffect = 0;
        }
        m_iPowerupEffect = (TINT)APowerupEffectManager::ms_pSingleton->StartEffect(2, this);
        AGlowManagerView::ms_pSingleton->StartRing(this, 3, 0);
        break;
    case 0x81:
        SetDamageBoost(1);
        APowerupEffectManager::ms_pSingleton->StartEffect(7, this);
        if (m_iPowerupEffect != 0) {
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
            m_iPowerupEffect = 0;
        }
        m_iPowerupEffect = (TINT)APowerupEffectManager::ms_pSingleton->StartEffect(1, this);
        AGlowManagerView::ms_pSingleton->StartRing(this, 3, 0);
        break;
    case 0x5D:
        if (m_iHoldingProp == 0 || m_pHeldProp != TNULL) {
            SpawnAndPossess();
        }
        break;
    }
    if (IsPickupEvent(a_iUnk) != 0) {
        AWorldStateView::ms_pSingleton->StartPlayerHudFades(5);
        AWorldStateView::ms_pSingleton->ShowHUD();
    }
    if (IsEnemyAttackEvent(a_iUnk) != 0) {
        if (m_pChains != TNULL) {
            AWalkerChains *pWalker = static_cast<AWalkerChains *>(m_pChains);
            TBOOL bActive = pWalker->m_iChainState != 0;
            if (bActive) {
                pWalker->Break();
            }
            SetChains(0);
        }
    }
    if (m_iPodUseStep == 0 && m_iPullingLever == 0) {
        if (GetState() != 6
            && (m_iInDeathZone == 0 || IsGuarded() == 0
                || (IsEnemyAttackEvent(a_iUnk) == 0 && IsPropAttackEvent(a_iUnk) == 0))) {
            ANTCharEntity::HandleMessage(a_pUnk, a_iUnk, a_pOut);
        }
    }
}

// Slot 138: the player's animation breakpoints.
void APlayerEntity::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;

    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == s_strAPlayerEntityTouchObject.m_oString) {
            if (m_pHeldProp != TNULL) {
                m_iHoldingProp = 1;
                MoveCarriedBomb();
            }
        } else if (pFrame->m_strName == s_strAPlayerEntityReleaseObject.m_oString) {
            if (m_iHoldingProp == 1)
                ReleaseBomb(m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupThrow.m_oString));
        } else if (pFrame->m_strName == s_strAPlayerEntityAllowRotation.m_oString) {
            m_oComponents.m_pMotor->SetFaceVelocity(1);
        } else if (pFrame->m_strName == s_strAPlayerEntityEndJumpAttack.m_oString) {
            m_oComponents.m_pMotor->SetMovementLocked(0);
            m_fHoverTime = 0.0f;
            m_oComponents.m_pMotor->SetGravityDisabled(0);
            SetState(2, -1.0f);
        } else if (pFrame->m_strName == s_strAPlayerEntityActivateLever.m_oString) {
            m_pLever->HandleMessage(static_cast<TObject *>(this), 0x71, TNULL);
            m_pLever = TNULL;
        } else if (pFrame->m_strName == s_strAPlayerEntityJumpButtonTest.m_oString) {
        } else if (pFrame->m_strName == s_strAPlayerEntityShakeCamera.m_oString) {
            ACameraController::ms_pSingleton->AddShake(2, 0.1f, 0.4f);
        }
    }
}

void APlayerEntity::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    AMotorComponentView *pMotor = m_oComponents.m_pMotor;
    switch (GetState()) {
    case 1: {
        AToshiAnimationRef *pAnim;
        if (m_pChains != TNULL) {
            pAnim = FindPlayingAnimation(this, g_strChained);
            if (pAnim == TNULL)
                pAnim = m_pAnimatable->PlayAnimation(g_strChained);
        } else if (m_iHoldingProp == 1) {
            pAnim = FindPlayingAnimation(this, s_strAPlayerEntityPickupRun.m_oString);
            if (pAnim == TNULL)
                pAnim = m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
        } else {
            pAnim = FindPlayingAnimation(this, g_strRunLp);
            if (pAnim == TNULL)
                pAnim = m_pAnimatable->PlayAnimation(g_strRunLp);
        }
        if (pAnim != TNULL) {
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
            pAnim->SetSpeed(TMath::Max(fRatio, g_fMinPlayerRunAnimSpeed));
        }
        break;
    }
    case 0: {
        AToshiAnimationRef *pAnim;
        if (m_pChains != TNULL) {
            pAnim = FindPlayingAnimation(this, g_strChained);
            if (pAnim == TNULL)
                pAnim = m_pAnimatable->PlayAnimation(g_strChained);
        } else if (m_iHoldingProp == 1) {
            pAnim = FindPlayingAnimation(this, s_strAPlayerEntityPickupRun.m_oString);
            if (pAnim == TNULL)
                pAnim = m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
        } else {
            pAnim = FindPlayingAnimation(this, g_strWalkLp);
            if (pAnim == TNULL)
                pAnim = m_pAnimatable->PlayAnimation(g_strWalkLp);
        }
        if (pAnim != TNULL) {
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
            pAnim->SetSpeed(TMath::Max(fRatio, g_fMinPlayerWalkAnimSpeed));
        }
        break;
    }
    case 2:
        if (m_pChains != TNULL) {
            if (!m_pAnimatable->IsPlayingAnimation(g_strChained)) {
                m_pAnimatable->PlayAnimation(g_strChained);
            }
        } else if (m_iHoldingProp == 1) {
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupIdle.m_oString)) {
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupIdle.m_oString);
            }
        } else if (m_pAnimatable->m_oAnimations.GetMainAnimation() == TNULL) {
            m_pAnimatable->PlayAnimation(g_strIdleLp);
        }
        break;
    }
}

// Slot 140: the player's animation ends. a_pBreakpoint is the animated
// object (AJimmy reads it the same way). A knockdown gets up, a death start
// idles and ends the game or the life, the jump attack and pickups finish,
// skids stop, and a lever pull lets the lever go; other names go to
// ANTCharEntity's.
void APlayerEntity::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pEntry = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    AAnimatableObject *pAnim = (AAnimatableObject *)a_pBreakpoint;
    TBOOL bHandled = TFALSE;

    if (pEntry->m_strName == s_strAPlayerEntityKnockdown.m_oString) {
        bHandled = TTRUE;
        pAnim->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
        m_oComponents.m_pMotor->StopImmediate();
    } else if (pEntry->m_strName == s_strAPlayerEntityDeathStart.m_oString) {
        pAnim->PlayAnimation(s_strAPlayerEntityDeathIdle.m_oString);
        if (APlayerManager::ms_pSingleton->AreAllDead()) {
            ANickToonsWorldState *pWorld = (ANickToonsWorldState *)AWorldStateView::ms_pSingleton;
            pWorld->m_iUnk124 = m_iPlayerIndex;
            pWorld->OnAllPlayersDead((TInputDevice *)APlayerManager::ms_pSingleton->m_aiControllers[m_iPlayerIndex]);
        } else if (ALivesManager::ms_pSingleton->IsOut() == 1) {
            ANickToonsWorldState *pWorld = (ANickToonsWorldState *)AWorldStateView::ms_pSingleton;
            pWorld->m_iUnk124 = m_iPlayerIndex;
            pWorld->OnOutOfLives((TInputDevice *)APlayerManager::ms_pSingleton->m_aiControllers[m_iPlayerIndex]);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntityPlayerJumpAttackEnd.m_oString) {
        m_oComponents.m_pMotor->SetMovementLocked(0);
        m_fHoverTime = 0.0f;
        m_oComponents.m_pMotor->SetGravityDisabled(0);
        if (GetState() == 0x86) {
            SetState(2, -1.0f);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntityPickupStart.m_oString) {
        if (m_pHeldProp != TNULL) {
            m_iHoldingProp = 1;
            m_iCarryingBox = 1;
            UpdateCarryBox(1);
        } else {
            m_iHoldingProp = 0;
            SetWeaponVisible(1);
        }
        SetState(2, -1.0f);
        bHandled = TTRUE;
        m_oComponents.m_pMotor->SetMovementLocked(0);
    } else if (pEntry->m_strName == s_strAPlayerEntityPickupThrow.m_oString ||
               pEntry->m_strName == s_strAPlayerEntityPickupEnd.m_oString) {
        SetState(2, -1.0f);
        SetWeaponVisible(1);
        if (m_iHoldingProp == 1) {
            ReleaseBomb(pEntry->m_strName == s_strAPlayerEntityPickupThrow.m_oString);
        }
        bHandled = TTRUE;
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        m_oComponents.m_pMotor->SetSlidingDisabled(0);
    } else if (pEntry->m_strName == s_strAPlayerEntitySkid.m_oString) {
        if (GetState() == 0xF) {
            m_oComponents.m_pMotor->StopImmediate();
            SetState(2, -1.0f);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntitySkidTurn.m_oString) {
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        if (GetState() == 0x10) {
            SetState(1, -1.0f);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntityLeverPull.m_oString) {
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        SetWeaponVisible(1);
        m_pLever = TNULL;
        bHandled = TTRUE;
    } else if (pEntry->m_strName == g_strChainedStruggle) {
        SetState(2, -1.0f);
    }

    if (!bHandled) {
        ANTCharEntity::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

// Slot 68: stops the player's motor and drops the carried prop.
void APlayerEntity::StopActions(TINT, TINT, TINT)
{
    m_fHoverTime = 0.0f;
    m_oComponents.m_pMotor->SetGravityScale(1.0f);
    m_oComponents.m_pMotor->SetMovementLocked(0);
    m_oComponents.m_pMotor->SetGravityDisabled(0);
    m_oComponents.m_pMotor->SetSlidingDisabled(0);
    StopAttack();
    if (m_pHeldProp != TNULL && m_iHoldingProp == 0) {
        TBOOL bPickup = m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupStart.m_oString);
        if (!bPickup) {
            m_pHeldProp->OnReleased();
            m_pHeldProp->SetHeldLook(0);
            m_pHeldProp->m_pCollision->m_iFlags = ADefaultCollisionFlags::ms_iFlags;
            m_pHeldProp = TNULL;
            SetWeaponVisible(1);
        }
    }
}

// Holds the walker's chains that caught this player; TNULL lets it go.
void APlayerEntity::SetChains(AWalkerChains *a_pChains)
{
    StopAttack();
    m_pChains = a_pChains;
    if (a_pChains == TNULL) {
        m_pAnimatable->StopAnimation(g_strChained);
        m_pAnimatable->StopAnimation(g_strChainedStruggle);
        m_oComponents.GetMotor()->SetMovementLocked(0);
    }
}

// The respawn: full health, the restart animation and the life pick-up
// effect.
void APlayerEntity::Respawn(ANTWorldEntity *a_pSender)
{
    if (m_pPlayerDizzyStars->m_iShown == 1)
        m_pPlayerDizzyStars->Stop();
    TINT iHealth = m_iMaxHealth * AGameplayData::ms_pSingleton->m_pGeneral->m_fRespawnHealth;
    AddLife(iHealth - (m_iHealth + m_iPendingLife));
    AWorldStateView::ms_pSingleton->StartPlayerHudFades(5);
    AWorldStateView::ms_pSingleton->ShowHUD();
    m_pAnimatable->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
    AExplosionEffect *pEffect;
    {
        AExplosionManager *pEffects = AExplosionManager::ms_pSingleton;
        TVector4 vPosition = GetCentre();
        TString8 strEmpty("");
        TString8 strEffect("fx_lifepickupeffect");
        TVector4 vColour(0.52f, 0.96f, 0.0f, 1.0f);
        pEffect = pEffects->StartExplosion(vPosition, *(const TPString8 *)TNULL, *(const TPString8 *)TNULL,
                                        strEmpty, strEffect, -1, vColour, 0, 0.6f);
    }
    ASoundManager::ms_pSingleton->PlayCue(0xD);
    if (pEffect != TNULL) {
        pEffect->SetFollowed(this);
    }
    DropTokens(a_pSender);
    m_iWaitingToRespawn = 0;
    m_fRespawnTime = 0.0f;
}

// The tokens a_pSender's player loses when it knocks this one out: they
// drop around this player.
void APlayerEntity::DropTokens(ANTWorldEntity *a_pSender)
{
    if (a_pSender == TNULL)
        return;
    TINT iTokens = ATokenManager::ms_pSingleton->GetTokens(static_cast<APlayerEntity *>(a_pSender)->m_iCharacterId);
    APickupTuning *pTokens = AGameplayData::ms_pSingleton->m_pPickups;
    TINT iMin;
    TINT iMax = (TINT)pTokens->m_iMaxDroppedTokens;
    if (iTokens < iMax) {
        iMin = iTokens / 2;
        iMax = iTokens;
    } else {
        iMin = pTokens->m_iMinDroppedTokens;
    }
    iTokens = GetRandomInt(iMin, iMax);
    ATokenManager::ms_pSingleton->RemoveTokens(static_cast<APlayerEntity *>(a_pSender)->m_iCharacterId, iTokens);
    TVector4 vOffset;
    for (TINT i = 0; i < iTokens; i++) {
        ANTWorldEntity *pToken = ANTEntityManager::ms_pSingleton->CreateEntity(&APickupNickToken::ms_oClass);
        pToken->SetMatrix(GetTransform());
        pToken->SetPosition(GetTranslation() + TVector4::VEC_NEGY);
        vOffset = GetRandomThrowVelocity(2, 7.0f, 7.0f, 4);
        static_cast<APickupSolid *>(pToken)->Throw(static_cast<ANTWorldEntity *>(this), vOffset);
        static_cast<APickupSolid *>(pToken)->StartBlink();
    }
}

// Slot 177: in a jump (states 0x14 and 0x16) with the vertical speed between -5 and 3.5.
TBOOL APlayerEntity::CanJumpAttack()
{
    if (m_iShielding == 0 && IsAttacking() == 0 && m_pHeldProp == TNULL && m_iPodUseStep == 0 && m_iCharging == 0 &&
        m_oComponents.GetMotor()->CanJump() != 0 &&
        (m_oComponents.GetMotor()->GetJumpOverride().MagnitudeSq() > 0.0f ||
         (GetState() != 0x14 && GetState() != 0x16)))
        return TTRUE;
    return TFALSE;
}

// Slot 46.
void APlayerEntity::OnDeath()
{
    if (m_pPlayerDizzyStars->m_iShown == 0)
        m_pPlayerDizzyStars->Start();
    if (m_pChains != TNULL) {
        static_cast<AWalkerChains *>(m_pChains)->Break();
        m_pChains = TNULL;
    }
    if (m_iHoldingProp == 1) {
        APropBomb *pBomb = m_pHeldProp;
        ReleaseBomb(0);
        TVector4 vPosition = GetCentre();
        vPosition.y -= GetHalfSize()->y + pBomb->GetHalfSize()->y + g_fDropBombLift;
        pBomb->SetPosition(vPosition);
        SetWeaponVisible(1);
    }
    ALivesManager::ms_pSingleton->RemoveLives(1);
    PlaySpecialSound();
}

// Slot 151.
void APlayerEntity::OnCommandButton(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        m_iCommandHeld = 1;
        m_fCommandHoldTime = 0.0f;
    } else if (m_iCommandHeld != 0) {
        m_iCommandHeld = 0;
        if (m_fCommandHoldTime <= g_fCommandTapTime) {
            CommandTeam();
        } else {
            m_iUnk39C = 0;
        }
    }
}

// Slot 152.
void SwitchToPlayerImpl(APlayerEntity *a_pPlayer, TINT a_iPlayer)
{
    if (a_iPlayer != a_pPlayer->m_iPlayerIndex && a_iPlayer != 5) {
        if (APlayerManager::ms_pSingleton->GetPlayer(a_iPlayer)->IsDead() != 1) {
            a_pPlayer->m_iChosenPlayer = a_iPlayer;
            if (APlayerManager::ms_pSingleton->HasChosen(a_iPlayer, a_pPlayer->m_iPlayerIndex) != 0) {
                APlayerManager::ms_pSingleton->SetSwapChoice(a_iPlayer, a_pPlayer->m_iPlayerIndex);
            }
        }
    }
}

// Slot 166 helper.
void APlayerEntity::ResetCommandButton()
{
    m_iChosenPlayer = 5;
    m_iCommandHeld = 0;
    m_fCommandHoldTime = 0.0f;
    FindComponent<APlayerInputComponent>()->m_iCommandHeld = 0;
}

// Slot 166.
void APlayerEntity::CommandTeam()
{
    AGroundHit oHit;
    if (m_oComponents.GetMotor()->FindGroundContact(0.2f, &oHit) && oHit.m_pHit != TNULL &&
        (oHit.m_pHit->m_iOwnerKind == 1 || oHit.m_pHit->m_iOwnerKind == 2) &&
        oHit.m_pHit->m_pOwner->IsExactly(&APropSeesaw::ms_oClass)) {
        CommandUseSeesaw(SeesawOf(oHit.m_pHit->m_pOwner));
    } else if (m_pAttackTarget != TNULL && m_pAttackTarget->IsHostile()) {
        CommandAttackTarget();
    } else {
        CommandFollow();
    }
}

// Tells the behaviour of each target in m_pUnk51C about the entity at 0x16C.
void APlayerEntity::CommandAttackTarget()
{
    TINT iCount = m_pFollowPositions->GetNumFollowers();
    for (TINT i = 0; i < iCount; i++) {
        AFollowPosition *pEntries = m_pFollowPositions->m_aEntries;
        pEntries[i].m_pTarget->m_oComponents.m_pBehaviour->OnAttackCommand((TINT)this, m_pAttackTarget);
    }
}

// Offers a_pSeesaw to the behaviour of each player not under AI until one takes it.
void APlayerEntity::CommandUseSeesaw(APropSeesaw *a_pSeesaw)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = pPlayers->GetPlayer(i);
        if (!pPlayer->IsPlayerControlled() && pPlayer->m_oComponents.m_pBehaviour->OnSeesawCommand(this, a_pSeesaw))
            return;
    }
}

void APlayerEntity::CommandFollow()
{
    APlayerEntity **ppPlayer = APlayerManager::ms_pSingleton->m_apPlayers.GetArray();
    for (TINT i = 4; i != 0; i--) {
        APlayerEntity *pPlayer = *ppPlayer++;
        if (pPlayer->IsPlayerControlled() == 0) {
            pPlayer->m_oComponents.m_pBehaviour->OnFollowCommand(this);
        }
    }
}

// Slot 176.
void APlayerEntity::StopAttack()
{
    m_fChargeTime = 0.0f;
    m_iCharging = 0;
    m_iAttackState = 0;
    m_iChargeAnimation = 0;
}

TBOOL APlayerEntity::CanAirAttack()
{
    if (GetState() == 0x14 || GetState() == 0x16) {
        TVector4 vVelocity;
        m_oComponents.m_pMotor->GetVelocity(vVelocity);
        if (vVelocity.y >= -5.0f && vVelocity.y <= 3.5f)
            return TTRUE;
    }
    return TFALSE;
}

// Slot 178.
void APlayerEntity::StartJumpAttack()
{
    if (GetState() == 0x8E) {
        SetState(0x90, -1.0f);
    } else {
        SetState(0x85, -1.0f);
    }
}

// Slot 122.
void APlayerEntity::AddLife(TINT a_iUnk)
{
    if (!g_cvGodMode.GetBool()) {
        ANTCharEntity::AddLife(a_iUnk);
    }
}

void APlayerEntity::ResetPlayerState()
{
    ResetComponents();
    SetState(2, -1.0f);
    m_oComponents.m_pMotor->StopImmediate();
    m_iCharging = 0;
    m_fChargeTime = 0.0f;
    m_iChargeAnimation = 0;
    m_iShieldQueued = 0;
    if (m_iPodUseStep != 0) {
        EndWalkTo();
        if (m_iPodUseStep == 4) {
            m_pAbilityPod->SetPodState(1);
        }
        m_iPodUseStep = 0;
        m_pAbilityPod = TNULL;
    }
}

TINT APlayerEntity::IsInsideObstacle()
{
    ANTWorldEntity *pEntity = FindTarget(3, 1);
    if (pEntity != TNULL) {
        ACollisionObject *pObject = pEntity->m_pCollision;
        if (pObject != TNULL) {
            const TVector4 &rPosition = m_vTranslation;
            TVector4 *pHalf = GetHalfSize();
            TBOOL bHit;
            if (pObject->m_pList != TNULL)
                bHit = TestBox(pObject->m_pList, rPosition, pHalf, 0xFF, TNULL);
            else
                bHit = TMath::AABBVsAABB(rPosition, *pHalf, pObject->m_vCentre, pObject->m_vHalfSize, TNULL);
            if (bHit == TTRUE && pObject->HasCollisionFlags(ADefaultCollisionFlags::ms_iFlags | 0x188))
                return 1;
        }
    }
    return 0;
}

// Hands the player to its AI (a_iOn 1: the schedule, behaviour and navigator
// start and the player schedule gets task 7) or takes it back (they stop, the
// hand effect hides and the restart animation plays). APropStamper uses it
// while it carries a player.
void APlayerEntity::SetAIControlled(TINT a_iOn)
{
    if (a_iOn == 1) {
        FindComponent<AAISchedule>()->SetEnabled(1);
        FindComponent<AAIBehaviour>()->SetEnabled(1);
        FindComponent<AAINavigator>()->SetEnabled(1);
        ResetComponents();
        FindComponent<APlayerSchedule>()->StartSchedule(7);
    } else {
        FindComponent<AAISchedule>()->SetEnabled(0);
        FindComponent<AAIBehaviour>()->SetEnabled(0);
        FindComponent<AAINavigator>()->SetEnabled(0);
        if (m_pPlayerDizzyStars->m_iShown == 1) {
            m_pPlayerDizzyStars->Stop();
        }
        m_pAnimatable->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
    }
}

// Slot 154.
TINT APlayerEntity::IsStunEffectOn()
{
    return m_pPlayerDizzyStars->m_iShown;
}

// Slot 124.
TFLOAT APlayerEntity::Unk7F0804E0()
{
    switch (m_iPlayerIndex) {
    case 3:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fDanny1;
    case 0:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fJimmy1;
    case 1:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fTimmy1;
    case 2:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fBob1;
    }
    return 0.001f;
}

// Slot 125.
TFLOAT APlayerEntity::Unk7F0804EC()
{
    switch (m_iPlayerIndex) {
    case 3:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fDanny2;
    case 0:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fJimmy2;
    case 1:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fTimmy2;
    case 2:
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fBob2;
    }
    return 0.001f;
}

// Slot 155.
TBOOL APlayerEntity::CanSwitchWeapon()
{
    TBOOL bAttacking = TFALSE;
    TBOOL bPulling = m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityLeverPull.m_oString);
    if (m_iAttackState == 1 || m_iAttackState == 2 || GetState() == 0x84)
        bAttacking = TTRUE;
    TBOOL bUnk44C = TFALSE;
    if (m_pPossessedCharacter != TNULL && m_iPossessionLocked != 0)
        bUnk44C = TTRUE;
    TBOOL bState83 = GetState() == 0x83;
    TBOOL bState12 = GetState() == 0x12;
    TBOOL bCarrying = m_pHeldProp != TNULL;
    return !bAttacking && !bPulling && !bCarrying && !bState83 && !bUnk44C && !bState12;
}

// Slot 156.
void APlayerEntity::OnJumpPressed()
{
    m_iJumped = 0;
    TBOOL bResult = CanJumpAttack();
    if (bResult == 1) {
        m_iJumped = bResult;
        m_fQueuedJumpTime = 0.0f;
        m_oComponents.m_pMotor->Jump(0);
    } else {
        m_fQueuedJumpTime = 0.25f;
    }
}

// Slot 157: a_iUnk 0 sets 0x2B0 when the player falls fast enough with 0x4E4 set; otherwise clears it.
void APlayerEntity::OnJumpButton(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        if (m_iJumpCut == 0 && g_iCutJumpOnRelease == 1) {
            TFLOAT fSpeed = 0.25f;
            TVector4 vVelocity;
            m_oComponents.m_pMotor->GetVelocity(vVelocity);
            if (vVelocity.y < -fSpeed && m_iJumped == 1)
                m_iJumpCut = 1;
        }
    } else {
        m_iJumpCut = 0;
    }
}

// Slot 179.
TBOOL APlayerEntity::ShouldPlayIdleAnimation()
{
    return ARandom::ms_pSingleton->m_oRandom.GetInt(AGameplayData::ms_pSingleton->m_pIdle->m_iOneIn) == 1;
}

// Slot 180.
TFLOAT APlayerEntity::GetIdleDelay()
{
    AIdleTuning *pRange = AGameplayData::ms_pSingleton->m_pIdle;
    return ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pRange->m_fMinDelay, pRange->m_fMaxDelay);
}

// Slot 181.
void APlayerEntity::OnIdleAnimation()
{
    if (m_iIdleCue != -1) {
        TBOOL bCreated = 1;
        if (ASoundManager::ms_pSingleton == TNULL) {
            bCreated = 0;
        }
        if (bCreated == 1) {
            ASoundManager::ms_pSingleton->IsCueActive(m_iVoice);
        }
    }
}

// Slot 182.
TBOOL APlayerEntity::ShouldSayOutOfEnergy()
{
    TFLOAT fChance = *(TFLOAT *)AVoiceData::ms_pSingleton->m_pPlayers;
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
}

// Slot 183.
TBOOL APlayerEntity::RollVoiceChance()
{
    TFLOAT fChance = AVoiceData::ms_pSingleton->m_pPlayers->m_fMinIdleDelay;
    TFLOAT fValue = fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat();
    if (fValue >= 1.0f) {
        return 0;
    }
    if (m_iLowHealthVoiceReady != 0) {
        return 1;
    }
    return 0;
}

// Slot 184.
TBOOL APlayerEntity::RollQueuedVoiceChance()
{
    TFLOAT fChance = AVoiceData::ms_pSingleton->m_pPlayers->m_fMaxIdleDelay;
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
}

// Slot 185.
void APlayerEntity::SayOutOfEnergy()
{
    if (ShouldSayOutOfEnergy() == 1 && m_iOutOfEnergyCue != -1) {
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
        if (pSounds->IsCueActive(m_iVoice) == 0) {
            m_iVoice = ASoundManager::ms_pSingleton->PlayCue3D(m_iOutOfEnergyCue, m_vTranslation.AsVector3(), -1.0f);
            pSounds->SetCueCallback(m_iVoice, 1, VoiceEndedCallback, this);
        }
    }
}

// Slot 186.
void APlayerEntity::PlayVoiceCue()
{
    if (RollVoiceChance() == 1 && m_iVoiceCue != -1) {
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
        if (pSounds->IsCueActive(m_iVoice) == 0) {
            m_iVoice = pSounds->PlayCue3D(m_iVoiceCue, m_vTranslation.AsVector3(), -1.0f);
            pSounds->SetCueCallback(m_iVoice, 1, VoiceEndedCallback, this);
        }
        m_iLowHealthVoiceReady = 0;
    }
}

// Slot 187.
void APlayerEntity::QueueVoice(TINT a_iUnk, TFLOAT a_fUnk)
{
    if (RollQueuedVoiceChance() == 1 && a_iUnk != -1) {
        m_iQueuedVoice = a_iUnk;
        m_fQueuedVoiceTime = a_fUnk;
    }
}

void APlayerEntity::ClearQueuedVoice()
{
    m_iQueuedVoice = -1;
    m_fQueuedVoiceTime = 0.0f;
}

void APlayerEntity::ClearVoice()
{
    m_iVoice = -1;
}

void APlayerEntity::VoiceEndedCallback(void *, TINT a_iSound, void *a_pPlayer)
{
    if (((APlayerEntity *)a_pPlayer)->m_iVoice == a_iSound && a_pPlayer != TNULL) {
        ((APlayerEntity *)a_pPlayer)->ClearVoice();
    }
}

// Slot 189: walks the player to *a_pPosition under AI control (the input
// component off, the navigator woken), turning to *a_pDirection at the end
// (slot 190); slot 191 at once if the path is already done.
void APlayerEntity::WalkTo(const TVector4 *a_pPosition, const TVector4 *a_pDirection)
{
    if (a_pDirection != TNULL) {
        m_vTurnDirection = *a_pDirection;
    } else {
        m_vTurnDirection.w = -1.0f;
    }
    m_iWalkFinished = 0;
    m_iWalkReached = 0;
    ResetComponents();
    FindComponent<AGndMotorComponent>()->SetIgnoresPlayerSpeed(1);
    FindComponent<APlayerInputComponent>()->SetEnabled(0);
    if (m_oComponents.GetNavigator()->m_iEnabled == 0) {
        m_oComponents.GetNavigator()->SetEnabled(1);
        m_oComponents.GetNavigator()->Tick(1.0f);
    }
    if (m_oComponents.GetNavigator()->BuildPath(*a_pPosition, TNULL, 0.01f, TNULL) == 1) {
        EndWalkTo();
        m_iWalkReached = 0;
    } else {
        SetState(1, -1.0f);
    }
}

// Slot 190: once the navigator has finished (state 2), turns the player to
// the direction at 0x3F0 through the motor (more than 0.1 off), or sets the
// ground motor's facing and calls slot 191; a failed path calls slot 191.
void APlayerEntity::UpdateWalkTo(TFLOAT a_fDeltaTime)
{
    m_fWalkTime += a_fDeltaTime;
    if (m_oComponents.m_pNavigator->GetStateUnk18() == 2) {
        if (FindComponent<AAINavigator>()->GetResult() == AAINavigator::RESULT_Reached) {
            SetState(2, -1.0f);
            TFLOAT fAngle = 0.0f;
            if (m_vTurnDirection.w != -1.0f) {
                fAngle = TMath_AngleBetweenXZ(GetFacing(), m_vTurnDirection);
            }
            if (fAngle > 0.1f || fAngle < -0.1f) {
                m_oComponents.m_pMotor->SetFacing(m_vTurnDirection);
            } else {
                FindComponent<AGndMotorComponent>()->SetFacing(GetFacing());
                EndWalkTo();
            }
        } else {
            EndWalkTo();
        }
    }
}

// Slot 191: ends a walk started by slot 189 and gives the player back
// control (0x404: the goal was reached).
void APlayerEntity::EndWalkTo()
{
    SetState(2, -1.0f);
    m_iWalkFinished = 1;
    m_iWalkReached = FindComponent<AAINavigator>()->GetResult() == AAINavigator::RESULT_Reached;
    FindComponent<APlayerInputComponent>()->ResetAxes();
    FindComponent<APlayerInputComponent>()->ClearShoulderHeld();
    FindComponent<APlayerInputComponent>()->SetEnabled(1);
    FindComponent<AGndMotorComponent>()->SetFacing(GetFacing());
    FindComponent<AGndMotorComponent>()->SetIgnoresPlayerSpeed(0);
    FindComponent<AAINavigator>()->SetEnabled(0);
}

// Slot 109.
void APlayerEntity::ShowPhased(TINT a_iUnk)
{
    ANTCharEntity::ShowPhased(a_iUnk);
    GetShield()->SetPhase(a_iUnk);
}

// Slot 83.
TBOOL APlayerEntity::SetInvulnerable(TINT a_iUnk)
{
    if (a_iUnk == 1 && m_iInDeathZone == 0) {
        OnShieldButton(1, 1);
        m_pInvulnerability->Raise();
    } else if (a_iUnk == 0 && m_pInvulnerability != TNULL) {
        if (m_pInvulnerability->IsUp() != 0) {
            m_pInvulnerability->Lower();
            if (m_iPowerupEffect != 0) {
                ((APowerupEffect *)m_iPowerupEffect)->Stop();
                m_iPowerupEffect = a_iUnk;
            }
        }
    }
    return ANTCharEntity::SetInvulnerable(a_iUnk);
}

void APlayerEntity::ClearCarried()
{
    m_iHoldingProp = 0;
    m_iCarryingBox = 0;
    m_pHeldProp = TNULL;
    SetWeaponVisible(1);
}

// Called every frame by slot 11 while 0x40C is set: the steps of using the
// ability pod at 0x410. 1: when the walk to it ends, take the input away and
// tell the pod (event 0x75); 2: when the pod is ready, walk onto it facing
// the camera; 3: when there, tell the pod again; 4: when the pod is done,
// walk back to 0x420; 5: when there, stop. A failed walk ends it.
void APlayerEntity::UpdatePodUse()
{
    switch (m_iPodUseStep) {
    case 1:
        if (m_iWalkFinished == 1) {
            if (m_iWalkReached == 0) {
                m_iPodUseStep = 0;
                m_pAbilityPod = TNULL;
            } else {
                m_iPodUseStep = 2;
                FindComponent<APlayerInputComponent>()->SetEnabled(0);
                m_pAbilityPod->HandleMessage(static_cast<TObject *>(this), 0x75, TNULL);
            }
        }
        break;
    case 2:
        if (m_pAbilityPod->IsOpen()) {
            TVector4 vCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
            TVector4 vDirection = vCamera - GetTranslation();
            vDirection.NormaliseXZ();
            WalkTo(&m_pAbilityPod->m_vTranslation, &vDirection);
            m_iPodUseStep = 3;
        }
        break;
    case 3:
        if (m_iWalkFinished == 1) {
            if (m_iWalkReached == 0) {
                m_iPodUseStep = 0;
                m_pAbilityPod = TNULL;
            } else {
                m_pAbilityPod->HandleMessage(static_cast<TObject *>(this), 0x75, TNULL);
                m_iPodUseStep = 4;
            }
        }
        break;
    case 4:
        if (m_pAbilityPod->IsLoopDone()) {
            WalkTo(&m_vPodPosition, TNULL);
            m_iPodUseStep = 5;
        }
        break;
    case 5:
        if (m_iWalkFinished == 1) {
            m_iPodUseStep = 0;
        }
        break;
    }
}

// True when the carried bomb has room in front of the player, facing
// *a_pDirection: its box, grown by 0.15/0.3/0.15, placed 0.25 past its depth
// ahead of the player and resting on the ground, hits nothing.
TINT APlayerEntity::CanPlaceBomb(TVector4 *a_pDirection)
{
    if (GetPhasedOut() == (void *)1 && IsInsideObstacle() == 1) {
        return 0;
    }
    TVector4 vBox = *m_pHeldProp->GetHalfSize() + TVector4(0.15f, 0.3f, 0.15f, 1.0f);
    TVector4 vOffset(0.0f, 0.0f, 0.25f, 1.0f);
    vOffset.z += vBox.z;
    TMatrix44 oMatrix;
    oMatrix.LookAtDirection(*a_pDirection, TVector4::VEC_NEGY);
    oMatrix.GetTranslation() = m_vTranslation;
    TMatrix44::TransformVector(vOffset, oMatrix, vOffset);
    vOffset.y -= vBox.y;
    return ACollisionManager2::ms_pSingleton->CollideAABB(vOffset, &vBox, m_pCollision, TNULL, 0, -0xB1, 0x27) == TNULL;
}

void APlayerEntity::ReleaseBomb(TINT a_iUnk)
{
    m_iHoldingProp = 0;
    if (a_iUnk == 1) {
        m_pHeldProp->SetHeldLook(0);
        m_pHeldProp->HandleMessage(static_cast<TObject *>(this), 0x8A, TNULL);
    } else {
        m_pHeldProp->SetHeldLook(0);
        m_pHeldProp->HandleMessage(static_cast<TObject *>(this), 0x89, TNULL);
    }
    m_pHeldProp->m_pCollision->m_iFlags = ADefaultCollisionFlags::ms_iFlags;
    SetHalfSize(m_vHeldOffset);
    UpdateRadius();
    m_pCollision->m_vHalfSize = m_vHeldOffset;
    m_pCollision->m_vCentre = m_vTranslation;
    m_iCarryingBox = 0;
    m_pHeldProp = TNULL;
}

void APlayerEntity::ResetHeldPropLook()
{
    if (m_iHoldingProp == 1) {
        m_pHeldProp->SetHeldLook(0);
        m_pHeldProp->m_pCollision->m_iFlags = 0;
    }
}

AShield *APlayerEntity::GetShield()
{
    return m_pShield;
}

void APlayerEntity::SetShielding(TINT a_iUnk)
{
    m_iShielding = a_iUnk;
    m_oComponents.m_pMotor->SetMovementLocked(a_iUnk);
}

// Slot 160.
TBOOL APlayerEntity::CanSwapPlayer()
{
    if (m_iPodUseStep != 0 || m_iPullingLever != 0 || GetState() == 6 || GetState() == 0x92 || m_pHeldProp != TNULL) {
        return 0;
    }
    return 1;
}

// Slot 21: tests the player's position against a_iCount planes (the original
// reads r4 and r5, which its callers don't set).
// Slot 21: TFALSE when the player's box (its slot 29 position and slot 28
// extents) is wholly behind one of the a_iCount planes.
TBOOL APlayerEntity::IsInFrustum(const TVector4 *a_pPlanes, TINT a_iCount)
{
    TBoundingBox oBox(GetCentre().AsVector3(), GetHalfSize()->AsVector3());
    for (TINT i = 0; i < a_iCount; i++) {
        if (oBox.ClassifyPlane(*(const TPlane *)&a_pPlanes[i]) == -1) {
            return 0;
        }
    }
    return 1;
}

// Slot 20.
void APlayerEntity::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    ANTWorldEntity::UpdateVisibility(a_pUnk, a_iCount);
    if (m_pShield != TNULL) {
        if (m_pShield->IsUp() != 0) {
            m_pShield->PreRenderUpdate();
        }
    }
    if (IsGuarded() != 0) {
        m_pInvulnerability->PreRenderUpdate();
    }
}

// The direction a player aims in: towards the target at 0x16C (its slot 29
// position, the vertical part clipped to 0.0874 of the horizontal distance)
// unless that is more than 45 degrees off the player's facing; otherwise the
// facing, made level and square to the motor's up vector (slot 46).
// The direction a player aims in: towards the target at 0x16C (its slot 29
// position, the height clipped to 0.0874 of the level distance) unless that
// is more than 45 degrees off the player's facing; otherwise the facing,
// made level and square to the motor's up vector (slot 46).
TVector4 APlayerEntity::GetAimDirection(APlayerEntity *a_pPlayer, const TVector4 &a_rcFrom)
{
    TVector4 vResult;
    if (a_pPlayer->m_pAttackTarget != TNULL) {
        TVector4 vDiff = a_pPlayer->m_pAttackTarget->GetCentre() - a_rcFrom;
        TFLOAT fLimit = vDiff.MagnitudeXZ() * 0.0874f;
        vResult = vDiff;
        TMath::Clip(vResult.y, -fLimit, fLimit);
        vResult.Normalise();
    }
    if (a_pPlayer->m_pAttackTarget == TNULL || DotXZ(a_pPlayer->GetFacing(), vResult) < 0.707f) {
        vResult = a_pPlayer->GetFacing();
        vResult.NormaliseXZ();
        vResult.w = 1.0f;
        TVector4 vUp = a_pPlayer->m_oComponents.m_pMotor->GetGroundNormal();
        TVector4 vSide;
        vSide.CrossProduct(vUp, vResult);
        vResult.CrossProduct(vSide, vUp);
        vResult.Normalise();
    }
    return vResult;
}

// Starts a possession of a_pTarget (Danny's overshadow): fails (0) when one
// is already on, the character is busy (slot 45) or refuses the 0x8B message
// (0x2B4 stays 0). Otherwise the player's collision flags are cleared, the
// player's input drives the character's motor, the player's motor and
// behaviour stop, every player's behaviour gets slot 8, and the shield
// flashes scaled by the character's height over the player's.
TINT APlayerEntity::StartPossession(ANTCharEntity *a_pTarget)
{
    m_iPossessionLocked = 0;
    m_fPossessionTime = 0.0f;
    if (m_pPossessedCharacter != TNULL || a_pTarget->IsDead() == 1) {
        return 0;
    }
    a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8B, &m_vTranslation);
    if (a_pTarget->m_iPossessed == 0) {
        return 0;
    }
    SetState(2, -1.0f);
    m_pCollision->m_iFlags = 0;
    m_pPossessedCharacter = a_pTarget;
    m_iCollisionFlags = 0;
    m_oComponents.m_pMotor->SetEnabled(0);
    FindComponent<APlayerInputComponent>()->m_pMotor = m_pPossessedCharacter->m_oComponents.m_pMotor;
    m_pPossessedCharacter->m_oComponents.m_pMotor->ResetComponent();
    m_oComponents.GetBehaviour()->SetEnabled(0);
    m_pAnimatable->KillAllAnimations();
    SetVisible(0);
    m_pPossessedCharacter->m_pCollision->m_iFlags = (g_uiSolidCollisionFlags | 0x100) & ~0x10;
    m_pPossessedCharacter->OnPossessed();
    ResetComponents();
    for (TUINT i = 0; i < 4; i++) {
        APlayerManager::ms_pSingleton->GetPlayer(i)->m_oComponents.m_pBehaviour->ResetComponent();
    }
    m_pPossessedCharacter->StartKnockback1();
    ShowPhased(0);
    if (m_pInvulnerability != TNULL) {
        static_cast<AShieldInvulnerability *>(m_pInvulnerability)->SetShieldScale(m_pPossessedCharacter->GetHalfSize()->y /
                                                                       GetHalfSize()->y);
    }
    SetState(2, -1.0f);
    return 1;
}

// Ends a possession (0x44C): the player's and the character's collision
// flags go back, the player reappears above the character with its own
// input, motor and behaviour, and is thrown forward (3 times the character's
// facing, 5 up); the shield flashes; with 0x454 set the character (an
// AEnemy) gets its slot 146.
void APlayerEntity::EndPossession()
{
    if (m_pPossessedCharacter == TNULL) {
        return;
    }
    m_pCollision->m_iFlags = (g_uiSolidCollisionFlags & ~0x10) | 0x100;
    m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x108;
    TVector4 vPosition = m_pPossessedCharacter->m_vTranslation;
    TVector4 *pExtent = m_pPossessedCharacter->GetHalfSize();
    vPosition.y -= pExtent->y + pExtent->y - g_cvCollisionVerticalPushback.m_fValue;
    SetPosition(vPosition);
    m_pPossessedCharacter->HandleMessage(static_cast<TObject *>(this), 0x8C, &m_vTranslation);
    m_pPossessedCharacter->m_iCollisionFlags = g_uiCharacterCollisionFlags | 0xA;
    FindComponent<APlayerInputComponent>()->m_pMotor = m_oComponents.m_pMotor;
    m_oComponents.m_pMotor->SetEnabled(1);
    m_oComponents.m_pMotor->SetMovementLocked(0);
    m_oComponents.m_pMotor->SetGravityDisabled(0);
    m_oComponents.GetBehaviour()->SetEnabled(1);
    ResetComponents();
    SetVisible(1);
    TVector4 vVelocity = m_pPossessedCharacter->GetFacing() * TVector4(3.0f, 0.0f, 3.0f, 1.0f);
    vVelocity.y = 5.0f;
    ANTCharEntity *pCharacter = m_pPossessedCharacter;
    m_pPossessedCharacter = TNULL;
    SetState(2, -1.0f);
    m_oComponents.m_pMotor->Jump(1);
    m_oComponents.m_pMotor->Push(vVelocity, 0.35f, -15.0f);
    vVelocity.NormaliseXZ();
    m_oComponents.m_pMotor->SetFacing(vVelocity);
    SetWeapon(m_iWeapon);
    if (m_pInvulnerability != TNULL) {
        static_cast<AShieldInvulnerability *>(m_pInvulnerability)->SetShieldScale(1.0f);
    }
    if (m_iPossessionLocked != 0) {
        ANTCharEntity &rCharacter = *pCharacter;
        AEnemy &rEnemy = static_cast<AEnemy &>(rCharacter);
        rEnemy.NotifyRemoved();
    }
}

void APlayerEntity::StartKnockback(TINT a_iUnk, const TVector4 *a_pUnk)
{
    if (CanBeKnockedBack()) {
        switch (ChooseKnockbackState(a_iUnk, 1, a_pUnk)) {
        case 1:
            Rumble(2, 2, 5);
            break;
        case 2:
        case 5:
        case 6:
            Rumble(1, 1, 5);
            break;
        case 3:
        case 8:
        case 9:
            Rumble(0, 0, 5);
            break;
        }
        ANTCharEntity::StartKnockback(a_iUnk, a_pUnk);
    }
}

void APlayerEntity::Rumble(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, a_iUnk1, a_iUnk2, a_iUnk3, 0);
}

// Spawns the enemy of kind 0 at the player when it has none (AEnemyManager::SpawnEnemy
// returns an AEnemy: its ANTCharEntity is at 0x10) and takes control of it.
void APlayerEntity::SpawnAndPossess()
{
    if (m_pPossessedCharacter == TNULL) {
        AEnemy *pEnemy = reinterpret_cast<AEnemy *>(AEnemyManager::ms_pSingleton->SpawnEnemy(
            0, m_vTranslation, g_oIdentityQuat, 0, 0, TNULL, 2, TNULL, 1));
        StartPossession(pEnemy);
        m_iPossessionLocked = 1;
    }
}

// Slot 149 while Danny possesses a character: holding the button for 0.2
// (m_fUnk450 counts up elsewhere) and letting go makes the character use its
// slot 113, or its slot 114 when its slot 115 is below 0. The character must
// stand on the ground (its ground motor's slot 15) and the player must have
// the ability (weapon 1).
void APlayerEntity::UpdatePossessedAttackButton(TINT a_iPressed)
{
    if (m_pPossessedCharacter != TNULL) {
        TBOOL bOnGround = TFALSE;
        if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(1), 1) > 0 &&
            m_pPossessedCharacter->FindComponent<AGndMotorComponent>()->IsOnGround()) {
            bOnGround = TTRUE;
        }
        if (a_iPressed != 0) {
            if (m_fHoldTime < 0.2f || m_iActionHeld == 0) {
                m_pPossessedCharacter->PossessedAttack();
            } else if (m_pPossessedCharacter->GetChargeTime() < 0.0f && bOnGround == TTRUE) {
                m_pPossessedCharacter->PossessedChargeAttack(1);
            } else if (m_fHoldTime < m_pPossessedCharacter->GetChargeTime() && bOnGround == TTRUE) {
                m_pPossessedCharacter->PossessedAttack();
            }
            m_fHoldTime = -1.0f;
        } else {
            m_iActionHeld = a_iPressed;
            m_fHoldTime = 0.0f;
        }
    }
}

// Called every frame by slot 11 while Danny possesses a character (0x44C):
// the held button's charge (0x450) fires the character's slot 114 or 113
// once past 0.2; the possession costs one energy step a second (or lasts
// the tuning time when 0x454 is set) and copies the character's transform
// onto the player; it ends (EndPossession) when the character is busy, the
// time is up, or the player has nothing left to pay with.
void APlayerEntity::UpdatePossession(TFLOAT a_fDeltaTime)
{
    if (m_pPossessedCharacter == TNULL) {
        return;
    }
    if (m_fHoldTime >= 0.0f) {
        TBOOL bOnGround = TFALSE;
        if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(1), 1) > 0 &&
            m_pPossessedCharacter->FindComponent<AGndMotorComponent>()->IsOnGround()) {
            bOnGround = TTRUE;
        }
        m_fHoldTime += a_fDeltaTime;
        if (m_fHoldTime > 0.2f && m_iActionHeld == 0) {
            if (bOnGround) {
                m_pPossessedCharacter->PossessedChargeAttack(0);
            } else {
                m_pPossessedCharacter->PossessedAttack();
            }
            m_iActionHeld = 1;
        }
    }
    if (m_pPossessedCharacter->IsDead() != 0 ||
        (IsA(&g_oDannyClass) && GetEnergy() <= GetPossessionCost() && m_iPossessionLocked == 0)) {
        EndPossession();
        return;
    }
    m_fPossessionTime += a_fDeltaTime;
    if (m_iPossessionLocked != 0) {
        if (m_fPossessionTime >= g_pBossData->m_pTuning->m_fPossessionTime) {
            EndPossession();
            return;
        }
        SetMatrix(m_pPossessedCharacter->GetTransform());
    } else {
        if (m_fPossessionTime >= 1.0f) {
            AddEnergy(-GetPossessionCost());
            m_fPossessionTime = 0.0f;
        }
        SetMatrix(m_pPossessedCharacter->GetTransform());
    }
}

TINT APlayerEntity::GetPossessionCost()
{
    return AWeaponManager::ms_pSingleton->GetEnergyCost(1, 1);
}

TBOOL APlayerEntity::SetPossessedState(TINT a_iState, TFLOAT a_fTime)
{
    if (m_pPossessedCharacter != TNULL) {
        switch (a_iState) {
        case 15:
        case 16:
        case 20:
            break;
        default:
            m_pPossessedCharacter->SetState(a_iState, a_fTime);
        }
        return 1;
    }
    return 0;
}

void APlayerEntity::AddFollower(ANTCharEntity *a_pTarget)
{
    m_pFollowPositions->Add(a_pTarget);
}

void APlayerEntity::RemoveFollower(ANTWorldEntity *a_pOwner)
{
    m_pFollowPositions->Remove(a_pOwner);
}

TINT APlayerEntity::GetNumFollowers()
{
    return m_pFollowPositions->GetNumFollowers();
}

void *APlayerEntity::GetFollowerPosition(ANTCharEntity *a_pTarget)
{
    return m_pFollowPositions->GetPosition(a_pTarget);
}

// Where an AI-controlled player regroups (into a_rPosition, which starts as
// the player's own position): 0 when the player is visible or a spot was
// found, 1 when no player is visible to lead, 2 when no path node is near
// the leader or none of the g_iRegroupMaxNodes nodes around the leader is on
// camera, reachable and free for the player's box (the cheapest path wins).
TINT APlayerEntity::FindRegroupPosition(TVector4 &a_rPosition)
{
    a_rPosition = m_vTranslation;
    if (!(m_ucEntityBits & 0x10)) {
        APlayerEntity *pLeader = TNULL;
        APlayerEntity **ppPlayer = APlayerManager::ms_pSingleton->m_apPlayers.GetArray();
        for (TINT i = 0; i <= 3; i++, ppPlayer++) {
            if ((*ppPlayer)->m_ucEntityBits & 0x10) {
                pLeader = *ppPlayer;
                break;
            }
        }
        if (pLeader == TNULL) {
            return 1;
        }
        TFLOAT fRange = ACameraController::ms_pSingleton->GetExactViewRadius();
        AAINetwork::ClosestNodes &rNodes =
            AAINetwork::GetSingleton()->GetClosestNodes2(pLeader->m_vTranslation, g_iRegroupMaxNodes, fRange, 0x80);
        AAINetwork::ClosestNodes::Iterator it;
        AAINetwork::ClosestNodes::Iterator itEnd;
        itEnd = rNodes.End();
        TFLOAT fBestCost = g_fMaxFloat;
        AAINode *pBest = TNULL;
        AAINode *pLeaderNode = AAINetwork::GetSingleton()->GetClosestNode(pLeader->m_vTranslation, 20.0f, TNULL, 0);
        if (pLeaderNode == TNULL) {
            return 2;
        }
        AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
        TVector4 vCameraUnk40 = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vCameraPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        T2DynamicVector<AAINode *> oPath(&g_oGlobalAllocator, 0x20, 0x20);
        TINT iStaleFlags = FindComponent<AAIPathFinder>()->m_iMoveMask;
        for (it = rNodes.Begin(); it != itEnd; ++it) {
            AAINode *pNode = it.Value().pNode;
            if (pNode->IsFlagged(0x100) || pNode == pLeaderNode || !pCamera->IsPointInsideFrustum(pNode->m_vPosition)) {
                continue;
            }
            TFLOAT fCost;
            if (!AAINetwork::GetSingleton()->FindPath(pNode, pLeaderNode, &oPath, this, iStaleFlags, 0, &fCost) ||
                fCost >= fBestCost) {
                continue;
            }
            TVector4 vPosition = pNode->m_vPosition;
            vPosition.y -= GetHalfSize()->y;
            if (ACollisionManager2::ms_pSingleton->CollideAABB(vPosition, GetHalfSize(), m_pCollision, TNULL, 2, m_iCollisionFlags,
                                                         0x27) == TNULL) {
                fBestCost = fCost;
                pBest = pNode;
            }
        }
        if (pBest != TNULL) {
            a_rPosition = pBest->m_vPosition;
            return 0;
        }
        return 2;
    }
    return 0;
}

// Slot 140.
TBOOL APlayerEntity::SetWeapon(TINT a_iState)
{
    if (m_iHudElement != 0) {
        ((ACharacterHudElement *)m_iHudElement)->ShowWeaponPicture();
    }
    m_iWeapon = a_iState;
    return 1;
}

TINT APlayerEntity::IsShieldUp()
{
    return GetShield()->IsUp();
}

void APlayerEntity::Shrink(TINT a_iUnk)
{
    if (IsResized() != 0) {
        TINT iReady = 0;
        if (m_iUnk52C != 0 && CanGrow() != 0) {
            iReady = 1;
        }
        if (iReady == 0 && a_iUnk != 0) {
            return;
        }
    }
    if (m_pShield != TNULL && m_pShield->IsUp() == 1)
        return;
    m_fShrunkTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkTime;
    SetScale(AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkScale);
    m_iUnk52C = a_iUnk;
    AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 0, 2, 4, 0);
}

// Sets the player id at 0x314 and refreshes the HUD element at 0x310.
void APlayerEntity::SetCharacterId(TINT a_iId)
{
    m_iCharacterId = a_iId;
    reinterpret_cast<ACharacterHudElement *>(m_iHudElement)->m_pElement->UpdateName();
}

// Slot 161.
void APlayerEntity::DropBomb()
{
    APropBomb *pBomb = m_pHeldProp;
    m_iHoldingProp = 0;
    m_iCarryingBox = 0;
    if (pBomb != TNULL) {
        pBomb->HandleMessage(static_cast<TObject *>(this), 0x89, TNULL);
        SetState(2, -1.0f);
    }
    m_pHeldProp = TNULL;
    m_fActionDelay = 5.0f;
}

TINT AFollowPositions::GetNumFollowers()
{
    return m_iCount;
}

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APlayerEntity_StrippedConstant()
{
    return -1.0f;
}
