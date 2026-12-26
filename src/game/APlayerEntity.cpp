// APlayerEntity: the player character base class (ADanny, ATimmy, ABob, ...
#include "game/ALocaleString.h"
// derive from it). Its constructor is __13APlayerEntityiRC9TPString8.
#include "game/ALocaleString.h"
#pragma implementation "ASnapToCallback.h"
#include "game/ALocaleString.h"
#pragma implementation "AEnemyInRangeCallbackPlayer.h"
#include "game/ALocaleString.h"
#include <new>
#include "game/ALocaleString.h"
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "toshi/TTextureFactory.h"
#include "game/ALocaleString.h"
#include "game/APlayerEntity.h"
#include "game/ALocaleString.h"
#include "game/AShield.h"
#include "game/ALocaleString.h"
#include "game/ACamera.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/ALocaleString.h"
#include "game/AFreeCamera.h"
#include "game/ALocaleString.h"
#include "game/ABossData.h"
#include "game/ALocaleString.h"
#include "game/AShieldInvulnerability.h"
#include "game/ALocaleString.h"
#include "game/AGameplayData.h"
#include "game/ALocaleString.h"
#include "game/AWeaponManager.h"
#include "game/ALocaleString.h"
#include "game/ADizzyStars.h"
#include "game/ALocaleString.h"
#include "game/AHudElementManager.h"
#include "game/ALocaleString.h"
#include "game/AVibrationManager.h"
#include "game/ALocaleString.h"
#include "game/AEnemy.h"
#include "game/ALocaleString.h"
#include "game/AEnemyBoss.h"
#include "game/ALocaleString.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/ALocaleString.h"
#include "game/AWeapon.h"
#include "game/ALocaleString.h"
#include "game/AMotorComponent.h"
#include "game/ALocaleString.h"
#include "game/AEntityComponentList.h"
#include "game/ALocaleString.h"
#include "game/APropBomb.h"
#include "game/ALocaleString.h"
#include "game/APlayerManager.h"
#include "game/ALocaleString.h"
#include "game/AAbilityPod.h"
#include "game/ALocaleString.h"
#include "game/APlayerInputComponent.h"
#include "game/ALocaleString.h"
#include "game/APlayerBehaviour.h"
#include "game/ALocaleString.h"
#include "game/AGndMotorComponent.h"
#include "game/ALocaleString.h"
#include "game/AAINavigator.h"
#include "game/ALocaleString.h"
#include "toshi/TVector4.h"
#include "game/ALocaleString.h"
#include "game/ARandom.h"
#include "game/ALocaleString.h"
#include "game/ASoundManager.h"
#include "game/ALocaleString.h"
#include "game/AVoiceData.h"
#include "game/ALocaleString.h"
#include "game/AEntityHash.h"
#include "game/ALocaleString.h"
#include "game/AFollowPositions.h"
#include "game/ALocaleString.h"
#include "game/APropWater.h"
#include "game/ALocaleString.h"
#include "game/APropInteractable.h"
#include "game/ALocaleString.h"
#include "game/APropDoor.h"
#include "game/ALocaleString.h"
#include "game/APropSnapTo.h"
#include "game/ALocaleString.h"
#include "game/APropSwitch.h"
#include "game/ALocaleString.h"
#include "game/APropLever.h"
#include "game/ALocaleString.h"
#include "game/APropGoddard.h"
#include "game/ALocaleString.h"
#include "game/APropTutorial.h"
#include "game/ALocaleString.h"
#include "game/ABikiniBottomRebelEntity.h"
#include "game/ALocaleString.h"
#include "game/AActorTokenMiniGame.h"
#include "game/ALocaleString.h"
#include "game/AFairy.h"
#include "game/ALocaleString.h"
#include "game/AInteractionMarkers.h"
#include "game/ALocaleString.h"
#include "game/ACleftMarkers.h"
#include "game/ALocaleString.h"
#include "game/AShrinkMarkers.h"
#include "game/ALocaleString.h"
#include "game/APossessMarkers.h"
#include "game/ALocaleString.h"
#include "game/AWaterMarkers.h"
#include "game/ALocaleString.h"
#include "game/ALocationIcon.h"
#include "game/ALocaleString.h"
#include "game/APowerupData.h"
#include "game/ALocaleString.h"
#include "game/ACollisionObject.h"
#include "game/ALocaleString.h"
#include "game/ASortedRef.h"
#include "game/ALocaleString.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ALocaleString.h"
#include "game/ACharCollisionHits.h"
#include "game/ALocaleString.h"
#include "game/ARandomHelpers.h"
#include "game/ALocaleString.h"
#include "game/ANTEntityManager.h"
#include "game/ALocaleString.h"
#include "game/APickupNickToken.h"
#include "game/ALocaleString.h"
#include "game/APickupSolid.h"
#include "game/ALocaleString.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ALocaleString.h"
#include "game/ACameraController.h"
#include "game/ALocaleString.h"
#include "game/AAIBehaviour.h"
#include "game/ALocaleString.h"
#include "game/AZombieBase.h"
#include "game/ALocaleString.h"
#include "game/ABombManager.h"
#include "game/ALocaleString.h"
#include "game/AParticleManager.h"
#include "game/ALocaleString.h"
#include "game/ASnapToMarkers.h"
#include "game/ALocaleString.h"
#include "game/APickupInvulnerability.h"
#include "game/ALocaleString.h"
#include "game/APropSeesaw.h"
#include "game/ALocaleString.h"
#include "game/APowerupEffect.h"
#include "game/ALocaleString.h"
#include "game/AMissileEffect.h"
#include "game/ALocaleString.h"
#include "game/ALivesManager.h"
#include "game/ALocaleString.h"
#include "game/ANickToonsWorldState.h"
#include "game/ALocaleString.h"
#include "game/APlayerSchedule.h"
#include "game/ALocaleString.h"
#include "toshi/TBoundingBox.h"
#include "game/ALocaleString.h"
#include "game/ATokenManager.h"
#include "game/ALocaleString.h"
#include "game/AShadowManager.h"
#include "game/ALocaleString.h"
#include "game/AExplosionManager.h"
#include "game/ALocaleString.h"
#include "game/APowerupEffectManager.h"
#include "game/ALocaleString.h"
#include "game/AWalkerChains.h"
#include "game/ALocaleString.h"
#include "game/APickup2.h"
#include "game/ALocaleString.h"
#include "toshi/PPropertyReader.h"
#include "game/ALocaleString.h"
#include "game/ACollisionManager2.h"
#include "game/ALocaleString.h"
#include "game/AWorldPropAnimated.h"
#include "game/ALocaleString.h"
#include "toshi/T2Allocator.h"
#include "game/ALocaleString.h"
#include "toshi/TPString8Static.h"
#include "game/ALocaleString.h"
#include "game/AConsoleVar.h"
#include "game/ALocaleString.h"
#include "game/AEnemyManager.h"
#include "game/ALocaleString.h"
#include "game/ASSeqController.h"
#include "game/ALocaleString.h"
#include "game/APropPlayerTeleport.h"
#include "game/ALocaleString.h"
#include "game/AHudData.h"
#include "game/ALocaleString.h"
#include "game/ACharacterHudElement.h"
#include "game/ALocaleString.h"
#include "game/APlayerMarkerHudElement.h"
#include "game/ALocaleString.h"
#include "game/ACharacterHud.h"
#include "game/ALocaleString.h"
#include "game/ACollisionModel.h"
#include "game/ALocaleString.h"
#include "game/AActorComponent.h"
#include "game/ALocaleString.h"
#include "toshi/TMathFunctions.h"
#include "game/ALocaleString.h"
#include "game/ADanny.h"
#include "game/ALocaleString.h"
#include "game/AAttackTables.h"
#include "game/ALocaleString.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TDEFINE_CLASS_NORUNTIME(APlayerEntity, ANTCharEntity, 0x10000, 1);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The unit's .sdata, in address order (after GetClass, whose name the static
#include "game/ALocaleString.h"
// initialiser's wrappers take). No code reads the first two words,
#include "game/ALocaleString.h"
// 0x80195A08 and 0x80195A18.
#include "game/ALocaleString.h"
TINT lbl_801959FC = 0;
#include "game/ALocaleString.h"
const TCHAR *g_szSelectArrow = "SelectArrow";
#include "game/ALocaleString.h"
TINT g_iInvulnerable = 0;
#include "game/ALocaleString.h"
TINT lbl_80195A08 = 0;
#include "game/ALocaleString.h"
TINT g_iInfinitePower = 0; // the infinite ability power toggle (Unk7F009F24's menu)
#include "game/ALocaleString.h"
TINT g_iCutJumpOnRelease = 0;
#include "game/ALocaleString.h"
TINT g_iRibbonShotCheat = 0;
#include "game/ALocaleString.h"
TINT lbl_80195A18 = 0;
#include "game/ALocaleString.h"
TINT g_iPodPlaceSteps = 18;
#include "game/ALocaleString.h"
TFLOAT g_fPodPlaceGap = 0.15f;
#include "game/ALocaleString.h"
// How many directions, and how far past both boxes, slot 145 tries when it
#include "game/ALocaleString.h"
// puts a held prop down.
#include "game/ALocaleString.h"
TINT g_iPutDownSteps = 16;
#include "game/ALocaleString.h"
TFLOAT g_fPutDownLift = 0.3f;
#include "game/ALocaleString.h"
TFLOAT g_fMinPlayerRunAnimSpeed = 0.4f;
#include "game/ALocaleString.h"
TFLOAT g_fMinPlayerWalkAnimSpeed = 0.4f;
#include "game/ALocaleString.h"
TFLOAT g_fDropBombLift = 0.3f;
#include "game/ALocaleString.h"
TFLOAT g_fCommandTapTime = 0.3f;
#include "game/ALocaleString.h"
TINT g_iRegroupMaxNodes = 150; // how many nodes APlayerEntity::FindRegroupPosition searches
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The animation and event names the player looks up (the static table at
#include "game/ALocaleString.h"
// 0x80127410).
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityRestart = "restart";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityKnockdown = "knockdown";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityDeathStart = "death_start";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityDeathIdle = "death_idle";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityDefendLp = "defend_lp";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityDefendLeft = "defend_left";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityDefendRight = "defend_right";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityPlayerJumpAttackApex = "jumpAttack_Apex";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityPlayerJumpAttackEnd = "jumpAttack_End";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityPickupStart = "pickup_start";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityPickupIdle = "pickup_idle";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityPickupRun = "pickup_run";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityPickupEnd = "pickup_end";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityPickupThrow = "pickup_throw";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityTouchObject = "touchObject";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityReleaseObject = "releaseObject";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntitySkid = "skid";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntitySkidTurn = "skidTurn";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityAllowRotation = "allowRotation";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityLeverPull = "lever_pull";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityActivateLever = "activateLever";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityJumpButtonTest = "JumpButtonTest";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityShakeCamera = "ShakeCamera";
#include "game/ALocaleString.h"
TPString8Static s_strAPlayerEntityEndJumpAttack = "EndJumpAttack";
#include "game/ALocaleString.h"
// The colour of the "LocationIcon" frame (0xFFC4007F), set by the static initialiser.
#include "game/ALocaleString.h"
static TINT s_iIconColour = MakeColour(0xFF, 0xC4, 0x00, 0x7F);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The dot product of the x and z parts.
#include "game/ALocaleString.h"
static inline TFLOAT DotXZ(const TVector4 &a_rcA, const TVector4 &a_rcB)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return a_rcA.x * a_rcB.x + a_rcA.z * a_rcB.z;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The state kinds (game/AEntityComponentList's free functions), and the debug
#include "game/ALocaleString.h"
// toggle that triples the ribbon effect's size.
#include "game/ALocaleString.h"
TBOOL IsMoveState(TINT a_iState);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL IsJumpState(TINT a_iState);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
extern const TFLOAT g_fTwoPi;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The pooled animation names "run", "walk" and "idle" (game/APooledStrings.cpp's
#include "game/ALocaleString.h"
// table), and the slowest a walk or run animation plays.
#include "game/ALocaleString.h"
extern TPString8 g_strRunLp;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
extern TPString8 g_strWalkLp;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
extern TPString8 g_strIdleLp;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
extern TPString8 g_strChained;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// "chained_struggle" and the particle effect "dust_skid".
#include "game/ALocaleString.h"
extern TPString8 g_strChainedStruggle;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
extern TPString8 g_strDustSkid;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The player's animation a_rcName if it is playing, else TNULL.
#include "game/ALocaleString.h"
static inline AToshiAnimationRef *FindPlayingAnimation(APlayerEntity *a_pPlayer, const TPString8 &a_rcName)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return a_pPlayer->m_pAnimatable->m_oAnimations.FindRef(a_pPlayer->m_pAnimatable->m_oAnimations.m_llAnimRefs, a_rcName);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The animation's ref in either of the player's animation lists.
#include "game/ALocaleString.h"
static inline AToshiAnimationRef *FindAnimation(AAnimatableObject *a_pAnim, const TPString8 &a_rcName)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AToshiAnimationRef *pRef = a_pAnim->m_oAnimations.FindRef(a_pAnim->m_oAnimations.m_llAnimRefs, a_rcName);
#include "game/ALocaleString.h"
    if (pRef == TNULL) {
#include "game/ALocaleString.h"
        pRef = a_pAnim->m_oAnimations.FindRef(a_pAnim->m_oAnimations.m_llOverlayAnimRefs, a_rcName);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return pRef;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The query record slot 173 fills in: the best target so far (0x8) is
#include "game/ALocaleString.h"
// the result of the finder. m_fUnk0 is the best facing (the motor's facing
#include "game/ALocaleString.h"
// dotted with the direction to it), m_fRadius the best distance.
#include "game/ALocaleString.h"
struct ATargetQuery {
#include "game/ALocaleString.h"
    TFLOAT m_fBestDot;
#include "game/ALocaleString.h"
    TFLOAT m_fRadius;
#include "game/ALocaleString.h"
    ANTWorldEntity *m_pBest;
#include "game/ALocaleString.h"
    TINT m_iBestIgnored;
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL HasLineOfSight(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
#include "game/ALocaleString.h"
                  TFLOAT a_fRadius);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
using TMath::AABBVsAABB;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The game's "PowerupData" (game/APowerupDataFile.cpp): the energy floats.
#include "game/ALocaleString.h"
extern TFLOAT *g_pfPowerupData;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TINT ToggleInfiniteEnergy(TINT a_iValue);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The seesaw whose TObject part is a_pObject (no null check in the original).
#include "game/ALocaleString.h"
static inline APropSeesaw *SeesawOf(TObject *a_pObject)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return (APropSeesaw *)((TUINT8 *)a_pObject - 0x18);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// ADanny's TClass (ADanny.h's includes would put the "[ERROR]" header string
#include "game/ALocaleString.h"
// before the unit's "" in .rodata).
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The box test of the collision object's mesh list (as in ACollisionManager2.cpp).
#include "game/ALocaleString.h"
extern TQuaternion g_oIdentityQuat;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The original has these small virtuals after the static initialiser, as
#include "game/ALocaleString.h"
// inline functions (written out with the vtable), so they are defined inline.
#include "game/ALocaleString.h"
// The search callbacks' Unk1 functions follow them for the same reason.
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 94.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::IsAttacking()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_iAttackState != 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 97.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::IsShielding()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_iShielding;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 104.
#include "game/ALocaleString.h"
inline TBOOL APlayerEntity::CanBeKnockedDown()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 105.
#include "game/ALocaleString.h"
inline TBOOL APlayerEntity::CanBeLaunched()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 159.
#include "game/ALocaleString.h"
inline void APlayerEntity::OnKilledEnemy()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 82.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::IsInvulnerable()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TINT iResult = 0;
#include "game/ALocaleString.h"
    if (g_iInvulnerable != 0 || m_iInDeathZone != 0) {
#include "game/ALocaleString.h"
        iResult = 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return iResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 84.
#include "game/ALocaleString.h"
inline TBOOL APlayerEntity::IsGuarded()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult = 0;
#include "game/ALocaleString.h"
    if (m_pInvulnerability != TNULL) {
#include "game/ALocaleString.h"
        if (m_pInvulnerability->IsUp()) {
#include "game/ALocaleString.h"
            bResult = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 50.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::IsPlayer()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 162.
#include "game/ALocaleString.h"
inline void APlayerEntity::Attack(TINT)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 167.
#include "game/ALocaleString.h"
inline void APlayerEntity::PlayChargeAnimation()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 168.
#include "game/ALocaleString.h"
inline void APlayerEntity::SetWeaponVisible(TINT)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 170.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::IsFiringShrinker()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_iFiringShrinker;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 171.
#include "game/ALocaleString.h"
inline void APlayerEntity::UpdateAttackState()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 172.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::IgnoresTarget(ANTWorldEntity *a_pOther)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 188.
#include "game/ALocaleString.h"
inline void APlayerEntity::PlaySpecialSound()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 192.
#include "game/ALocaleString.h"
inline TBOOL APlayerEntity::CanUseSpecial()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 193.
#include "game/ALocaleString.h"
inline void APlayerEntity::UseSpecial(TINT)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 194.
#include "game/ALocaleString.h"
inline AWeapon *APlayerEntity::GetCurrentWeapon()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_pWeaponInUse;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 196.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::GetNumIdleAnimations()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 197.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::PlayIdleAnimation(TINT)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 198.
#include "game/ALocaleString.h"
inline TINT APlayerEntity::PlaysPhaseSound()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
APlayerEntity::APlayerEntity(TINT a_iPlayer, const TPString8 &a_rName)
#include "game/ALocaleString.h"
    : ANTCharEntity(a_rName)
#include "game/ALocaleString.h"
    , m_iMaxEnergy(100)
#include "game/ALocaleString.h"
    , m_iEnergy(100)
#include "game/ALocaleString.h"
    , m_iFreeEnergy(0)
#include "game/ALocaleString.h"
    , m_fRechargeTimer(0.0f)
#include "game/ALocaleString.h"
    , m_fPendingEnergyTimer(0.01f)
#include "game/ALocaleString.h"
    , m_iPendingEnergy(0)
#include "game/ALocaleString.h"
    , m_iInfiniteEnergy(0)
#include "game/ALocaleString.h"
    , m_fInfiniteEnergyDuration(10.0f)
#include "game/ALocaleString.h"
    , m_fInfiniteEnergyTime(0.0f)
#include "game/ALocaleString.h"
    , m_iDamageBoost(0)
#include "game/ALocaleString.h"
    , m_fDamageBoostDuration(10.0f)
#include "game/ALocaleString.h"
    , m_fDamageBoostTime(0.0f)
#include "game/ALocaleString.h"
    , m_pHudElement(TNULL)
#include "game/ALocaleString.h"
    , m_iCharacterId(4)
#include "game/ALocaleString.h"
    , m_iPlayerIndex(a_iPlayer)
#include "game/ALocaleString.h"
    , m_iAttackState(0)
#include "game/ALocaleString.h"
    , m_pHeldProp(TNULL)
#include "game/ALocaleString.h"
    , m_vHeldOffset(TVector4::VEC_ZERO)
#include "game/ALocaleString.h"
    , m_iHoldingProp(0)
#include "game/ALocaleString.h"
    , m_iCarryingBox(0)
#include "game/ALocaleString.h"
    , m_iCharging(0)
#include "game/ALocaleString.h"
    , m_fChargeTime(0.0f)
#include "game/ALocaleString.h"
    , m_iFiringShrinker(0)
#include "game/ALocaleString.h"
    , m_fTimeSinceAttackButton(0.0f)
#include "game/ALocaleString.h"
    , m_iAttackOnRelease(1)
#include "game/ALocaleString.h"
    , m_iCommandHeld(0)
#include "game/ALocaleString.h"
    , m_fCommandHoldTime(0.0f)
#include "game/ALocaleString.h"
    , m_iUnk39C(0)
#include "game/ALocaleString.h"
    , m_iChosenPlayer(5)
#include "game/ALocaleString.h"
    , m_iShielding(0)
#include "game/ALocaleString.h"
    , m_pShield(TNULL)
#include "game/ALocaleString.h"
    , m_pInvulnerability(TNULL)
#include "game/ALocaleString.h"
    , m_pRibbonEffect(TNULL)
#include "game/ALocaleString.h"
    , m_iChargeAnimation(0)
#include "game/ALocaleString.h"
    , m_iIdleCue(-1)
#include "game/ALocaleString.h"
    , m_iVoice(-1)
#include "game/ALocaleString.h"
    , m_iOutOfEnergyCue(-1)
#include "game/ALocaleString.h"
    , m_iVoiceCue(-1)
#include "game/ALocaleString.h"
    , m_iQueuedVoice(-1)
#include "game/ALocaleString.h"
    , m_fQueuedVoiceTime(0.0f)
#include "game/ALocaleString.h"
    , m_iLowHealthVoiceReady(1)
#include "game/ALocaleString.h"
    , m_fLowHealthRumbleTime(0.0f)
#include "game/ALocaleString.h"
    , m_iVibration(-1)
#include "game/ALocaleString.h"
    , m_fChargeRumbleTime(0.0f)
#include "game/ALocaleString.h"
    , m_iWalkFinished(1)
#include "game/ALocaleString.h"
    , m_iWalkReached(0)
#include "game/ALocaleString.h"
    , m_fWalkTime(0.0f)
#include "game/ALocaleString.h"
    , m_iPodUseStep(0)
#include "game/ALocaleString.h"
    , m_pAbilityPod(TNULL)
#include "game/ALocaleString.h"
    , m_iPullingLever(0)
#include "game/ALocaleString.h"
    , m_pLever(TNULL)
#include "game/ALocaleString.h"
    , m_fUnk43C(0.0f)
#include "game/ALocaleString.h"
    , m_iPowerupEffect(0)
#include "game/ALocaleString.h"
    , m_pWeaponInUse(TNULL)
#include "game/ALocaleString.h"
    , m_iUsingSpecial(0)
#include "game/ALocaleString.h"
    , m_pPossessedCharacter(TNULL)
#include "game/ALocaleString.h"
    , m_iPossessionLocked(0)
#include "game/ALocaleString.h"
    , m_pPlayerMarker(TNULL)
#include "game/ALocaleString.h"
    , m_iTokens(0)
#include "game/ALocaleString.h"
    , m_pChains(TNULL)
#include "game/ALocaleString.h"
    , m_iJumped(0)
#include "game/ALocaleString.h"
    , m_iTeamRespawning(0)
#include "game/ALocaleString.h"
    , m_iShieldQueued(0)
#include "game/ALocaleString.h"
    , m_fUnk4F4(0.0f)
#include "game/ALocaleString.h"
    , m_iTeamRespawnStep(2)
#include "game/ALocaleString.h"
    , m_pLocationIcon(TNULL)
#include "game/ALocaleString.h"
    , m_fRespawnTime(0.0f)
#include "game/ALocaleString.h"
    , m_iWaitingToRespawn(0)
#include "game/ALocaleString.h"
    , m_fPossessionTime(0.0f)
#include "game/ALocaleString.h"
    , m_pFollowPositions(TNULL)
#include "game/ALocaleString.h"
    , m_fIdleTime(0.0f)
#include "game/ALocaleString.h"
    , m_iPlayingIdle(0)
#include "game/ALocaleString.h"
    , m_uiFlags528(0)
#include "game/ALocaleString.h"
    , m_fQueuedJumpTime(0.0f)
#include "game/ALocaleString.h"
    , m_fActionDelay(0.0f)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_ucEntityBits |= 0x40;
#include "game/ALocaleString.h"
    EnableTrail(0, 1);
#include "game/ALocaleString.h"
    TBOOL bTuning = APowerupData::ms_pSingleton != TNULL;
#include "game/ALocaleString.h"
    if (bTuning == 1) {
#include "game/ALocaleString.h"
        m_fInfiniteEnergyDuration = APowerupData::ms_pSingleton->GetValue(7);
#include "game/ALocaleString.h"
        m_fDamageBoostDuration = APowerupData::ms_pSingleton->GetValue(8);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_fIdleVoiceDelay = GetIdleDelay();
#include "game/ALocaleString.h"
    m_iMoveProbeFlags = 1;
#include "game/ALocaleString.h"
    m_pTargetMarkers = new T2DynamicVector<ATargetMarkers *>(&g_oGlobalAllocator, 4, 1);
#include "game/ALocaleString.h"
    ATargetMarkers *pComponent;
#include "game/ALocaleString.h"
    pComponent = new AInteractionMarkers(this);
#include "game/ALocaleString.h"
    pComponent->CreateMarkers();
#include "game/ALocaleString.h"
    AddComponent(pComponent);
#include "game/ALocaleString.h"
    pComponent = new ACleftMarkers(this);
#include "game/ALocaleString.h"
    pComponent->CreateMarkers();
#include "game/ALocaleString.h"
    AddComponent(pComponent);
#include "game/ALocaleString.h"
    pComponent = new AShrinkMarkers(this);
#include "game/ALocaleString.h"
    pComponent->CreateMarkers();
#include "game/ALocaleString.h"
    AddComponent(pComponent);
#include "game/ALocaleString.h"
    pComponent = new APossessMarkers(this);
#include "game/ALocaleString.h"
    pComponent->CreateMarkers();
#include "game/ALocaleString.h"
    AddComponent(pComponent);
#include "game/ALocaleString.h"
    pComponent = new AWaterMarkers(this);
#include "game/ALocaleString.h"
    pComponent->CreateMarkers();
#include "game/ALocaleString.h"
    AddComponent(pComponent);
#include "game/ALocaleString.h"
    m_pCollision->m_iFlags = (g_uiSolidCollisionFlags & ~0x10) | 0x100;
#include "game/ALocaleString.h"
    m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x108;
#include "game/ALocaleString.h"
    m_pFollowPositions = new AFollowPositions(this);
#include "game/ALocaleString.h"
    SetWeapon(0);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 35: the player's setup once the level is loaded: an invulnerability
#include "game/ALocaleString.h"
// shield when the level has invulnerability pickups, the snap-to component
#include "game/ALocaleString.h"
// when it has snap-to points, and the "LocationIcon" picture (in the AI
#include "game/ALocaleString.h"
// colour) when the character has a name.
#include "game/ALocaleString.h"
void APlayerEntity::PostCreate()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (ANTEntityManager::ms_pSingleton->HasEntityOfClass(&APickupInvulnerability::ms_oClass)) {
#include "game/ALocaleString.h"
        m_pInvulnerability = new AShieldInvulnerability(this);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (ANTEntityManager::ms_pSingleton->HasEntityOfClass(&APropSnapTo::ms_oClass)) {
#include "game/ALocaleString.h"
        ASnapToMarkers *pComponent = new ASnapToMarkers(this);
#include "game/ALocaleString.h"
        pComponent->CreateMarkers();
#include "game/ALocaleString.h"
        AddComponent(pComponent);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (GetCharacterName() != TNULL) {
#include "game/ALocaleString.h"
        m_pLocationIcon = new ALocationIcon(this, GetCharacterName());
#include "game/ALocaleString.h"
        m_pLocationIcon->SetFrameColour(s_iIconColour);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    ANTWorldEntityAnimated::PostCreate();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline void APlayerEntity::ClearComponents()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_pTargetMarkers->Clear();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
APlayerEntity::~APlayerEntity()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pLocationIcon)
#include "game/ALocaleString.h"
        delete m_pLocationIcon;
#include "game/ALocaleString.h"
    if (m_pInvulnerability)
#include "game/ALocaleString.h"
        delete m_pInvulnerability;
#include "game/ALocaleString.h"
    if (m_pFollowPositions)
#include "game/ALocaleString.h"
        m_pFollowPositions->Destruct(3);
#include "game/ALocaleString.h"
    if (m_pHudElement) {
#include "game/ALocaleString.h"
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pHudElement);
#include "game/ALocaleString.h"
        if (m_pHudElement)
#include "game/ALocaleString.h"
            delete m_pHudElement;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_pPlayerMarker) {
#include "game/ALocaleString.h"
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pPlayerMarker);
#include "game/ALocaleString.h"
        if (m_pPlayerMarker)
#include "game/ALocaleString.h"
            delete m_pPlayerMarker;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iPowerupEffect) {
#include "game/ALocaleString.h"
        ((APowerupEffect *)m_iPowerupEffect)->Stop();
#include "game/ALocaleString.h"
        m_iPowerupEffect = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    T2DynamicVector<ATargetMarkers *>::Iterator oIt = m_pTargetMarkers->Begin();
#include "game/ALocaleString.h"
    while (oIt != m_pTargetMarkers->End()) {
#include "game/ALocaleString.h"
        ATargetMarkers *pComponent = oIt.Value();
#include "game/ALocaleString.h"
        if (pComponent)
#include "game/ALocaleString.h"
            delete pComponent;
#include "game/ALocaleString.h"
        ++oIt;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    ClearComponents();
#include "game/ALocaleString.h"
    if (m_pTargetMarkers)
#include "game/ALocaleString.h"
        delete m_pTargetMarkers;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::AddComponent(ATargetMarkers *a_pComponent)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_pTargetMarkers->PushBack(a_pComponent);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 135.
#include "game/ALocaleString.h"
void *APlayerEntity::CreateMotor()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
#include "game/ALocaleString.h"
    pMotor->SetOwner(this);
#include "game/ALocaleString.h"
    pMotor->m_pOwner = this;
#include "game/ALocaleString.h"
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
#include "game/ALocaleString.h"
    m_oComponents.AddComponent(pMotor);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetGroundFriction(7.0f);
#include "game/ALocaleString.h"
    return FindComponent<AMotorComponent>();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 148: the action button (a_iReleased 1: let go, which ends the charge
#include "game/ALocaleString.h"
// started at 0x448). Holding a prop, the player throws it towards the
#include "game/ALocaleString.h"
// nearest target (kind 9) when it is in front, else straight ahead; otherwise
#include "game/ALocaleString.h"
// the player uses the nearest usable thing (slot 164), or with nothing to use
#include "game/ALocaleString.h"
// starts a charge (slot 192) when not possessing.
#include "game/ALocaleString.h"
void APlayerEntity::OnActionButton(TINT a_iReleased)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iReleased == 1) {
#include "game/ALocaleString.h"
        if (m_iUsingSpecial != 0) {
#include "game/ALocaleString.h"
            UseSpecial(1);
#include "game/ALocaleString.h"
            m_iUsingSpecial = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (IsDead() != 0 || m_iShielding == 1 || m_iCharging == 1 || m_fActionDelay > 0.0f) {
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        switch (GetState()) {
#include "game/ALocaleString.h"
        case 0:
#include "game/ALocaleString.h"
        case 1:
#include "game/ALocaleString.h"
        case 2: {
#include "game/ALocaleString.h"
            TVector4 vDirection;
#include "game/ALocaleString.h"
            ANTWorldEntity *pTarget = FindTarget(9, 1);
#include "game/ALocaleString.h"
            if (pTarget != TNULL) {
#include "game/ALocaleString.h"
                vDirection = pTarget->m_vTranslation - GetTranslation();
#include "game/ALocaleString.h"
                vDirection.NormaliseXZ();
#include "game/ALocaleString.h"
                if (DotXZ(vDirection, GetFacing()) < 0.0f) {
#include "game/ALocaleString.h"
                    vDirection = GetFacing();
#include "game/ALocaleString.h"
                }
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                vDirection = GetFacing();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            if (CanPlaceBomb(&vDirection) == 1) {
#include "game/ALocaleString.h"
                SetState(9, -1.0f);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (IsBusy()) {
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (APlayerManager::ms_pSingleton->RespawnDead() == 1) {
#include "game/ALocaleString.h"
        DropTokens(this);
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TINT iUsed = 0;
#include "game/ALocaleString.h"
    ANTWorldEntity *pTarget = FindTarget(0, 0);
#include "game/ALocaleString.h"
    if (pTarget != TNULL) {
#include "game/ALocaleString.h"
        switch (GetState()) {
#include "game/ALocaleString.h"
        case 0:
#include "game/ALocaleString.h"
        case 1:
#include "game/ALocaleString.h"
        case 2:
#include "game/ALocaleString.h"
        case 15:
#include "game/ALocaleString.h"
        case 16:
#include "game/ALocaleString.h"
            if (m_iCharging == 0) {
#include "game/ALocaleString.h"
                iUsed = UseTarget(pTarget);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (iUsed != 0) {
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TBOOL bCharge = CanUseSpecial();
#include "game/ALocaleString.h"
    if (bCharge == 1 && a_iReleased == 0 && (m_pPossessedCharacter == TNULL || m_iPossessionLocked == 0)) {
#include "game/ALocaleString.h"
        UseSpecial(0);
#include "game/ALocaleString.h"
        m_iUsingSpecial = bCharge;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 18.
#include "game/ALocaleString.h"
void APlayerEntity::SetVisible(TINT a_iVisible)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (IsDead() != 0) {
#include "game/ALocaleString.h"
        if (a_iVisible == 1 && m_pPlayerDizzyStars->m_iShown == 0) {
#include "game/ALocaleString.h"
            m_pPlayerDizzyStars->Start();
#include "game/ALocaleString.h"
        } else if (a_iVisible == 0 && m_pPlayerDizzyStars->m_iShown == 1) {
#include "game/ALocaleString.h"
            m_pPlayerDizzyStars->Stop();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    ANTCharEntity::SetVisible(a_iVisible);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 164: the player tries to use a_pTarget (a lever, a door, a pod ...).
#include "game/ALocaleString.h"
TINT APlayerEntity::UseTarget(ANTWorldEntity *a_pTarget)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TClass *pSwitch = &APropSwitch::ms_oClass;
#include "game/ALocaleString.h"
    TClass *pLever;
#include "game/ALocaleString.h"
    if (a_pTarget->GetClass()->IsA(pSwitch) || (pLever = &APropLever::ms_oClass, a_pTarget->GetClass()->IsA(pLever))) {
#include "game/ALocaleString.h"
        TVector4 *pTargetPos = &a_pTarget->m_vTranslation;
#include "game/ALocaleString.h"
        if (TVector4::Distance(*pTargetPos, m_vTranslation) > m_fEntityRadius + a_pTarget->m_fEntityRadius) {
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        TClass *pLever2 = &APropLever::ms_oClass;
#include "game/ALocaleString.h"
        if (a_pTarget->GetClass()->IsA(pLever2)) {
#include "game/ALocaleString.h"
            TVector4 vDirection = a_pTarget->GetFacing();
#include "game/ALocaleString.h"
            vDirection.Normalise();
#include "game/ALocaleString.h"
            TVector4 vPosition = *pTargetPos;
#include "game/ALocaleString.h"
            TVector4 vOffset = vDirection * 0.655f;
#include "game/ALocaleString.h"
            vPosition.Substract(vOffset);
#include "game/ALocaleString.h"
            WalkTo(&vPosition, &vDirection);
#include "game/ALocaleString.h"
            m_pLever = a_pTarget;
#include "game/ALocaleString.h"
            m_iPullingLever = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pGoddard = &APropGoddard::ms_oClass;
#include "game/ALocaleString.h"
    if (a_pTarget->GetClass()->IsA(pGoddard)) {
#include "game/ALocaleString.h"
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x72, TNULL);
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pTutorial = &APropTutorial::ms_oClass;
#include "game/ALocaleString.h"
    if (a_pTarget->GetClass()->IsA(pTutorial)) {
#include "game/ALocaleString.h"
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x73, TNULL);
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pRebel = &ABikiniBottomRebelEntity::ms_oClass;
#include "game/ALocaleString.h"
    TClass *pToken;
#include "game/ALocaleString.h"
    if (a_pTarget->GetClass()->IsA(pRebel) || (pToken = &AActorTokenMiniGame::ms_oClass, a_pTarget->GetClass()->IsA(pToken))) {
#include "game/ALocaleString.h"
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8D, TNULL);
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pPod = &AAbilityPod::ms_oClass;
#include "game/ALocaleString.h"
    if (a_pTarget->GetClass()->IsA(pPod)) {
#include "game/ALocaleString.h"
        AAbilityPod *pAbilityPod = static_cast<AAbilityPod *>(a_pTarget);
#include "game/ALocaleString.h"
        if (pAbilityPod->IsForAnyPlayer() == 1) {
#include "game/ALocaleString.h"
            a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x75, TNULL);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            TINT i = 0;
#include "game/ALocaleString.h"
            TVector4 vStep = GetTranslation() - a_pTarget->GetTranslation();
#include "game/ALocaleString.h"
            vStep.NormaliseXZ();
#include "game/ALocaleString.h"
            while (m_iWalkFinished == 1 && i < g_iPodPlaceSteps) {
#include "game/ALocaleString.h"
                i++;
#include "game/ALocaleString.h"
                m_vPodPosition = a_pTarget->GetTranslation() + vStep * (a_pTarget->m_fEntityRadius + g_fPodPlaceGap);
#include "game/ALocaleString.h"
                TVector4 vFace = a_pTarget->GetTranslation() - m_vPodPosition;
#include "game/ALocaleString.h"
                vFace.NormaliseXZ();
#include "game/ALocaleString.h"
                WalkTo(&m_vPodPosition, &vFace);
#include "game/ALocaleString.h"
                vStep.RotateY(g_fTwoPi / (TFLOAT)g_iPodPlaceSteps);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            if (i == g_iPodPlaceSteps && m_iWalkFinished == 1) {
#include "game/ALocaleString.h"
                m_iPodUseStep = 0;
#include "game/ALocaleString.h"
                m_pAbilityPod = TNULL;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_iPodUseStep = 1;
#include "game/ALocaleString.h"
                m_pAbilityPod = static_cast<AAbilityPod *>(a_pTarget);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_pTarget->IsPlayer() != 0 && a_pTarget->IsDead() != 0) {
#include "game/ALocaleString.h"
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x84, TNULL);
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_pTarget->CanBePickedUpBy(this) != 0 && m_pHeldProp == TNULL && m_pPossessedCharacter == TNULL) {
#include "game/ALocaleString.h"
        TVector4 vTargetPos = a_pTarget->m_vTranslation;
#include "game/ALocaleString.h"
        TFLOAT fDistance = TVector4::Distance(vTargetPos, m_vTranslation);
#include "game/ALocaleString.h"
        TFLOAT fHeight = TMath::Abs(vTargetPos.y - GetTranslation().y);
#include "game/ALocaleString.h"
        if (fDistance > m_fEntityRadius + a_pTarget->m_fEntityRadius || fHeight > 0.3f) {
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        TVector4 vDirection = vTargetPos - m_vTranslation;
#include "game/ALocaleString.h"
        vDirection.NormaliseXZ();
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetFacing(vDirection);
#include "game/ALocaleString.h"
        m_vHeldOffset = *GetHalfSize();
#include "game/ALocaleString.h"
        m_pHeldProp = static_cast<APropBomb *>(a_pTarget);
#include "game/ALocaleString.h"
        if (GetPhasedOut() == 1) {
#include "game/ALocaleString.h"
            m_pHeldProp->SetHeldLook(1);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_pHeldProp->m_pCollision->m_iFlags = 0;
#include "game/ALocaleString.h"
        SetState(8, -1.0f);
#include "game/ALocaleString.h"
        SetWeaponVisible(0);
#include "game/ALocaleString.h"
        m_pHeldProp->HandleMessage(static_cast<TObject *>(this), 0x88, TNULL);
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pFairy = &AFairy::ms_oClass;
#include "game/ALocaleString.h"
    if (a_pTarget->GetClass()->IsA(pFairy)) {
#include "game/ALocaleString.h"
        TFLOAT fDz = m_vTranslation.z - a_pTarget->m_vTranslation.z;
#include "game/ALocaleString.h"
        TFLOAT fDx = m_vTranslation.x - a_pTarget->m_vTranslation.x;
#include "game/ALocaleString.h"
        if (fDx * fDx + fDz * fDz >= 0.5625f) {
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8E, TNULL);
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8E, TNULL);
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 163.
#include "game/ALocaleString.h"
// Slot 153: uses the weapon in hand on a_pOther when slot 163 allows it (an
#include "game/ALocaleString.h"
// enemy target is told first, through its slot 155); otherwise the aiming
#include "game/ALocaleString.h"
// stops (slot 176, or just the flag at 0x380).
#include "game/ALocaleString.h"
TBOOL APlayerEntity::TryAttack(TINT a_iCharged, ANTWorldEntity *a_pOther)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (!CanAttack((TINT)a_pOther)) {
#include "game/ALocaleString.h"
        if (m_iChargeAnimation != 0) {
#include "game/ALocaleString.h"
            StopAttack();
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iCharging = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pEnemyClass;
#include "game/ALocaleString.h"
    if (a_pOther != TNULL && (pEnemyClass = &AEnemy::ms_oClass, a_pOther->GetClass()->IsA(pEnemyClass))) {
#include "game/ALocaleString.h"
        AEnemy &rEnemy = static_cast<AEnemy &>(*a_pOther);
#include "game/ALocaleString.h"
        rEnemy.OnPlayerAttack(this, m_iWeapon);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    Attack(a_iCharged);
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 174.
#include "game/ALocaleString.h"
void APlayerEntity::ResetCharge()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_fChargeTime = 0.0f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL APlayerEntity::CanAttack(TINT)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iAttackState != 1 && m_iShielding != 1 && m_iPullingLever == 0 && m_iPodUseStep == 0) {
#include "game/ALocaleString.h"
        switch (GetState()) {
#include "game/ALocaleString.h"
        case 0:
#include "game/ALocaleString.h"
        case 1:
#include "game/ALocaleString.h"
        case 2:
#include "game/ALocaleString.h"
        case 15:
#include "game/ALocaleString.h"
        case 16:
#include "game/ALocaleString.h"
            return 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 175.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::CanCharge()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (GetCurrentWeapon() != TNULL) {
#include "game/ALocaleString.h"
        if (HasEnergy(GetCurrentWeapon()->GetShotCost(1, 0)) == 1) {
#include "game/ALocaleString.h"
            return GetCurrentWeapon()->IsUnlocked();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::StruggleAgainstChains()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_pChains->Struggle();
#include "game/ALocaleString.h"
    if (m_pChains != TNULL) {
#include "game/ALocaleString.h"
        if (GetState() != 0x11) {
#include "game/ALocaleString.h"
            if (GetState() != 3) {
#include "game/ALocaleString.h"
                SetState(0x11, -1.0f);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 149: called every frame with 1 while the player is holding the
#include "game/ALocaleString.h"
// action button and with 0 otherwise.
#include "game/ALocaleString.h"
void APlayerEntity::UpdateAttackButton(TINT a_iReleased)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    const TFLOAT fMinCharge = 0.1f;
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter != TNULL) {
#include "game/ALocaleString.h"
        UpdatePossessedAttackButton(a_iReleased);
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (IsResized() != 0) {
#include "game/ALocaleString.h"
        if (a_iReleased == 0) {
#include "game/ALocaleString.h"
            TINT iReady = 0;
#include "game/ALocaleString.h"
            if (m_iGrowsBack != 0 && CanGrow() != 0) {
#include "game/ALocaleString.h"
                iReady = 1;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            if (iReady == 0) {
#include "game/ALocaleString.h"
                return;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            SetScale(1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iReleased != 0) {
#include "game/ALocaleString.h"
        if (m_iAttackPressIgnored != 0) {
#include "game/ALocaleString.h"
            if (m_iCharging == 1) {
#include "game/ALocaleString.h"
                StopAttack();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_iCharging != 0) {
#include "game/ALocaleString.h"
            m_iCharging = m_iAttackPressIgnored;
#include "game/ALocaleString.h"
            if (IsDead() == 0 && m_iAttackOnRelease == 1) {
#include "game/ALocaleString.h"
                PickTarget(m_fChargeTime > 1.2f);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_iAttackOnRelease == 0) {
#include "game/ALocaleString.h"
            m_iAttackOnRelease = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iChargeAnimation = 0;
#include "game/ALocaleString.h"
        m_fChargeTime = 0.0f;
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_iAttackPressIgnored = a_iReleased;
#include "game/ALocaleString.h"
    if (m_fTimeSinceAttackButton < fMinCharge || m_iShielding == 1) {
#include "game/ALocaleString.h"
        m_iAttackPressIgnored = 1;
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TINT iBusy = IsDead();
#include "game/ALocaleString.h"
    if (iBusy != 0) {
#include "game/ALocaleString.h"
        m_iAttackPressIgnored = 1;
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if ((m_oComponents.m_pMotor->IsOnGround() == 0 && m_oComponents.m_pMotor->FindGroundContact(0.5f, TNULL) == 0)
#include "game/ALocaleString.h"
        || GetState() == 0x8E) {
#include "game/ALocaleString.h"
        if (CanAirAttack() == 1) {
#include "game/ALocaleString.h"
            StartJumpAttack();
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (CanCharge() != 0) {
#include "game/ALocaleString.h"
            m_iCharging = 1;
#include "game/ALocaleString.h"
            m_fChargeTime = 0.0f;
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iAttackPressIgnored = 1;
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TFLOAT fZero = 0.0f;
#include "game/ALocaleString.h"
    m_fTimeSinceAttackButton = fZero;
#include "game/ALocaleString.h"
    if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        TFLOAT fReach = TMath::Max(m_vHeldOffset.x, m_vHeldOffset.z);
#include "game/ALocaleString.h"
        TINT iOut;
#include "game/ALocaleString.h"
        TVector4 vHit;
#include "game/ALocaleString.h"
        TVector4 vForward = GetFacing();
#include "game/ALocaleString.h"
        vForward.NormaliseXZ();
#include "game/ALocaleString.h"
        TVector4 vBomb = m_pHeldProp->GetCentre();
#include "game/ALocaleString.h"
        vBomb.y = m_pHeldProp->GetHalfSize()->y;
#include "game/ALocaleString.h"
        ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
#include "game/ALocaleString.h"
        if (pWorld->CollideSweptAABB(
#include "game/ALocaleString.h"
                m_pHeldProp->GetCentre(), *m_pHeldProp->GetHalfSize(), vForward, &fReach, &vHit, fZero, &iOut,
#include "game/ALocaleString.h"
                m_pCollision, TNULL, 0, m_pHeldProp->GetCollisionFlags(), 0x27) != TNULL) {
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (GetState() == 8) {
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        TClass *pAnimated = &AWorldPropAnimated::ms_oClass;
#include "game/ALocaleString.h"
        if (m_pHeldProp->GetClass()->IsA(pAnimated) != 1) {
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_pHeldProp->CanBeThrown() == 1) {
#include "game/ALocaleString.h"
            SetState(10, -1.0f);
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        ANTWorldEntity *pFound = FindTarget(9, 1);
#include "game/ALocaleString.h"
        TVector4 vFace;
#include "game/ALocaleString.h"
        if (pFound != TNULL) {
#include "game/ALocaleString.h"
            {
#include "game/ALocaleString.h"
                TVector4 vToFound = pFound->m_vTranslation - GetTranslation();
#include "game/ALocaleString.h"
                vFace = vToFound;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            vFace.NormaliseXZ();
#include "game/ALocaleString.h"
            TVector4 vAhead = GetFacing();
#include "game/ALocaleString.h"
            if (vFace.x * vAhead.x + vFace.z * vAhead.z < fZero) {
#include "game/ALocaleString.h"
                vFace = GetFacing();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            vFace = GetFacing();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (CanPlaceBomb(&vFace) == 1) {
#include "game/ALocaleString.h"
            SetState(9, -1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iAttackState == 1 || GetState() == 0x84) {
#include "game/ALocaleString.h"
        if (CanCharge() != 0) {
#include "game/ALocaleString.h"
            m_fChargeTime = fZero;
#include "game/ALocaleString.h"
            m_iCharging = 1;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iAttackPressIgnored = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        if (CanCharge() != 0) {
#include "game/ALocaleString.h"
            m_fChargeTime = fZero;
#include "game/ALocaleString.h"
            m_iCharging = 1;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            PickTarget(0);
#include "game/ALocaleString.h"
            m_iAttackPressIgnored = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 147: TTRUE when the player can use the weapon in hand: not aiming
#include "game/ALocaleString.h"
// (0x380), slot 94 off, the motor's slot 15 on, something left to pay with,
#include "game/ALocaleString.h"
// no prop held, not in the slot 42 state unless 0x52C and the base test
#include "game/ALocaleString.h"
// allow it, in a standing or running state, and the invulnerability shield
#include "game/ALocaleString.h"
// not up.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::CanUseWeapon()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iCharging == 1 || IsAttacking() == 1 || !m_oComponents.m_pMotor->IsOnGround() || IsEmpty() == TTRUE ||
#include "game/ALocaleString.h"
        m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (IsResized()) {
#include "game/ALocaleString.h"
        TBOOL bAllowed = TFALSE;
#include "game/ALocaleString.h"
        if (m_iGrowsBack != 0 && ANTCharEntity::CanGrow()) {
#include "game/ALocaleString.h"
            bAllowed = TTRUE;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (!bAllowed) {
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    switch (GetState()) {
#include "game/ALocaleString.h"
    case 0:
#include "game/ALocaleString.h"
    case 1:
#include "game/ALocaleString.h"
    case 2:
#include "game/ALocaleString.h"
    case 15:
#include "game/ALocaleString.h"
    case 16: {
#include "game/ALocaleString.h"
        TBOOL bResult = TFALSE;
#include "game/ALocaleString.h"
        if (m_pInvulnerability == TNULL || !m_pInvulnerability->IsUp()) {
#include "game/ALocaleString.h"
            bResult = TTRUE;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return bResult;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 150.
#include "game/ALocaleString.h"
TINT APlayerEntity::OnShieldButton(TINT a_iOn, TINT a_iRetry)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iOn == 1) {
#include "game/ALocaleString.h"
        if (m_iShielding == 0) {
#include "game/ALocaleString.h"
            m_iShieldQueued = 0;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            SetShielding(0);
#include "game/ALocaleString.h"
            SetState(2, -1.0f);
#include "game/ALocaleString.h"
            m_pShield->Lower();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else if (GetState() != 0x92 && m_iShielding == 0) {
#include "game/ALocaleString.h"
        if (CanUseWeapon() == 0) {
#include "game/ALocaleString.h"
            if (a_iRetry != 0) {
#include "game/ALocaleString.h"
                m_iShieldQueued = 1;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        SetState(0x92, -1.0f);
#include "game/ALocaleString.h"
        SetShielding(1);
#include "game/ALocaleString.h"
        m_pShield->Raise();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 165: picks the target for the weapon in hand (when it can pay for
#include "game/ALocaleString.h"
// a_iUnk's shot, else slot 185): the current one at 0x16C if it is still in
#include "game/ALocaleString.h"
// the behaviour's range (slot 25), within 60 degrees of the motor's facing,
#include "game/ALocaleString.h"
// not busy (slot 45) and a target (slot 52 or 47), else a new one (kind 5);
#include "game/ALocaleString.h"
// then slot 153 with it.
#include "game/ALocaleString.h"
void APlayerEntity::PickTarget(TINT a_iCharged)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (GetCurrentWeapon() != TNULL && !HasEnergy(GetCurrentWeapon()->GetShotCost(a_iCharged, 0))) {
#include "game/ALocaleString.h"
        SayOutOfEnergy();
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TFLOAT fMin;
#include "game/ALocaleString.h"
    TFLOAT fMax;
#include "game/ALocaleString.h"
    m_oComponents.m_pBehaviour->GetAttackRange(&fMin, &fMax);
#include "game/ALocaleString.h"
    if (m_pAttackTarget != TNULL) {
#include "game/ALocaleString.h"
        TVector4 vDirection = m_pAttackTarget->m_vTranslation - GetTranslation();
#include "game/ALocaleString.h"
        TFLOAT fDistance = vDirection.NormaliseXZ();
#include "game/ALocaleString.h"
        TFLOAT fDot = DotXZ(m_oComponents.m_pMotor->GetFacing(), vDirection);
#include "game/ALocaleString.h"
        if (fDistance > fMax || fDistance < fMin || fDot < 0.5f || m_pAttackTarget->IsDead() != 0 ||
#include "game/ALocaleString.h"
            (m_pAttackTarget->IsHostile() == 0 && m_pAttackTarget->IsAttackableProp() == 0)) {
#include "game/ALocaleString.h"
            m_pAttackTarget = FindTarget(5, 0);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_pAttackTarget = FindTarget(5, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TryAttack(a_iCharged, m_pAttackTarget);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 173: a_pEntity becomes the query's best target when it is closer (and,
#include "game/ALocaleString.h"
// unless it is a slot 51 target or a_iMode is 1, faced more) than the one so
#include "game/ALocaleString.h"
// far. a_iMode 1 also takes ignored entities but needs their boxes to touch;
#include "game/ALocaleString.h"
// a_iFlag 1 needs a clear line to it.
#include "game/ALocaleString.h"
// NonMatching: 7 words off. bIgnored and bAnyFacing swap registers (r24 and
#include "game/ALocaleString.h"
// r25); everything else matches. decomp-permuter only matched it by wrapping
#include "game/ALocaleString.h"
// `bIgnored = TTRUE` in a do-while(0), which makes GCC weight that variable
#include "game/ALocaleString.h"
// higher; no natural form found yet.
#include "game/ALocaleString.h"
void APlayerEntity::ConsiderTarget(ANTWorldEntity *a_pEntity, ATargetQuery *a_pQuery, TINT a_iMode, TINT a_iFlag)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (IsIgnored(a_pEntity) == TFALSE && a_iMode != 1)
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    TBOOL bIgnored = TFALSE;
#include "game/ALocaleString.h"
    if ((m_pEnemyBehaviour->IsTargetValid((ANTCharEntity *)a_pEntity) != 0 || a_pEntity->IsAttackableProp() ||
#include "game/ALocaleString.h"
         IgnoresTarget(a_pEntity) != 0) &&
#include "game/ALocaleString.h"
        !a_pEntity->CanBePickedUpBy(this)) {
#include "game/ALocaleString.h"
        bIgnored = TTRUE;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (!bIgnored && a_pQuery->m_iBestIgnored != 0 && a_iMode == 0)
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    if (a_iFlag == 1) {
#include "game/ALocaleString.h"
        TVector4 vPosition = GetEyePosition();
#include "game/ALocaleString.h"
        if (!HasLineOfSight(this, vPosition, a_pEntity, -1.0f))
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TVector4 vDirection = a_pEntity->GetTranslation() - GetTranslation();
#include "game/ALocaleString.h"
    TFLOAT fDistance = vDirection.NormaliseMag();
#include "game/ALocaleString.h"
    TFLOAT fDot = m_oComponents.m_pMotor->GetFacing().DotProduct3(vDirection);
#include "game/ALocaleString.h"
    TBOOL bAnyFacing = TFALSE;
#include "game/ALocaleString.h"
    if (a_pEntity->IsWater() == 1 || a_iMode == 1) {
#include "game/ALocaleString.h"
        bAnyFacing = TTRUE;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iMode == 1) {
#include "game/ALocaleString.h"
        if (fDistance >= a_pQuery->m_fRadius)
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        if (!AABBVsAABB(m_vTranslation, *GetHalfSize(), a_pEntity->m_vTranslation, *a_pEntity->GetHalfSize(), TNULL))
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
    } else if (fDistance < m_fEntityRadius + a_pEntity->m_fEntityRadius && fDistance < a_pQuery->m_fRadius) {
#include "game/ALocaleString.h"
        // Touching and in range: taken whatever the facing.
#include "game/ALocaleString.h"
        a_pQuery->m_fBestDot = fDot;
#include "game/ALocaleString.h"
        a_pQuery->m_fRadius = fDistance;
#include "game/ALocaleString.h"
        a_pQuery->m_pBest = a_pEntity;
#include "game/ALocaleString.h"
        a_pQuery->m_iBestIgnored = bIgnored;
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        if (!bAnyFacing && fDot <= a_pQuery->m_fBestDot)
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        if (fDistance >= a_pQuery->m_fRadius)
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    a_pQuery->m_fBestDot = fDot;
#include "game/ALocaleString.h"
    a_pQuery->m_fRadius = fDistance;
#include "game/ALocaleString.h"
    a_pQuery->m_pBest = a_pEntity;
#include "game/ALocaleString.h"
    a_pQuery->m_iBestIgnored = bIgnored;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 169: TTRUE if the player ignores a_pEntity (its behaviour says so,
#include "game/ALocaleString.h"
// slots 47, 48, 49, 172 or 40, water, snap-to points, zombies, or a slot 50
#include "game/ALocaleString.h"
// entity that is busy).
#include "game/ALocaleString.h"
TBOOL APlayerEntity::IsIgnored(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bIgnore = TFALSE;
#include "game/ALocaleString.h"
    TClass *pWater;
#include "game/ALocaleString.h"
    TClass *pSnapTo;
#include "game/ALocaleString.h"
    TClass *pZombie;
#include "game/ALocaleString.h"
    if (m_pEnemyBehaviour->IsTargetValid(static_cast<ANTCharEntity *>(a_pEntity)) != 0 ||
#include "game/ALocaleString.h"
        a_pEntity->IsAttackableProp() || a_pEntity->CanInteract() || a_pEntity->CanBePickedUpBy(this) ||
#include "game/ALocaleString.h"
        IgnoresTarget(a_pEntity) != 0 || a_pEntity->CanBeShrunk() != 0 ||
#include "game/ALocaleString.h"
        (pWater = &APropWater::ms_oClass, a_pEntity->GetClass()->IsA(pWater)) ||
#include "game/ALocaleString.h"
        (pSnapTo = &APropSnapTo::ms_oClass, a_pEntity->GetClass()->IsA(pSnapTo)) ||
#include "game/ALocaleString.h"
        (pZombie = &AZombieBase::ms_oClass, a_pEntity->GetClass()->IsA(pZombie)) ||
#include "game/ALocaleString.h"
        (a_pEntity->IsPlayer() != 0 && a_pEntity->IsDead() != 0)) {
#include "game/ALocaleString.h"
        bIgnore = TTRUE;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bIgnore;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 55.
#include "game/ALocaleString.h"
void APlayerEntity::UpdateAttachments()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        MoveCarriedBomb();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    MoveAttachments();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 11: the player's update.
#include "game/ALocaleString.h"
void APlayerEntity::Tick(TFLOAT a_fDeltaTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pLocationIcon != TNULL) {
#include "game/ALocaleString.h"
        TINT iVisible = 0;
#include "game/ALocaleString.h"
        if (!ASSeqController::ms_pSingleton->IsPlaying() && ACameraController::ms_pSingleton->m_iMode != 4)
#include "game/ALocaleString.h"
            iVisible = 1;
#include "game/ALocaleString.h"
        m_pLocationIcon->m_iEnabled = iVisible;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_pFollowPositions->UpdatePositions();
#include "game/ALocaleString.h"
    if (m_fActionDelay > 0.0f)
#include "game/ALocaleString.h"
        m_fActionDelay -= a_fDeltaTime;
#include "game/ALocaleString.h"
    UpdatePossession(a_fDeltaTime);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (IsDead() && GetState() != 0x83) {
#include "game/ALocaleString.h"
        if (m_pHudElement != TNULL)
#include "game/ALocaleString.h"
            m_pHudElement->ShowCharacterPicture();
#include "game/ALocaleString.h"
        ANickToonsWorldState::ms_pSingleton->StartPlayerHudFades(5);
#include "game/ALocaleString.h"
        ANickToonsWorldState::ms_pSingleton->ShowHUD();
#include "game/ALocaleString.h"
        FindComponent<AAISchedule>()->SetEnabled(1);
#include "game/ALocaleString.h"
        FindComponent<AAIBehaviour>()->SetEnabled(1);
#include "game/ALocaleString.h"
        FindComponent<AAINavigator>()->SetEnabled(1);
#include "game/ALocaleString.h"
        ResetComponents();
#include "game/ALocaleString.h"
        FindComponent<APlayerSchedule>()->StartSchedule(0x75);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (IsDead()) {
#include "game/ALocaleString.h"
        if (m_iWaitingToRespawn == 0) {
#include "game/ALocaleString.h"
            m_fRespawnTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fRespawnTime;
#include "game/ALocaleString.h"
            m_iWaitingToRespawn = 1;
#include "game/ALocaleString.h"
        } else if (m_fRespawnTime > 0.0f) {
#include "game/ALocaleString.h"
            m_fRespawnTime -= a_fDeltaTime;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_pPlayerMarker->ShowMarker(0);
#include "game/ALocaleString.h"
            Respawn(TNULL);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iCarryingBox == 1)
#include "game/ALocaleString.h"
        UpdateCarryBox(0);
#include "game/ALocaleString.h"
    m_fTimeSinceAttackButton += a_fDeltaTime;
#include "game/ALocaleString.h"
    if (m_iPendingLife != 0)
#include "game/ALocaleString.h"
        UpdatePendingLife(a_fDeltaTime);
#include "game/ALocaleString.h"
    if (m_iPendingEnergy != 0)
#include "game/ALocaleString.h"
        UpdatePendingEnergy(a_fDeltaTime);
#include "game/ALocaleString.h"
    if (IsAttacking())
#include "game/ALocaleString.h"
        UpdateAttackState();
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_iCharging != 0) {
#include "game/ALocaleString.h"
        m_fChargeTime += a_fDeltaTime;
#include "game/ALocaleString.h"
        if (m_iChargeAnimation == 0 && m_fChargeTime > 0.2f) {
#include "game/ALocaleString.h"
            TINT iResult;
#include "game/ALocaleString.h"
            if (m_iAttackState == 0 && GetState() != 0x84 &&
#include "game/ALocaleString.h"
                (iResult = m_oComponents.m_pMotor->FindGroundContact(0.5f, TNULL)) == 1 && !IsJumpState(GetState())) {
#include "game/ALocaleString.h"
                PlayChargeAnimation();
#include "game/ALocaleString.h"
                m_iChargeAnimation = iResult;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_fChargeTime = 0.0f;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_iChargeAnimation == 1) {
#include "game/ALocaleString.h"
            m_fChargeRumbleTime += a_fDeltaTime;
#include "game/ALocaleString.h"
            if (m_fChargeTime > 1.2f)
#include "game/ALocaleString.h"
                SetChargeRumble(1);
#include "game/ALocaleString.h"
            if (AGameplayData::ms_pSingleton->m_pGeneral->m_fChargeRumbleTime + 1.2f < m_fChargeRumbleTime)
#include "game/ALocaleString.h"
                SetChargeRumble(0);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        SetChargeRumble(0);
#include "game/ALocaleString.h"
        m_fChargeRumbleTime = 0.0f;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_iShielding != 0) {
#include "game/ALocaleString.h"
        FindComponent<AGndMotorComponent>()->SetMovementLocked(1);
#include "game/ALocaleString.h"
        m_pShield->Tick(a_fDeltaTime);
#include "game/ALocaleString.h"
        if (IsEmpty() == TTRUE)
#include "game/ALocaleString.h"
            OnShieldButton(1, 1);
#include "game/ALocaleString.h"
    } else if (m_iPendingEnergy == 0) {
#include "game/ALocaleString.h"
        if (m_iEnergy < g_pfPowerupData[4] * 100.0f) {
#include "game/ALocaleString.h"
            m_fRechargeTimer -= a_fDeltaTime;
#include "game/ALocaleString.h"
            if (m_iRecharging != 0 && m_fRechargeTimer < 0.0f) {
#include "game/ALocaleString.h"
                m_fRechargeTimer = g_pfPowerupData[5] * 0.01f + m_fRechargeTimer;
#include "game/ALocaleString.h"
                AddEnergy(1);
#include "game/ALocaleString.h"
            } else if (m_fRechargeTimer < -g_pfPowerupData[3]) {
#include "game/ALocaleString.h"
                m_iRecharging = 1;
#include "game/ALocaleString.h"
                m_fRechargeTimer = 0.0f;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else if (m_iRecharging != 0) {
#include "game/ALocaleString.h"
            m_iRecharging = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    TBOOL bUnk294 = m_iPendingLife != 0;
#include "game/ALocaleString.h"
    if (!bUnk294 && !IsDead()) {
#include "game/ALocaleString.h"
        if (m_iHealth < m_iMaxHealth * AHudData::ms_pSingleton->m_pBars->m_fLowEnergy) {
#include "game/ALocaleString.h"
            if (m_fLowHealthRumbleTime < AGameplayData::ms_pSingleton->m_pGeneral->m_fLowEnergyTime) {
#include "game/ALocaleString.h"
                m_fLowHealthRumbleTime += a_fDeltaTime;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_fLowHealthRumbleTime = 0.0f;
#include "game/ALocaleString.h"
                AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 2, 2, 3, 0);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            PlayVoiceCue();
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iLowHealthVoiceReady = 1;
#include "game/ALocaleString.h"
            m_fLowHealthRumbleTime = 0.0f;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_iQueuedVoice != -1) {
#include "game/ALocaleString.h"
        if (m_fQueuedVoiceTime > 0.0f) {
#include "game/ALocaleString.h"
            m_fQueuedVoiceTime -= a_fDeltaTime;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            ASoundManager *pSound = ASoundManager::ms_pSingleton;
#include "game/ALocaleString.h"
            if (!pSound->IsCueActive(m_iVoice)) {
#include "game/ALocaleString.h"
                m_iVoice = pSound->PlayCue3D(m_iQueuedVoice, m_vTranslation.AsVector3(), -1.0f);
#include "game/ALocaleString.h"
                pSound->SetCueCallback(m_iVoice, 1, VoiceEndedCallback, this);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            m_fQueuedVoiceTime = 0.0f;
#include "game/ALocaleString.h"
            m_iQueuedVoice = -1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_fInfiniteEnergyTime > 0.0f) {
#include "game/ALocaleString.h"
        m_fInfiniteEnergyTime -= a_fDeltaTime;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_fInfiniteEnergyTime = 0.0f;
#include "game/ALocaleString.h"
        if (SetInfiniteEnergy(0) == 1 && m_iPowerupEffect != 0) {
#include "game/ALocaleString.h"
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
#include "game/ALocaleString.h"
            m_iPowerupEffect = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_fDamageBoostTime > 0.0f) {
#include "game/ALocaleString.h"
        m_fDamageBoostTime -= a_fDeltaTime;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_fDamageBoostTime = 0.0f;
#include "game/ALocaleString.h"
        if (SetDamageBoost(0) == 1 && m_iPowerupEffect != 0) {
#include "game/ALocaleString.h"
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
#include "game/ALocaleString.h"
            m_iPowerupEffect = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_fInvulnerableTime > 0.0f) {
#include "game/ALocaleString.h"
        m_fInvulnerableTime -= a_fDeltaTime;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_fInvulnerableTime = 0.0f;
#include "game/ALocaleString.h"
        SetInvulnerable(0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_pRibbonEffect->Update(a_fDeltaTime);
#include "game/ALocaleString.h"
    m_pPlayerDizzyStars->Update(a_fDeltaTime);
#include "game/ALocaleString.h"
    if (m_iWalkFinished == 0)
#include "game/ALocaleString.h"
        UpdateWalkTo(a_fDeltaTime);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    TVector4 vRight = GetTransform().AsBasisVector4(BASISVECTOR_RIGHT);
#include "game/ALocaleString.h"
    ANTCharEntity::Tick(a_fDeltaTime);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (GetState() == 0x85) {
#include "game/ALocaleString.h"
        TVector4 vVelocity;
#include "game/ALocaleString.h"
        FindComponent<AGndMotorComponent>()->GetVelocity(vVelocity);
#include "game/ALocaleString.h"
        if (m_oComponents.m_pMotor->IsOnGround() || (m_oComponents.m_pMotor->IsGravityEnabled() && vVelocity.y <= 0.2f))
#include "game/ALocaleString.h"
            SetState(0x86, -1.0f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_iShieldQueued != 0 && GetState() != 0x92 && CanUseWeapon() == TTRUE) {
#include "game/ALocaleString.h"
        m_iShieldQueued = 0;
#include "game/ALocaleString.h"
        if (IsPlayerControlled() == TTRUE) {
#include "game/ALocaleString.h"
            SetState(0x92, -1.0f);
#include "game/ALocaleString.h"
            SetShielding(1);
#include "game/ALocaleString.h"
            m_pShield->Raise();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_iShielding != 0) {
#include "game/ALocaleString.h"
        TVector4 vForward = GetFacing();
#include "game/ALocaleString.h"
        TFLOAT fSide = vForward.x * vRight.x + vForward.z * vRight.z;
#include "game/ALocaleString.h"
        if (fSide < -0.01f) {
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendRight.m_oString);
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLp.m_oString);
#include "game/ALocaleString.h"
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendLeft.m_oString))
#include "game/ALocaleString.h"
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendLeft.m_oString);
#include "game/ALocaleString.h"
        } else if (fSide > 0.01f) {
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLeft.m_oString);
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLp.m_oString);
#include "game/ALocaleString.h"
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendRight.m_oString))
#include "game/ALocaleString.h"
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendRight.m_oString);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendRight.m_oString);
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityDefendLeft.m_oString);
#include "game/ALocaleString.h"
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendLp.m_oString))
#include "game/ALocaleString.h"
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendLp.m_oString);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_iTeamRespawning != 0) {
#include "game/ALocaleString.h"
        switch (m_iTeamRespawnStep) {
#include "game/ALocaleString.h"
        case 2:
#include "game/ALocaleString.h"
            ANickToonsWorldState::ms_pSingleton->m_fFade = 0.0f;
#include "game/ALocaleString.h"
            ANickToonsWorldState::ms_pSingleton->SetColourIndex(1);
#include "game/ALocaleString.h"
            ANickToonsWorldState::ms_pSingleton->m_iFadeMode = 2;
#include "game/ALocaleString.h"
            m_iTeamRespawnStep = 1;
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        case 0:
#include "game/ALocaleString.h"
            ANickToonsWorldState::ms_pSingleton->m_iFadeMode = 1;
#include "game/ALocaleString.h"
            m_iTeamRespawnStep = 2;
#include "game/ALocaleString.h"
            m_iTeamRespawning = 0;
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        case 1:
#include "game/ALocaleString.h"
            if (ANickToonsWorldState::ms_pSingleton->m_iFadeMode == 0) {
#include "game/ALocaleString.h"
                APropPlayerTeleport oTeleport;
#include "game/ALocaleString.h"
                oTeleport.SetRespawnPoint(APlayerManager::ms_pSingleton->m_vSpawnPosition);
#include "game/ALocaleString.h"
                oTeleport.TeleportAll();
#include "game/ALocaleString.h"
                APlayerManager::ms_pSingleton->RespawnDead();
#include "game/ALocaleString.h"
                m_iTeamRespawnStep = 0;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_fIdleVoiceDelay > 0.0f) {
#include "game/ALocaleString.h"
        m_fIdleVoiceDelay -= a_fDeltaTime;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        if (ShouldPlayIdleAnimation() == TTRUE && !ASSeqController::ms_pSingleton->IsPlaying())
#include "game/ALocaleString.h"
            OnIdleAnimation();
#include "game/ALocaleString.h"
        m_fIdleVoiceDelay = GetIdleDelay();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_fTimeSinceAttack > AGameplayData::ms_pSingleton->m_pGeneral->m_fAttackMemory)
#include "game/ALocaleString.h"
        SetCallingForHelp(1);
#include "game/ALocaleString.h"
    if (m_iPodUseStep != 0)
#include "game/ALocaleString.h"
        UpdatePodUse();
#include "game/ALocaleString.h"
    if (m_iPullingLever != 0) {
#include "game/ALocaleString.h"
        if (m_iPullingLever == 1) {
#include "game/ALocaleString.h"
            if (m_iWalkFinished == 1) {
#include "game/ALocaleString.h"
                if (m_iWalkReached != 0) {
#include "game/ALocaleString.h"
                    SetState(6, -1.0f);
#include "game/ALocaleString.h"
                    m_iPullingLever = 0;
#include "game/ALocaleString.h"
                } else {
#include "game/ALocaleString.h"
                    m_iPullingLever = 0;
#include "game/ALocaleString.h"
                    m_pLever = TNULL;
#include "game/ALocaleString.h"
                }
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iPullingLever = 0;
#include "game/ALocaleString.h"
            m_pLever = TNULL;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_fUnk4F4 > 0.0f)
#include "game/ALocaleString.h"
        m_fUnk4F4 -= a_fDeltaTime;
#include "game/ALocaleString.h"
    if (IsGuarded())
#include "game/ALocaleString.h"
        m_pInvulnerability->Tick(a_fDeltaTime);
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    for (T2DynamicVector<ATargetMarkers *>::Iterator oIt = m_pTargetMarkers->Begin(); oIt != m_pTargetMarkers->End(); ++oIt)
#include "game/ALocaleString.h"
        oIt.Value()->UpdateTargets();
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_pChains != TNULL) {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetMovementLocked(1);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetJumpDisabled(1);
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetJumpDisabled(0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_oComponents.GetActorComponent()->m_iEnabled == 0 && GetState() == 2 && m_iPlayingIdle == 0 && m_iAttackState == 0) {
#include "game/ALocaleString.h"
        m_fIdleTime += a_fDeltaTime;
#include "game/ALocaleString.h"
        if (m_fIdleTime > 10.0f) {
#include "game/ALocaleString.h"
            TINT iCount = GetNumIdleAnimations();
#include "game/ALocaleString.h"
            if (iCount > 0) {
#include "game/ALocaleString.h"
                TINT iPick = ARandom::ms_pSingleton->m_oRandom.GetInt(iCount);
#include "game/ALocaleString.h"
                m_iPlayingIdle = PlayIdleAnimation(iPick);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            m_fIdleTime = 0.0f;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else if (m_fIdleTime > 0.0f) {
#include "game/ALocaleString.h"
        m_fIdleTime = 0.0f;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (m_fQueuedJumpTime > 0.0f) {
#include "game/ALocaleString.h"
        TBOOL bResult = CanJumpAttack();
#include "game/ALocaleString.h"
        if (bResult == TTRUE) {
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->Jump(0);
#include "game/ALocaleString.h"
            m_iJumped = bResult;
#include "game/ALocaleString.h"
            m_fQueuedJumpTime = 0.0f;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_fQueuedJumpTime -= a_fDeltaTime;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (AWeaponManager::ms_pSingleton->GetCurrentSlot(m_iPlayerIndex) != m_iWeapon && CanSwitchWeapon() == TTRUE)
#include "game/ALocaleString.h"
        SetWeapon(AWeaponManager::ms_pSingleton->GetCurrentSlot(m_iPlayerIndex));
#include "game/ALocaleString.h"
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE)
#include "game/ALocaleString.h"
        m_pPlayerMarker->ShowMarker(0);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 141: the movement animation for the motor state (1 run, 0 walk,
#include "game/ALocaleString.h"
// 2 idle): "chained" while held by a walker's chains, the pickup ones while
#include "game/ALocaleString.h"
// carrying, else the plain ones; walk and run play at the motor's speed
#include "game/ALocaleString.h"
// ratio, at least 0.4.
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::SetChargeRumble(TINT a_iOn)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iOn == 1) {
#include "game/ALocaleString.h"
        if (m_iVibration == -1) {
#include "game/ALocaleString.h"
            m_iVibration = AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 2, 2, 4, 1);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else if (m_iVibration != -1) {
#include "game/ALocaleString.h"
        AVibrationManager::ms_pSingleton->Stop(m_iVibration);
#include "game/ALocaleString.h"
        m_iVibration = -1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Moves the carried bomb to the player's right hand ("ch_r_locator"), no
#include "game/ALocaleString.h"
// higher than the player's own position.
#include "game/ALocaleString.h"
void APlayerEntity::MoveCarriedBomb()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TINT iBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));
#include "game/ALocaleString.h"
    TMatrix44 oHand;
#include "game/ALocaleString.h"
    m_pAnimatable->GetModelRef()->GetBoneMatrix(iBone, oHand);
#include "game/ALocaleString.h"
    TMatrix44 oMatrix = GetTransform();
#include "game/ALocaleString.h"
    TVector3 vHand = oHand.GetTranslation3();
#include "game/ALocaleString.h"
    oMatrix.GetTranslation3() = vHand;
#include "game/ALocaleString.h"
    if (oMatrix.m_f42 > m_vTranslation.y)
#include "game/ALocaleString.h"
        oMatrix.m_f42 = m_vTranslation.y;
#include "game/ALocaleString.h"
    m_pHeldProp->SetMatrix(oMatrix);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Recomputes the box (centre at 0x370, half sizes at 0x360, offset at 0x350)
#include "game/ALocaleString.h"
// that the player's collision object takes while it carries a_pUnk320. The
#include "game/ALocaleString.h"
// box covers the player and the carried object.
#include "game/ALocaleString.h"
void APlayerEntity::UpdateCarryBox(TINT a_iUnk)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TVector4 vBase = GetTranslation() - TVector4(0.0f, m_vHeldOffset.y, 0.0f, 1.0f);
#include "game/ALocaleString.h"
    TVector4 vOffset = m_pHeldProp->GetCentre();
#include "game/ALocaleString.h"
    TVector4 vBox = *m_pHeldProp->GetHalfSize();
#include "game/ALocaleString.h"
    if (m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupEnd.m_oString)) {
#include "game/ALocaleString.h"
        vBox.Add(TVector4(0.1f, 0.1f, 0.1f, 1.0f));
#include "game/ALocaleString.h"
        vOffset = TVector4(0.0f, 0.0f, 0.35f, 1.0f);
#include "game/ALocaleString.h"
        vOffset.z += vBox.z;
#include "game/ALocaleString.h"
        TVector4 vForward = GetFacing();
#include "game/ALocaleString.h"
        TMatrix44 oMatrix;
#include "game/ALocaleString.h"
        oMatrix.LookAtDirection(vForward, TVector4::VEC_NEGY);
#include "game/ALocaleString.h"
        oMatrix.GetTranslation() = m_vTranslation;
#include "game/ALocaleString.h"
        TMatrix44::TransformVector(vOffset, oMatrix, vOffset);
#include "game/ALocaleString.h"
        vOffset.y -= vBox.y;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TVector4 vMax;
#include "game/ALocaleString.h"
    TVector4 vMin;
#include "game/ALocaleString.h"
    vMax.y = TMath::Min(vBase.y - m_vHeldOffset.y, vOffset.y - vBox.y);
#include "game/ALocaleString.h"
    vMin.y = TMath::Max(vBase.y + m_vHeldOffset.y, vOffset.y + vBox.y);
#include "game/ALocaleString.h"
    vMax.z = TMath::Max(vBase.z + m_vHeldOffset.z, vOffset.z + vBox.z);
#include "game/ALocaleString.h"
    vMin.z = TMath::Min(vBase.z - m_vHeldOffset.z, vOffset.z - vBox.z);
#include "game/ALocaleString.h"
    vMax.x = TMath::Max(vBase.x + m_vHeldOffset.x, vOffset.x + vBox.x);
#include "game/ALocaleString.h"
    vMin.x = TMath::Min(vBase.x - m_vHeldOffset.x, vOffset.x - vBox.x);
#include "game/ALocaleString.h"
    TVector4 vHalf = (vMax - vMin) / 2.0f;
#include "game/ALocaleString.h"
    TVector4 vCenter = vMin + vHalf;
#include "game/ALocaleString.h"
    vHalf.Abs4();
#include "game/ALocaleString.h"
    vCenter.w = 1.0f;
#include "game/ALocaleString.h"
    vHalf.w = 1.0f;
#include "game/ALocaleString.h"
    if (a_iUnk != 1
#include "game/ALocaleString.h"
        && ACollisionManager2::ms_pSingleton->CollideAABB(vCenter, &vHalf, m_pCollision, TNULL, 0, m_iCollisionFlags, 0x27) != TNULL) {
#include "game/ALocaleString.h"
        TVector4 vSum = vBase + m_vCarryBoxOffset;
#include "game/ALocaleString.h"
        m_vCollisionCentre = vSum;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_vHalfSize = vHalf;
#include "game/ALocaleString.h"
        m_vCollisionCentre = vCenter;
#include "game/ALocaleString.h"
        TVector4 vDelta = m_vCollisionCentre - vBase;
#include "game/ALocaleString.h"
        m_vCarryBoxOffset = vDelta;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    UpdateRadius();
#include "game/ALocaleString.h"
    m_pCollision->m_vHalfSize = m_vHalfSize;
#include "game/ALocaleString.h"
    m_pCollision->m_vCentre = m_vCollisionCentre;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 28.
#include "game/ALocaleString.h"
TVector4 *APlayerEntity::GetHalfSize()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iCarryingBox == 1) {
#include "game/ALocaleString.h"
        return &m_vHalfSize;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return &m_vEntityHalfSize;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 29.
#include "game/ALocaleString.h"
TVector4 APlayerEntity::GetCentre()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iCarryingBox == 1) {
#include "game/ALocaleString.h"
        return m_vCollisionCentre;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return ANTWorldEntity::GetCentre();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 14.
#include "game/ALocaleString.h"
void APlayerEntity::SetPosition(const TVector4 &a_rcPosition)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iCarryingBox == 1) {
#include "game/ALocaleString.h"
        TVector4 vOffset = m_vCollisionCentre - GetTranslation();
#include "game/ALocaleString.h"
        vOffset.y += m_vHalfSize.y;
#include "game/ALocaleString.h"
        TVector4 vNew = a_rcPosition - vOffset;
#include "game/ALocaleString.h"
        ANTWorldEntityAnimated::SetPosition(vNew);
#include "game/ALocaleString.h"
        UpdateCarryBox(0);
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        ANTWorldEntityAnimated::SetPosition(a_rcPosition);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::CreateMessageBox()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_pPlayerMarker = new APlayerMarkerHudElement((TINT)this);
#include "game/ALocaleString.h"
    AHudElementManager::ms_pSingleton->AddMessageBox(m_pPlayerMarker);
#include "game/ALocaleString.h"
    m_pPlayerMarker->ShowMarker(0);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 6: a sequence takes (a_iStart != 0) or gives back the player. A held prop is put
#include "game/ALocaleString.h"
// down where the player stands (a bomb goes back to the bomb manager, any
#include "game/ALocaleString.h"
// other prop gets its slot 18), else the player picks the prop up again;
#include "game/ALocaleString.h"
// then the collision flags, the model's offset, the HUD, the shield and the
#include "game/ALocaleString.h"
// hand effect are reset before ANTCharEntity's slot 6.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    StopAttack();
#include "game/ALocaleString.h"
    if (a_iStart == 1) {
#include "game/ALocaleString.h"
        if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
            m_iHoldingProp = 0;
#include "game/ALocaleString.h"
            m_iCarryingBox = 0;
#include "game/ALocaleString.h"
            m_pCollision->m_vHalfSize = m_vHeldOffset;
#include "game/ALocaleString.h"
            m_pCollision->m_vCentre = m_vTranslation;
#include "game/ALocaleString.h"
            TClass *pBomb = &APropBomb::ms_oClass;
#include "game/ALocaleString.h"
            if (m_pHeldProp->GetClass()->IsA(pBomb)) {
#include "game/ALocaleString.h"
                ABombManager::ms_pSingleton->ReturnBomb(m_pHeldProp);
#include "game/ALocaleString.h"
                m_pHeldProp = TNULL;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_pHeldProp->SetVisible(0);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else if (m_pHeldProp != TNULL) {
#include "game/ALocaleString.h"
            m_pHeldProp = TNULL;
#include "game/ALocaleString.h"
            m_pAnimatable->KillAllAnimations();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else if (m_pHeldProp != TNULL) {
#include "game/ALocaleString.h"
        m_iHoldingProp = 1;
#include "game/ALocaleString.h"
        m_iCarryingBox = 1;
#include "game/ALocaleString.h"
        m_pHeldProp->SetVisible(1);
#include "game/ALocaleString.h"
        SetWeaponVisible(0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x108;
#include "game/ALocaleString.h"
    m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
#include "game/ALocaleString.h"
    ResetPlayerState();
#include "game/ALocaleString.h"
    m_iCharging = 0;
#include "game/ALocaleString.h"
    if (m_pPlayerMarker != TNULL) {
#include "game/ALocaleString.h"
        m_pPlayerMarker->ShowMarker(a_iStart ^ 1);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_pShield->IsUp()) {
#include "game/ALocaleString.h"
        m_pShield->Lower();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    SetInvulnerable(0);
#include "game/ALocaleString.h"
    if (m_pPlayerDizzyStars->m_iShown != 0) {
#include "game/ALocaleString.h"
        m_pPlayerDizzyStars->Stop();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return ANTCharEntity::SetInSequence(a_iStart, a_pSeq, a_iActor);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 145: a_iUnk 1 hands the player to a human (the camera's key 5, the
#include "game/ALocaleString.h"
// player's own icon colour), else to the AI: the HUD element hides, a jump
#include "game/ALocaleString.h"
// attack stops, a possession ends, the AI walk starts, and a held prop is
#include "game/ALocaleString.h"
// put down in the first of g_iPutDownSteps directions around the player where
#include "game/ALocaleString.h"
// it fits (else dropped at the player's feet).
#include "game/ALocaleString.h"
void APlayerEntity::SetHumanControlled(TINT a_iControlled)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pShield != TNULL) {
#include "game/ALocaleString.h"
        m_pShield->Lower();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iShielding == 1) {
#include "game/ALocaleString.h"
        SetShielding(0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iControlled == 1) {
#include "game/ALocaleString.h"
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE) {
#include "game/ALocaleString.h"
            ANickToonsWorldState::ms_pSingleton->StartPlayerHudFades(5);
#include "game/ALocaleString.h"
            ANickToonsWorldState::ms_pSingleton->ShowHUD();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (GetPhasedOut() == 1) {
#include "game/ALocaleString.h"
            m_pCollision->m_iFlags = 0x10;
#include "game/ALocaleString.h"
            m_iCollisionFlags = 0xD0;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x188;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_pLocationIcon != TNULL) {
#include "game/ALocaleString.h"
            m_pLocationIcon->SetFrameColour(APlayerManager::ms_pSingleton->GetColour(m_iCharacterId));
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        if (m_pLocationIcon != TNULL) {
#include "game/ALocaleString.h"
            m_pLocationIcon->SetFrameColour(s_iIconColour);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE && m_pHudElement != TNULL) {
#include "game/ALocaleString.h"
            m_pHudElement->ShowCharacterPicture();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x88;
#include "game/ALocaleString.h"
        if (GetPhasedOut() == 1) {
#include "game/ALocaleString.h"
            m_pCollision->m_iFlags = 0x10;
#include "game/ALocaleString.h"
            m_iCollisionFlags = 0x1D0;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x180;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_iCharging != 0) {
#include "game/ALocaleString.h"
            StopAttack();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (GetState() == 0x85) {
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPlayerJumpAttackApex.m_oString);
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->SetGravityScale(1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_iPlayerIndex == 3 && m_iPossessionLocked == 0) {
#include "game/ALocaleString.h"
            EndPossession();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_iWalkFinished == 0) {
#include "game/ALocaleString.h"
            EndWalkTo();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iPodUseStep = 0;
#include "game/ALocaleString.h"
        m_iPullingLever = 0;
#include "game/ALocaleString.h"
        if (m_pHeldProp != TNULL) {
#include "game/ALocaleString.h"
            TVector4 vDirection = GetFacing();
#include "game/ALocaleString.h"
            TBOOL bPlaced = TFALSE;
#include "game/ALocaleString.h"
            vDirection.NormaliseXZ();
#include "game/ALocaleString.h"
            for (TINT i = 0; i < g_iPutDownSteps; i++) {
#include "game/ALocaleString.h"
                if (CanPlaceBomb(&vDirection)) {
#include "game/ALocaleString.h"
                    bPlaced = TTRUE;
#include "game/ALocaleString.h"
                    m_oComponents.m_pMotor->SetFacing(vDirection);
#include "game/ALocaleString.h"
                    SetFacingDirection(vDirection);
#include "game/ALocaleString.h"
                    SetState(9, -1.0f);
#include "game/ALocaleString.h"
                    break;
#include "game/ALocaleString.h"
                }
#include "game/ALocaleString.h"
                vDirection.RotateY(g_fTwoPi / (TFLOAT)g_iPutDownSteps);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            if (!bPlaced) {
#include "game/ALocaleString.h"
                APropBomb *pProp = m_pHeldProp;
#include "game/ALocaleString.h"
                ReleaseBomb(0);
#include "game/ALocaleString.h"
                SetWeaponVisible(1);
#include "game/ALocaleString.h"
                TVector4 vPosition = GetCentre();
#include "game/ALocaleString.h"
                vPosition.y -= GetHalfSize()->y + pProp->GetHalfSize()->y + g_fPutDownLift;
#include "game/ALocaleString.h"
                pProp->SetPosition(vPosition);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iShieldQueued = 0;
#include "game/ALocaleString.h"
        m_fQueuedJumpTime = 0.0f;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetFaceVelocity(1);
#include "game/ALocaleString.h"
    ANTCharEntity::SetPlayerControlled(a_iControlled);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::CreateHUD(TVector2 a_oPos, TVector2 a_oSize, TFLOAT a_f0, TFLOAT a_f1,
#include "game/ALocaleString.h"
                                TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    ACharacterHudElement *pElement = new ACharacterHudElement(this, a_oPos, a_oSize, a_f0, a_f1, a_f2, a_i4, a_i5, a_i6);
#include "game/ALocaleString.h"
    m_pHudElement = pElement;
#include "game/ALocaleString.h"
    AHudElementManager::ms_pSingleton->AddMessageBox(pElement);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::AddEnergy(TINT a_iEnergy)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TINT bBusy = 0;
#include "game/ALocaleString.h"
    if (m_iInfiniteEnergy != 0 || m_iFreeEnergy != 0 || g_iInfinitePower != 0) {
#include "game/ALocaleString.h"
        bBusy = 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (bBusy != 1 || a_iEnergy >= 0) {
#include "game/ALocaleString.h"
        m_iPendingEnergy += a_iEnergy;
#include "game/ALocaleString.h"
        if (a_iEnergy <= 0 && m_iRecharging == 1) {
#include "game/ALocaleString.h"
            m_iRecharging = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::UpdatePendingEnergy(TFLOAT a_fDeltaTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TINT bBusy = 0;
#include "game/ALocaleString.h"
    if (m_iInfiniteEnergy != 0 || m_iFreeEnergy != 0 || g_iInfinitePower != 0) {
#include "game/ALocaleString.h"
        bBusy = 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (bBusy == 1 && m_iPendingEnergy < 0) {
#include "game/ALocaleString.h"
        m_iPendingEnergy = 0;
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    // Every 0.01 seconds, move one step of the pending amount (0x2F4) into
#include "game/ALocaleString.h"
    // 0x2E4, then keep 0x2E4 within 0..100.
#include "game/ALocaleString.h"
    if (m_fPendingEnergyTimer < 0.0f || (m_fPendingEnergyTimer -= a_fDeltaTime) < 0.0f) {
#include "game/ALocaleString.h"
        m_fPendingEnergyTimer += 0.01f;
#include "game/ALocaleString.h"
        TINT iPending = m_iPendingEnergy;
#include "game/ALocaleString.h"
        if (iPending > 0) {
#include "game/ALocaleString.h"
            if (iPending < AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep) {
#include "game/ALocaleString.h"
                m_iEnergy += iPending;
#include "game/ALocaleString.h"
                m_iPendingEnergy = 0;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_iEnergy += AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
#include "game/ALocaleString.h"
                m_iPendingEnergy = iPending - AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else if (iPending < 0) {
#include "game/ALocaleString.h"
            if (iPending > -AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep) {
#include "game/ALocaleString.h"
                m_iEnergy += iPending;
#include "game/ALocaleString.h"
                m_iPendingEnergy = 0;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_iEnergy -= AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
#include "game/ALocaleString.h"
                m_iPendingEnergy = iPending + AGameplayData::ms_pSingleton->m_pHud->m_iEnergyStep;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iEnergy < 0)
#include "game/ALocaleString.h"
        m_iEnergy = 0;
#include "game/ALocaleString.h"
    if (m_iEnergy > 100)
#include "game/ALocaleString.h"
        m_iEnergy = 100;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL APlayerEntity::SetInfiniteEnergy(TINT a_iOn)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iOn != 1) {
#include "game/ALocaleString.h"
        m_fInfiniteEnergyTime = 0.0f;
#include "game/ALocaleString.h"
        if (m_iInfiniteEnergy == 1) {
#include "game/ALocaleString.h"
            m_iInfiniteEnergy = a_iOn;
#include "game/ALocaleString.h"
            return 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_fInfiniteEnergyTime = m_fInfiniteEnergyDuration;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_iInfiniteEnergy = a_iOn;
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL APlayerEntity::SetDamageBoost(TINT a_iOn)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_fDamageBoostTime = (a_iOn == 1) ? m_fDamageBoostDuration : 0.0f;
#include "game/ALocaleString.h"
    if (m_iDamageBoost == 1 && a_iOn == 0) {
#include "game/ALocaleString.h"
        m_iDamageBoost = a_iOn;
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_iDamageBoost = a_iOn;
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 133: the animation for the state a_iUnk (the pickup ones while a prop
#include "game/ALocaleString.h"
// is held at 0x340); others go to ANTCharEntity's.
#include "game/ALocaleString.h"
void APlayerEntity::PlayStateAnimation(TINT a_iState)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        switch (a_iState) {
#include "game/ALocaleString.h"
        case 2:
#include "game/ALocaleString.h"
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupIdle.m_oString))
#include "game/ALocaleString.h"
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupIdle.m_oString);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        case 0:
#include "game/ALocaleString.h"
        case 1:
#include "game/ALocaleString.h"
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupRun.m_oString))
#include "game/ALocaleString.h"
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        case 9:
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPickupRun.m_oString);
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupEnd.m_oString);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        case 10:
#include "game/ALocaleString.h"
            m_pAnimatable->StopAnimation(s_strAPlayerEntityPickupRun.m_oString);
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupThrow.m_oString);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        default:
#include "game/ALocaleString.h"
            ANTCharEntity::PlayStateAnimation(a_iState);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    switch (a_iState) {
#include "game/ALocaleString.h"
    case 0x84:
#include "game/ALocaleString.h"
        m_pAnimatable->StopAnimation(g_strWalkLp);
#include "game/ALocaleString.h"
        m_pAnimatable->StopAnimation(g_strRunLp);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x83:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDeathIdle.m_oString) &&
#include "game/ALocaleString.h"
            !m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDeathStart.m_oString))
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityDeathStart.m_oString);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 8:
#include "game/ALocaleString.h"
        m_pAnimatable->StopAnimation(g_strWalkLp);
#include "game/ALocaleString.h"
        m_pAnimatable->StopAnimation(g_strRunLp);
#include "game/ALocaleString.h"
        m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupStart.m_oString);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x92:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityDefendLp.m_oString))
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityDefendLp.m_oString);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x85:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPlayerJumpAttackApex.m_oString))
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPlayerJumpAttackApex.m_oString);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x86:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString)) {
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
#include "game/ALocaleString.h"
            FindAnimation(m_pAnimatable, s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0xF:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntitySkid.m_oString)) {
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntitySkid.m_oString);
#include "game/ALocaleString.h"
            AParticleManager::ms_pSingleton->StartEffect(g_strDustSkid, m_vTranslation, GetFacing(), TTRUE);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x10:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntitySkidTurn.m_oString)) {
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->SetFaceVelocity(0);
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntitySkidTurn.m_oString);
#include "game/ALocaleString.h"
            AParticleManager::ms_pSingleton->StartEffect(g_strDustSkid, m_vTranslation, GetFacing(), TTRUE);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 6:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityLeverPull.m_oString)) {
#include "game/ALocaleString.h"
            SetWeaponVisible(0);
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(s_strAPlayerEntityLeverPull.m_oString);
#include "game/ALocaleString.h"
            SetStateTimeOut(m_pAnimatable->GetAnimationDuration(s_strAPlayerEntityLeverPull.m_oString));
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x11:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(g_strChainedStruggle))
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(g_strChainedStruggle);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x12:
#include "game/ALocaleString.h"
        if (!m_pAnimatable->IsPlayingAnimation(g_strIdleLp))
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(g_strIdleLp);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    default:
#include "game/ALocaleString.h"
        ANTCharEntity::PlayStateAnimation(a_iState);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 25: the player's state change. State 0x85 starts the jump attack
#include "game/ALocaleString.h"
// (0x86 ends it, with the ribbon effect and a rumble), states 15 and 16
#include "game/ALocaleString.h"
// (skids) are refused while a prop is held, and state 9 (throwing) turns
#include "game/ALocaleString.h"
// the player to the nearest target in front.
#include "game/ALocaleString.h"
// NonMatching: 59 words off, all in the state 9 block: the original keeps
#include "game/ALocaleString.h"
// the facing fallback's temporary at 0x28 in r28 (and the state in r27);
#include "game/ALocaleString.h"
// here the two swap. decomp-permuter found nothing that keeps the meaning.
#include "game/ALocaleString.h"
void APlayerEntity::SetState(TINT a_iState, TFLOAT a_fTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iState != GetState() && a_iState == 0x83) {
#include "game/ALocaleString.h"
        OnDeath();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iShielding != 0) {
#include "game/ALocaleString.h"
        OnShieldButton(1, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iState == 0x85) {
#include "game/ALocaleString.h"
        const TFLOAT fSpeed = 7.0f;
#include "game/ALocaleString.h"
        m_fHoverTime = 0.25f;
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetGravityScale(fSpeed);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetGravityDisabled(1);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetMovementLocked(1);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB) {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetFaceVelocity(1);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if ((a_iState == 15 || a_iState == 16) && m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (!IsMoveState(a_iState) && !IsJumpState(a_iState) && a_iState != 2 && IsResized()) {
#include "game/ALocaleString.h"
        TBOOL bAllowed = TFALSE;
#include "game/ALocaleString.h"
        if (m_iGrowsBack != 0 && ANTCharEntity::CanGrow()) {
#include "game/ALocaleString.h"
            bAllowed = TTRUE;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (bAllowed) {
#include "game/ALocaleString.h"
            SetScale(1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iState == 0x86) {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetGravityScale(1.0f);
#include "game/ALocaleString.h"
        if (g_iRibbonShotCheat != 0) {
#include "game/ALocaleString.h"
            m_pRibbonEffect->StartShot(m_vTranslation, GetPhasedOut(), 3.0f);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_pRibbonEffect->StartShot(m_vTranslation, GetPhasedOut(), 1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 1, 2, 2, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iState == 9) {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->StopImmediate();
#include "game/ALocaleString.h"
        ANTWorldEntity *pTarget = FindTarget(9, 1);
#include "game/ALocaleString.h"
        // The second test shares the no-target path; the facing test's
#include "game/ALocaleString.h"
        // temporary lives until the end of the if statement, so the call in
#include "game/ALocaleString.h"
        // the else branch gets a new slot.
#include "game/ALocaleString.h"
        TVector4 vDirection;
#include "game/ALocaleString.h"
        if (pTarget != TNULL) {
#include "game/ALocaleString.h"
            vDirection = pTarget->m_vTranslation - GetTranslation();
#include "game/ALocaleString.h"
            vDirection.NormaliseXZ();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (pTarget != TNULL && DotXZ(vDirection, GetFacing()) > 0.0f) {
#include "game/ALocaleString.h"
            SetFacingDirection(vDirection);
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->SetFacing(vDirection);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->SetFacing(GetFacing());
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetFaceVelocity(0);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetSlidingDisabled(1);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    ANTCharEntity::SetState(a_iState, a_fTime);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL APlayerEntity::HasEnergy(TINT a_iCost)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult = 0;
#include "game/ALocaleString.h"
    if (m_iFreeEnergy != 0 || m_iInfiniteEnergy != 0 || g_iInfinitePower != 0 || m_iEnergy >= a_iCost) {
#include "game/ALocaleString.h"
        bResult = 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TINT ToggleInfiniteEnergy(TINT /*a_iValue*/)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    g_iInfinitePower ^= 1;
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The entity-search callbacks that APlayerEntity::FindTarget passes to the hash (the
#include "game/ALocaleString.h"
// target finder for each kind of target). Each holds the searching player
#include "game/ALocaleString.h"
// at 4, and answers whether an entity is a valid target. GCC writes their
#include "game/ALocaleString.h"
// inline functions after the static initialiser.
#include "game/ALocaleString.h"
class AInteractableCallback : public AEntityHashCallback {
#include "game/ALocaleString.h"
public:
#include "game/ALocaleString.h"
    AInteractableCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
#include "game/ALocaleString.h"
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
#include "game/ALocaleString.h"
    APlayerEntity *m_pPlayer; // 0x4
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
class AOtherPlayerCallback : public AEntityHashCallback {
#include "game/ALocaleString.h"
public:
#include "game/ALocaleString.h"
    AOtherPlayerCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
#include "game/ALocaleString.h"
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
#include "game/ALocaleString.h"
    APlayerEntity *m_pPlayer; // 0x4
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
class AWaterCallback : public AEntityHashCallback {
#include "game/ALocaleString.h"
public:
#include "game/ALocaleString.h"
    AWaterCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
#include "game/ALocaleString.h"
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
#include "game/ALocaleString.h"
    APlayerEntity *m_pPlayer; // 0x4
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
class AAnyTouchableCallback : public AEntityHashCallback {
#include "game/ALocaleString.h"
public:
#include "game/ALocaleString.h"
    AAnyTouchableCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
#include "game/ALocaleString.h"
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
#include "game/ALocaleString.h"
    APlayerEntity *m_pPlayer; // 0x4
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
class AHostileCallback : public AEntityHashCallback {
#include "game/ALocaleString.h"
public:
#include "game/ALocaleString.h"
    AHostileCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
#include "game/ALocaleString.h"
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
#include "game/ALocaleString.h"
    APlayerEntity *m_pPlayer; // 0x4
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
class AAttackablePropCallback : public AEntityHashCallback {
#include "game/ALocaleString.h"
public:
#include "game/ALocaleString.h"
    AAttackablePropCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
#include "game/ALocaleString.h"
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
#include "game/ALocaleString.h"
    APlayerEntity *m_pPlayer; // 0x4
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
class AWeaponTargetCallback : public AEntityHashCallback {
#include "game/ALocaleString.h"
public:
#include "game/ALocaleString.h"
    AWeaponTargetCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
#include "game/ALocaleString.h"
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
#include "game/ALocaleString.h"
    APlayerEntity *m_pPlayer; // 0x4
#include "game/ALocaleString.h"
};
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
#include "game/ASnapToCallback.h"
#include "game/ALocaleString.h"
#include "game/AEnemyInRangeCallbackPlayer.h"
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The inline callback functions.
#include "game/ALocaleString.h"
inline TBOOL AInteractableCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPlayer == a_pEntity) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pClass = &AAbilityPod::ms_oClass;
#include "game/ALocaleString.h"
    if (a_pEntity->GetClass()->IsA(pClass)) {
#include "game/ALocaleString.h"
        TBOOL bResult = 0;
#include "game/ALocaleString.h"
        AAbilityPod *pPod = static_cast<AAbilityPod *>(a_pEntity);
#include "game/ALocaleString.h"
        if (pPod->IsForAnyPlayer() == 1 || m_pPlayer->m_iPlayerIndex == pPod->m_iAbilityOwner) {
#include "game/ALocaleString.h"
            bResult = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return bResult;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return a_pEntity->CanInteract();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline TBOOL AOtherPlayerCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult;
#include "game/ALocaleString.h"
    if (m_pPlayer == a_pEntity) {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        bResult = a_pEntity->IsPlayer();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline TBOOL AWaterCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult;
#include "game/ALocaleString.h"
    if (m_pPlayer != a_pEntity) {
#include "game/ALocaleString.h"
        TClass *pClass = &APropWater::ms_oClass;
#include "game/ALocaleString.h"
        if (a_pEntity->GetClass()->IsA(pClass)) {
#include "game/ALocaleString.h"
            APropWater *pWater = static_cast<APropWater *>(a_pEntity);
#include "game/ALocaleString.h"
            bResult = 0;
#include "game/ALocaleString.h"
            if (pWater->m_iHasWater != 0) {
#include "game/ALocaleString.h"
                bResult = pWater->m_iFrozen == 0;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            bResult = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline TBOOL AAnyTouchableCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult;
#include "game/ALocaleString.h"
    if (m_pPlayer != a_pEntity) {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
        if (a_pEntity->CanInteract() != 0 || a_pEntity->IsA(&APropInteractable::ms_oClass) ||
#include "game/ALocaleString.h"
            a_pEntity->IsPlayer() != 0 || a_pEntity->IsHostile() != 0 || a_pEntity->IsWater() != 0 ||
#include "game/ALocaleString.h"
            a_pEntity->IsA(&APropDoor::ms_oClass)) {
#include "game/ALocaleString.h"
            bResult = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline TBOOL AHostileCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult;
#include "game/ALocaleString.h"
    TClass *pPlayer = &APlayerEntity::ms_oClass;
#include "game/ALocaleString.h"
    if (m_pPlayer->GetClass()->IsA(pPlayer) && m_pPlayer->m_pPossessedCharacter == a_pEntity) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_pPlayer != a_pEntity) {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
        if (a_pEntity->IsHostile() != 0) {
#include "game/ALocaleString.h"
            bResult = a_pEntity->IsDead() == 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline TBOOL AAttackablePropCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult;
#include "game/ALocaleString.h"
    if (m_pPlayer != a_pEntity) {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
        if (a_pEntity->IsAttackableProp() != 0) {
#include "game/ALocaleString.h"
            bResult = a_pEntity->IsDead() == 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline TBOOL AWeaponTargetCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult;
#include "game/ALocaleString.h"
    if (m_pPlayer != a_pEntity) {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
        if (a_pEntity->IsHostile() != 0 || a_pEntity->IsAttackableProp() != 0 || a_pEntity->CanInteract() != 0) {
#include "game/ALocaleString.h"
            bResult = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
inline TBOOL ASnapToCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bResult;
#include "game/ALocaleString.h"
    if (a_pEntity == m_pPlayer) {
#include "game/ALocaleString.h"
        bResult = 0;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        TClass *pClass = &APropSnapTo::ms_oClass;
#include "game/ALocaleString.h"
        bResult = a_pEntity->GetClass()->IsA(pClass);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return bResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The enemies the player's search ability may pick (kind 7 of the target
#include "game/ALocaleString.h"
// finder): in range, alive and not a boss, or a jellyfish harvester that
#include "game/ALocaleString.h"
// is open.
#include "game/ALocaleString.h"
inline TBOOL AEnemyInRangeCallback::Accept(ANTWorldEntity *a_pEntity)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TFLOAT fZ = m_pPlayer->m_vTranslation.z - a_pEntity->m_vTranslation.z;
#include "game/ALocaleString.h"
    TFLOAT fX = m_pPlayer->m_vTranslation.x - a_pEntity->m_vTranslation.x;
#include "game/ALocaleString.h"
    TFLOAT fDistance = sqrtf(fX * fX + fZ * fZ) - a_pEntity->m_fEntityRadius;
#include "game/ALocaleString.h"
    if (AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkRange < fDistance || m_pPlayer == a_pEntity) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TClass *pEnemy = &AEnemy::ms_oClass;
#include "game/ALocaleString.h"
    if (a_pEntity->GetClass()->IsA(pEnemy)) {
#include "game/ALocaleString.h"
        ANTWorldEntity &rEntity = *a_pEntity;
#include "game/ALocaleString.h"
        AEnemy *pAsEnemy = static_cast<AEnemy *>(&rEntity);
#include "game/ALocaleString.h"
        if (pAsEnemy->IsDead() != 0)
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        TClass *pBoss = &AEnemyBoss::ms_oClass;
#include "game/ALocaleString.h"
        if (a_pEntity->GetClass()->IsA(pBoss)) {
#include "game/ALocaleString.h"
            TClass *pHarvester = &AJellyFishHarvester::ms_oClass;
#include "game/ALocaleString.h"
            if (a_pEntity->GetClass()->IsA(pHarvester))
#include "game/ALocaleString.h"
                return !a_pEntity->IsResizing();
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            if (pAsEnemy->IsKnockedDown())
#include "game/ALocaleString.h"
                return 1;
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        return a_pEntity->CanBeShrunk();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The target finder: kind 0 is the nearest object to use, 6 the nearest
#include "game/ALocaleString.h"
// grabbable one, 3 anything the player can touch, 5 and 10 a pickup (5
#include "game/ALocaleString.h"
// prefers the one the player faces), 1 a switch, 7 an enemy, 8 water, 9
#include "game/ALocaleString.h"
// a snap point. a_iMode goes on to slot 173, which scores each candidate.
#include "game/ALocaleString.h"
ANTWorldEntity *APlayerEntity::FindTarget(TINT a_iKind, TINT a_iMode)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TFLOAT fRadius = 2.0f;
#include "game/ALocaleString.h"
    TINT iFlag = 0;
#include "game/ALocaleString.h"
    if (IsResized() != 0) {
#include "game/ALocaleString.h"
        TINT iReady = 0;
#include "game/ALocaleString.h"
        if (m_iGrowsBack != 0 && CanGrow() != 0) {
#include "game/ALocaleString.h"
            iReady = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (iReady != 0) {
#include "game/ALocaleString.h"
            SetScale(1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TUINT32 uiCount = 0;
#include "game/ALocaleString.h"
    AEntityHashResult *pFound = TNULL;
#include "game/ALocaleString.h"
    if (a_iKind == 0) {
#include "game/ALocaleString.h"
        AInteractableCallback oCallback(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 6) {
#include "game/ALocaleString.h"
        AOtherPlayerCallback oCallback(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 3) {
#include "game/ALocaleString.h"
        AAnyTouchableCallback oCallback(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 5) {
#include "game/ALocaleString.h"
        TFLOAT fUnused = 0.0f;
#include "game/ALocaleString.h"
        TFLOAT fReach = 0.0f;
#include "game/ALocaleString.h"
        m_oComponents.m_pBehaviour->GetAttackRange(&fUnused, &fReach);
#include "game/ALocaleString.h"
        fRadius = fReach;
#include "game/ALocaleString.h"
        AHostileCallback oFirst(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oFirst, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
        if (uiCount != 0) {
#include "game/ALocaleString.h"
            ATargetQuery oQuery = { 0.5f, fRadius };
#include "game/ALocaleString.h"
            for (TUINT32 i = 0; i < uiCount; i++) {
#include "game/ALocaleString.h"
                ConsiderTarget(pFound[i].m_pEntity, &oQuery, a_iMode, 0);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            if (oQuery.m_pBest != TNULL) {
#include "game/ALocaleString.h"
                return oQuery.m_pBest;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (m_iWeapon == 0 && m_iPlayerIndex == 1) {
#include "game/ALocaleString.h"
            fRadius = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fTimmyTarget;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        AAttackablePropCallback oSecond(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oSecond, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 10) {
#include "game/ALocaleString.h"
        TFLOAT fUnused = 0.0f;
#include "game/ALocaleString.h"
        TFLOAT fReach = 0.0f;
#include "game/ALocaleString.h"
        m_oComponents.m_pBehaviour->GetAttackRange(&fUnused, &fReach);
#include "game/ALocaleString.h"
        fRadius = fReach;
#include "game/ALocaleString.h"
        AAttackablePropCallback oFirst(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oFirst, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
        if (uiCount != 0) {
#include "game/ALocaleString.h"
            ATargetQuery oQuery = { 0.5f, fRadius };
#include "game/ALocaleString.h"
            for (TUINT32 i = 0; i < uiCount; i++) {
#include "game/ALocaleString.h"
                ConsiderTarget(pFound[i].m_pEntity, &oQuery, a_iMode, 0);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            if (oQuery.m_pBest != TNULL) {
#include "game/ALocaleString.h"
                return oQuery.m_pBest;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        AHostileCallback oSecond(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oSecond, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 1) {
#include "game/ALocaleString.h"
        AWeaponTargetCallback oCallback(this);
#include "game/ALocaleString.h"
        TFLOAT fUnused = 0.0f;
#include "game/ALocaleString.h"
        TFLOAT fReach = 0.0f;
#include "game/ALocaleString.h"
        m_oComponents.m_pBehaviour->GetAttackRange(&fUnused, &fReach);
#include "game/ALocaleString.h"
        fRadius = fReach;
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 7) {
#include "game/ALocaleString.h"
        AEnemyInRangeCallback oCallback(this);
#include "game/ALocaleString.h"
        AWeaponTuning *pTuning = AGameplayData::ms_pSingleton->m_pWeapons;
#include "game/ALocaleString.h"
        iFlag = 1;
#include "game/ALocaleString.h"
        fRadius = pTuning->m_fShrinkRange + pTuning->m_fShrinkRangeExtra;
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 8) {
#include "game/ALocaleString.h"
        AWaterCallback oCallback(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_iKind == 9) {
#include "game/ALocaleString.h"
        fRadius = 20.0f;
#include "game/ALocaleString.h"
        ASnapToCallback oCallback(this);
#include "game/ALocaleString.h"
        pFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (uiCount != 0) {
#include "game/ALocaleString.h"
        ATargetQuery oQuery = { 0.5f, fRadius };
#include "game/ALocaleString.h"
        if (uiCount > 1) {
#include "game/ALocaleString.h"
            TUnk7F076240List oResults(&g_oGlobalAllocator, uiCount, 0);
#include "game/ALocaleString.h"
            PushRefs((ASortedRef *)pFound, uiCount, &oResults);
#include "game/ALocaleString.h"
            for (TINT i = 0; i < oResults.Size(); i++)
#include "game/ALocaleString.h"
                ConsiderTarget((ANTWorldEntity *)oResults.At(i)->m_pObject, &oQuery, a_iMode, iFlag);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            ConsiderTarget(pFound[0].m_pEntity, &oQuery, a_iMode, iFlag);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return oQuery.m_pBest;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return TNULL;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 33: an entity (a pickup, an enemy...) tells the player what it did
#include "game/ALocaleString.h"
// to it. a_pUnk is the other entity's TObject part.
#include "game/ALocaleString.h"
void APlayerEntity::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_oComponents.m_pActorComponent->m_iEnabled == 1) {
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TObject &rObject = *static_cast<TObject *>(a_pSender);
#include "game/ALocaleString.h"
    switch (a_iMessage) {
#include "game/ALocaleString.h"
    case 4:
#include "game/ALocaleString.h"
    case 0x6F:
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    case 0x68:
#include "game/ALocaleString.h"
        if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
            APropBomb *pBomb = m_pHeldProp;
#include "game/ALocaleString.h"
            ReleaseBomb(0);
#include "game/ALocaleString.h"
            SetWeaponVisible(1);
#include "game/ALocaleString.h"
            pBomb->HandleMessage(a_pSender, 0x68, a_pPosition);
#include "game/ALocaleString.h"
            PlayStateAnimation(2);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 5:
#include "game/ALocaleString.h"
        Shrink(1);
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    case 0x65:
#include "game/ALocaleString.h"
        Shrink(0);
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    case 0x84:
#include "game/ALocaleString.h"
        Respawn(&static_cast<ANTWorldEntity &>(rObject));
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x79: {
#include "game/ALocaleString.h"
        APickup2 *pPickup = static_cast<APickup2 *>(&rObject);
#include "game/ALocaleString.h"
        AddLife(pPickup->GetAmount());
#include "game/ALocaleString.h"
        for (TINT i = 0; i <= 3; i++) {
#include "game/ALocaleString.h"
            if (i != m_iPlayerIndex) {
#include "game/ALocaleString.h"
                APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
#include "game/ALocaleString.h"
                if (pPlayer->IsDead() == 0) {
#include "game/ALocaleString.h"
                    pPlayer->AddLife(5);
#include "game/ALocaleString.h"
                }
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        APowerupEffectManager::ms_pSingleton->StartEffect(4, this);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 0x77: {
#include "game/ALocaleString.h"
        APickup2 *pPickup = static_cast<APickup2 *>(&rObject);
#include "game/ALocaleString.h"
        AddLife(pPickup->GetAmount());
#include "game/ALocaleString.h"
        for (TINT i = 0; i <= 3; i++) {
#include "game/ALocaleString.h"
            if (i != m_iPlayerIndex) {
#include "game/ALocaleString.h"
                APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
#include "game/ALocaleString.h"
                if (pPlayer->IsDead() == 0) {
#include "game/ALocaleString.h"
                    pPlayer->AddLife(0x19);
#include "game/ALocaleString.h"
                }
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        APowerupEffectManager::ms_pSingleton->StartEffect(0xA, this);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 0x7A: {
#include "game/ALocaleString.h"
        APickup2 *pPickup = static_cast<APickup2 *>(&rObject);
#include "game/ALocaleString.h"
        AddEnergy(pPickup->GetAmount());
#include "game/ALocaleString.h"
        for (TINT i = 0; i <= 3; i++) {
#include "game/ALocaleString.h"
            if (i != m_iPlayerIndex) {
#include "game/ALocaleString.h"
                APlayerManager::ms_pSingleton->GetPlayer(i)->AddEnergy(5);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        APowerupEffectManager::ms_pSingleton->StartEffect(6, this);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 0x78: {
#include "game/ALocaleString.h"
        APickup2 *pPickup = static_cast<APickup2 *>(&rObject);
#include "game/ALocaleString.h"
        AddEnergy(pPickup->GetAmount());
#include "game/ALocaleString.h"
        for (TINT i = 0; i <= 3; i++) {
#include "game/ALocaleString.h"
            if (i != m_iPlayerIndex) {
#include "game/ALocaleString.h"
                APlayerManager::ms_pSingleton->GetPlayer(i)->AddEnergy(0x19);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        APowerupEffectManager::ms_pSingleton->StartEffect(0xB, this);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 0x7C:
#include "game/ALocaleString.h"
    case 0x7D:
#include "game/ALocaleString.h"
    case 0x7E: {
#include "game/ALocaleString.h"
        APickup2 *pPickup = static_cast<APickup2 *>(&rObject);
#include "game/ALocaleString.h"
        ATokenManager *pCounters = ATokenManager::ms_pSingleton;
#include "game/ALocaleString.h"
        ATaggedText *pText = &m_oMessage;
#include "game/ALocaleString.h"
        TINT iPlayer = m_iCharacterId;
#include "game/ALocaleString.h"
        pCounters->AddTokens(iPlayer, pPickup->GetAmount());
#include "game/ALocaleString.h"
        {
#include "game/ALocaleString.h"
            PPropertyValue oValue(ATokenManager::ms_pSingleton->GetTokens(m_iCharacterId));
#include "game/ALocaleString.h"
            FormatTags(pText->m_wszText, 0x40, ALocaleString::ANickTokens_LevelThreeLeft, oValue);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_pPlayerMarker->SetMarkerText(pText->m_wszText);
#include "game/ALocaleString.h"
        m_pPlayerMarker->FlashText();
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 0x82: {
#include "game/ALocaleString.h"
        APickup2 *pPickup = static_cast<APickup2 *>(&rObject);
#include "game/ALocaleString.h"
        ALivesManager *pLives = ALivesManager::ms_pSingleton;
#include "game/ALocaleString.h"
        pLives->AddLives(pPickup->GetAmount());
#include "game/ALocaleString.h"
        AExplosionEffect *pEffect;
#include "game/ALocaleString.h"
        {
#include "game/ALocaleString.h"
            AExplosionManager *pEffects = AExplosionManager::ms_pSingleton;
#include "game/ALocaleString.h"
            TVector4 vPosition = GetCentre();
#include "game/ALocaleString.h"
            TString8 strEmpty("");
#include "game/ALocaleString.h"
            TString8 strEffect("fx_lifepickupeffect");
#include "game/ALocaleString.h"
            TVector4 vColour(0.52f, 0.96f, 0.0f, 1.0f);
#include "game/ALocaleString.h"
            pEffect = pEffects->StartExplosion(vPosition, *(const TPString8 *)TNULL, *(const TPString8 *)TNULL,
#include "game/ALocaleString.h"
                                            strEmpty, strEffect, -1, vColour, 0, 0.6f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (pEffect != TNULL) {
#include "game/ALocaleString.h"
            pEffect->SetFollowed(this);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 0x80:
#include "game/ALocaleString.h"
        SetInvulnerable(1);
#include "game/ALocaleString.h"
        APowerupEffectManager::ms_pSingleton->StartEffect(8, this);
#include "game/ALocaleString.h"
        if (m_iPowerupEffect != 0) {
#include "game/ALocaleString.h"
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
#include "game/ALocaleString.h"
            m_iPowerupEffect = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iPowerupEffect = (TINT)APowerupEffectManager::ms_pSingleton->StartEffect(3, this);
#include "game/ALocaleString.h"
        AGlowManager::ms_pSingleton->StartRing(this, 3, 0);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x7F:
#include "game/ALocaleString.h"
        SetInfiniteEnergy(1);
#include "game/ALocaleString.h"
        AddEnergy(0x64);
#include "game/ALocaleString.h"
        APowerupEffectManager::ms_pSingleton->StartEffect(9, this);
#include "game/ALocaleString.h"
        if (m_iPowerupEffect != 0) {
#include "game/ALocaleString.h"
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
#include "game/ALocaleString.h"
            m_iPowerupEffect = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iPowerupEffect = (TINT)APowerupEffectManager::ms_pSingleton->StartEffect(2, this);
#include "game/ALocaleString.h"
        AGlowManager::ms_pSingleton->StartRing(this, 3, 0);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x81:
#include "game/ALocaleString.h"
        SetDamageBoost(1);
#include "game/ALocaleString.h"
        APowerupEffectManager::ms_pSingleton->StartEffect(7, this);
#include "game/ALocaleString.h"
        if (m_iPowerupEffect != 0) {
#include "game/ALocaleString.h"
            ((APowerupEffect *)m_iPowerupEffect)->Stop();
#include "game/ALocaleString.h"
            m_iPowerupEffect = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iPowerupEffect = (TINT)APowerupEffectManager::ms_pSingleton->StartEffect(1, this);
#include "game/ALocaleString.h"
        AGlowManager::ms_pSingleton->StartRing(this, 3, 0);
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 0x5D:
#include "game/ALocaleString.h"
        if (m_iHoldingProp == 0 || m_pHeldProp != TNULL) {
#include "game/ALocaleString.h"
            SpawnAndPossess();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (IsPickupMessage(a_iMessage) != 0) {
#include "game/ALocaleString.h"
        ANickToonsWorldState::ms_pSingleton->StartPlayerHudFades(5);
#include "game/ALocaleString.h"
        ANickToonsWorldState::ms_pSingleton->ShowHUD();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (IsEnemyAttack(a_iMessage) != 0) {
#include "game/ALocaleString.h"
        if (m_pChains != TNULL) {
#include "game/ALocaleString.h"
            AWalkerChains *pWalker = m_pChains;
#include "game/ALocaleString.h"
            TBOOL bActive = pWalker->m_iChainState != 0;
#include "game/ALocaleString.h"
            if (bActive) {
#include "game/ALocaleString.h"
                pWalker->Break();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            SetChains(0);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iPodUseStep == 0 && m_iPullingLever == 0) {
#include "game/ALocaleString.h"
        if (GetState() != 6
#include "game/ALocaleString.h"
            && (m_iInDeathZone == 0 || IsGuarded() == 0
#include "game/ALocaleString.h"
                || (IsEnemyAttack(a_iMessage) == 0 && IsPropAttack(a_iMessage) == 0))) {
#include "game/ALocaleString.h"
            ANTCharEntity::HandleMessage(a_pSender, a_iMessage, a_pPosition);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 138: the player's animation breakpoints.
#include "game/ALocaleString.h"
void APlayerEntity::OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pBreakpoint);
#include "game/ALocaleString.h"
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (pFrame->GetClass() == pClass) {
#include "game/ALocaleString.h"
        if (pFrame->m_strName == s_strAPlayerEntityTouchObject.m_oString) {
#include "game/ALocaleString.h"
            if (m_pHeldProp != TNULL) {
#include "game/ALocaleString.h"
                m_iHoldingProp = 1;
#include "game/ALocaleString.h"
                MoveCarriedBomb();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else if (pFrame->m_strName == s_strAPlayerEntityReleaseObject.m_oString) {
#include "game/ALocaleString.h"
            if (m_iHoldingProp == 1)
#include "game/ALocaleString.h"
                ReleaseBomb(m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupThrow.m_oString));
#include "game/ALocaleString.h"
        } else if (pFrame->m_strName == s_strAPlayerEntityAllowRotation.m_oString) {
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->SetFaceVelocity(1);
#include "game/ALocaleString.h"
        } else if (pFrame->m_strName == s_strAPlayerEntityEndJumpAttack.m_oString) {
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->SetMovementLocked(0);
#include "game/ALocaleString.h"
            m_fHoverTime = 0.0f;
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->SetGravityDisabled(0);
#include "game/ALocaleString.h"
            SetState(2, -1.0f);
#include "game/ALocaleString.h"
        } else if (pFrame->m_strName == s_strAPlayerEntityActivateLever.m_oString) {
#include "game/ALocaleString.h"
            m_pLever->HandleMessage(static_cast<TObject *>(this), 0x71, TNULL);
#include "game/ALocaleString.h"
            m_pLever = TNULL;
#include "game/ALocaleString.h"
        } else if (pFrame->m_strName == s_strAPlayerEntityJumpButtonTest.m_oString) {
#include "game/ALocaleString.h"
        } else if (pFrame->m_strName == s_strAPlayerEntityShakeCamera.m_oString) {
#include "game/ALocaleString.h"
            ACameraController::ms_pSingleton->AddShake(2, 0.1f, 0.4f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::UpdateStateAnimation(TFLOAT a_fDeltaTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AMotorComponent *pMotor = m_oComponents.m_pMotor;
#include "game/ALocaleString.h"
    switch (GetState()) {
#include "game/ALocaleString.h"
    case 1: {
#include "game/ALocaleString.h"
        AToshiAnimationRef *pAnim;
#include "game/ALocaleString.h"
        if (m_pChains != TNULL) {
#include "game/ALocaleString.h"
            pAnim = FindPlayingAnimation(this, g_strChained);
#include "game/ALocaleString.h"
            if (pAnim == TNULL)
#include "game/ALocaleString.h"
                pAnim = m_pAnimatable->PlayAnimation(g_strChained);
#include "game/ALocaleString.h"
        } else if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
            pAnim = FindPlayingAnimation(this, s_strAPlayerEntityPickupRun.m_oString);
#include "game/ALocaleString.h"
            if (pAnim == TNULL)
#include "game/ALocaleString.h"
                pAnim = m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            pAnim = FindPlayingAnimation(this, g_strRunLp);
#include "game/ALocaleString.h"
            if (pAnim == TNULL)
#include "game/ALocaleString.h"
                pAnim = m_pAnimatable->PlayAnimation(g_strRunLp);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (pAnim != TNULL) {
#include "game/ALocaleString.h"
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
#include "game/ALocaleString.h"
            pAnim->SetSpeed(TMath::Max(fRatio, g_fMinPlayerRunAnimSpeed));
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 0: {
#include "game/ALocaleString.h"
        AToshiAnimationRef *pAnim;
#include "game/ALocaleString.h"
        if (m_pChains != TNULL) {
#include "game/ALocaleString.h"
            pAnim = FindPlayingAnimation(this, g_strChained);
#include "game/ALocaleString.h"
            if (pAnim == TNULL)
#include "game/ALocaleString.h"
                pAnim = m_pAnimatable->PlayAnimation(g_strChained);
#include "game/ALocaleString.h"
        } else if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
            pAnim = FindPlayingAnimation(this, s_strAPlayerEntityPickupRun.m_oString);
#include "game/ALocaleString.h"
            if (pAnim == TNULL)
#include "game/ALocaleString.h"
                pAnim = m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            pAnim = FindPlayingAnimation(this, g_strWalkLp);
#include "game/ALocaleString.h"
            if (pAnim == TNULL)
#include "game/ALocaleString.h"
                pAnim = m_pAnimatable->PlayAnimation(g_strWalkLp);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (pAnim != TNULL) {
#include "game/ALocaleString.h"
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
#include "game/ALocaleString.h"
            pAnim->SetSpeed(TMath::Max(fRatio, g_fMinPlayerWalkAnimSpeed));
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    case 2:
#include "game/ALocaleString.h"
        if (m_pChains != TNULL) {
#include "game/ALocaleString.h"
            if (!m_pAnimatable->IsPlayingAnimation(g_strChained)) {
#include "game/ALocaleString.h"
                m_pAnimatable->PlayAnimation(g_strChained);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
            if (!m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupIdle.m_oString)) {
#include "game/ALocaleString.h"
                m_pAnimatable->PlayAnimation(s_strAPlayerEntityPickupIdle.m_oString);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else if (m_pAnimatable->m_oAnimations.GetMainAnimation() == TNULL) {
#include "game/ALocaleString.h"
            m_pAnimatable->PlayAnimation(g_strIdleLp);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 140: the player's animation ends. a_pBreakpoint is the animated
#include "game/ALocaleString.h"
// object (AJimmy reads it the same way). A knockdown gets up, a death start
#include "game/ALocaleString.h"
// idles and ends the game or the life, the jump attack and pickups finish,
#include "game/ALocaleString.h"
// skids stop, and a lever pull lets the lever go; other names go to
#include "game/ALocaleString.h"
// ANTCharEntity's.
#include "game/ALocaleString.h"
void APlayerEntity::OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AAnimatableObject *pAnim = a_pObject;
#include "game/ALocaleString.h"
    TBOOL bHandled = TFALSE;
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (a_pEvent->m_strName == s_strAPlayerEntityKnockdown.m_oString) {
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
        pAnim->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->StopImmediate();
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == s_strAPlayerEntityDeathStart.m_oString) {
#include "game/ALocaleString.h"
        pAnim->PlayAnimation(s_strAPlayerEntityDeathIdle.m_oString);
#include "game/ALocaleString.h"
        if (APlayerManager::ms_pSingleton->AreAllDead()) {
#include "game/ALocaleString.h"
            ANickToonsWorldState *pWorld = ANickToonsWorldState::ms_pSingleton;
#include "game/ALocaleString.h"
            pWorld->m_iUnk124 = m_iPlayerIndex;
#include "game/ALocaleString.h"
            pWorld->OnAllPlayersDead(APlayerManager::ms_pSingleton->m_apDevices[m_iPlayerIndex]);
#include "game/ALocaleString.h"
        } else if (ALivesManager::ms_pSingleton->IsOut() == 1) {
#include "game/ALocaleString.h"
            ANickToonsWorldState *pWorld = ANickToonsWorldState::ms_pSingleton;
#include "game/ALocaleString.h"
            pWorld->m_iUnk124 = m_iPlayerIndex;
#include "game/ALocaleString.h"
            pWorld->OnOutOfLives(APlayerManager::ms_pSingleton->m_apDevices[m_iPlayerIndex]);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == s_strAPlayerEntityPlayerJumpAttackEnd.m_oString) {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetMovementLocked(0);
#include "game/ALocaleString.h"
        m_fHoverTime = 0.0f;
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetGravityDisabled(0);
#include "game/ALocaleString.h"
        if (GetState() == 0x86) {
#include "game/ALocaleString.h"
            SetState(2, -1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == s_strAPlayerEntityPickupStart.m_oString) {
#include "game/ALocaleString.h"
        if (m_pHeldProp != TNULL) {
#include "game/ALocaleString.h"
            m_iHoldingProp = 1;
#include "game/ALocaleString.h"
            m_iCarryingBox = 1;
#include "game/ALocaleString.h"
            UpdateCarryBox(1);
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iHoldingProp = 0;
#include "game/ALocaleString.h"
            SetWeaponVisible(1);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        SetState(2, -1.0f);
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetMovementLocked(0);
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == s_strAPlayerEntityPickupThrow.m_oString ||
#include "game/ALocaleString.h"
               a_pEvent->m_strName == s_strAPlayerEntityPickupEnd.m_oString) {
#include "game/ALocaleString.h"
        SetState(2, -1.0f);
#include "game/ALocaleString.h"
        SetWeaponVisible(1);
#include "game/ALocaleString.h"
        if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
            ReleaseBomb(a_pEvent->m_strName == s_strAPlayerEntityPickupThrow.m_oString);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetFaceVelocity(1);
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetSlidingDisabled(0);
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == s_strAPlayerEntitySkid.m_oString) {
#include "game/ALocaleString.h"
        if (GetState() == 0xF) {
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->StopImmediate();
#include "game/ALocaleString.h"
            SetState(2, -1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == s_strAPlayerEntitySkidTurn.m_oString) {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetFaceVelocity(1);
#include "game/ALocaleString.h"
        if (GetState() == 0x10) {
#include "game/ALocaleString.h"
            SetState(1, -1.0f);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == s_strAPlayerEntityLeverPull.m_oString) {
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->SetFaceVelocity(1);
#include "game/ALocaleString.h"
        SetWeaponVisible(1);
#include "game/ALocaleString.h"
        m_pLever = TNULL;
#include "game/ALocaleString.h"
        bHandled = TTRUE;
#include "game/ALocaleString.h"
    } else if (a_pEvent->m_strName == g_strChainedStruggle) {
#include "game/ALocaleString.h"
        SetState(2, -1.0f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
    if (!bHandled) {
#include "game/ALocaleString.h"
        ANTCharEntity::OnAnimationEnd(a_pObject, a_pEvent);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 68: stops the player's motor and drops the carried prop.
#include "game/ALocaleString.h"
void APlayerEntity::StopActions(void *, TINT, const TVector4 *)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_fHoverTime = 0.0f;
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetGravityScale(1.0f);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetMovementLocked(0);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetGravityDisabled(0);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetSlidingDisabled(0);
#include "game/ALocaleString.h"
    StopAttack();
#include "game/ALocaleString.h"
    if (m_pHeldProp != TNULL && m_iHoldingProp == 0) {
#include "game/ALocaleString.h"
        TBOOL bPickup = m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityPickupStart.m_oString);
#include "game/ALocaleString.h"
        if (!bPickup) {
#include "game/ALocaleString.h"
            m_pHeldProp->OnReleased();
#include "game/ALocaleString.h"
            m_pHeldProp->SetHeldLook(0);
#include "game/ALocaleString.h"
            m_pHeldProp->m_pCollision->m_iFlags = ADefaultCollisionFlags::ms_iFlags;
#include "game/ALocaleString.h"
            m_pHeldProp = TNULL;
#include "game/ALocaleString.h"
            SetWeaponVisible(1);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Holds the walker's chains that caught this player; TNULL lets it go.
#include "game/ALocaleString.h"
void APlayerEntity::SetChains(AWalkerChains *a_pChains)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    StopAttack();
#include "game/ALocaleString.h"
    m_pChains = a_pChains;
#include "game/ALocaleString.h"
    if (a_pChains == TNULL) {
#include "game/ALocaleString.h"
        m_pAnimatable->StopAnimation(g_strChained);
#include "game/ALocaleString.h"
        m_pAnimatable->StopAnimation(g_strChainedStruggle);
#include "game/ALocaleString.h"
        m_oComponents.GetMotor()->SetMovementLocked(0);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The respawn: full health, the restart animation and the life pick-up
#include "game/ALocaleString.h"
// effect.
#include "game/ALocaleString.h"
void APlayerEntity::Respawn(ANTWorldEntity *a_pSender)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPlayerDizzyStars->m_iShown == 1)
#include "game/ALocaleString.h"
        m_pPlayerDizzyStars->Stop();
#include "game/ALocaleString.h"
    TINT iHealth = m_iMaxHealth * AGameplayData::ms_pSingleton->m_pGeneral->m_fRespawnHealth;
#include "game/ALocaleString.h"
    AddLife(iHealth - (m_iHealth + m_iPendingLife));
#include "game/ALocaleString.h"
    ANickToonsWorldState::ms_pSingleton->StartPlayerHudFades(5);
#include "game/ALocaleString.h"
    ANickToonsWorldState::ms_pSingleton->ShowHUD();
#include "game/ALocaleString.h"
    m_pAnimatable->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
#include "game/ALocaleString.h"
    AExplosionEffect *pEffect;
#include "game/ALocaleString.h"
    {
#include "game/ALocaleString.h"
        AExplosionManager *pEffects = AExplosionManager::ms_pSingleton;
#include "game/ALocaleString.h"
        TVector4 vPosition = GetCentre();
#include "game/ALocaleString.h"
        TString8 strEmpty("");
#include "game/ALocaleString.h"
        TString8 strEffect("fx_lifepickupeffect");
#include "game/ALocaleString.h"
        TVector4 vColour(0.52f, 0.96f, 0.0f, 1.0f);
#include "game/ALocaleString.h"
        pEffect = pEffects->StartExplosion(vPosition, *(const TPString8 *)TNULL, *(const TPString8 *)TNULL,
#include "game/ALocaleString.h"
                                        strEmpty, strEffect, -1, vColour, 0, 0.6f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    ASoundManager::ms_pSingleton->PlayCue(0xD);
#include "game/ALocaleString.h"
    if (pEffect != TNULL) {
#include "game/ALocaleString.h"
        pEffect->SetFollowed(this);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    DropTokens(a_pSender);
#include "game/ALocaleString.h"
    m_iWaitingToRespawn = 0;
#include "game/ALocaleString.h"
    m_fRespawnTime = 0.0f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The tokens a_pSender's player loses when it knocks this one out: they
#include "game/ALocaleString.h"
// drop around this player.
#include "game/ALocaleString.h"
void APlayerEntity::DropTokens(ANTWorldEntity *a_pSender)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_pSender == TNULL)
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    TINT iTokens = ATokenManager::ms_pSingleton->GetTokens(static_cast<APlayerEntity *>(a_pSender)->m_iCharacterId);
#include "game/ALocaleString.h"
    APickupTuning *pTokens = AGameplayData::ms_pSingleton->m_pPickups;
#include "game/ALocaleString.h"
    TINT iMin;
#include "game/ALocaleString.h"
    TINT iMax = (TINT)pTokens->m_iMaxDroppedTokens;
#include "game/ALocaleString.h"
    if (iTokens < iMax) {
#include "game/ALocaleString.h"
        iMin = iTokens / 2;
#include "game/ALocaleString.h"
        iMax = iTokens;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        iMin = pTokens->m_iMinDroppedTokens;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    iTokens = GetRandomInt(iMin, iMax);
#include "game/ALocaleString.h"
    ATokenManager::ms_pSingleton->RemoveTokens(static_cast<APlayerEntity *>(a_pSender)->m_iCharacterId, iTokens);
#include "game/ALocaleString.h"
    TVector4 vOffset;
#include "game/ALocaleString.h"
    for (TINT i = 0; i < iTokens; i++) {
#include "game/ALocaleString.h"
        ANTWorldEntity *pToken = ANTEntityManager::ms_pSingleton->CreateEntity(&APickupNickToken::ms_oClass);
#include "game/ALocaleString.h"
        pToken->SetMatrix(GetTransform());
#include "game/ALocaleString.h"
        pToken->SetPosition(GetTranslation() + TVector4::VEC_NEGY);
#include "game/ALocaleString.h"
        vOffset = GetRandomThrowVelocity(2, 7.0f, 7.0f, 4);
#include "game/ALocaleString.h"
        static_cast<APickupSolid *>(pToken)->Throw(this, vOffset);
#include "game/ALocaleString.h"
        static_cast<APickupSolid *>(pToken)->StartBlink();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 177: in a jump (states 0x14 and 0x16) with the vertical speed between -5 and 3.5.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::CanJumpAttack()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iShielding == 0 && IsAttacking() == 0 && m_pHeldProp == TNULL && m_iPodUseStep == 0 && m_iCharging == 0 &&
#include "game/ALocaleString.h"
        m_oComponents.GetMotor()->CanJump() != 0 &&
#include "game/ALocaleString.h"
        (m_oComponents.GetMotor()->GetJumpOverride().MagnitudeSq() > 0.0f ||
#include "game/ALocaleString.h"
         (GetState() != 0x14 && GetState() != 0x16)))
#include "game/ALocaleString.h"
        return TTRUE;
#include "game/ALocaleString.h"
    return TFALSE;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 46.
#include "game/ALocaleString.h"
void APlayerEntity::OnDeath()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPlayerDizzyStars->m_iShown == 0)
#include "game/ALocaleString.h"
        m_pPlayerDizzyStars->Start();
#include "game/ALocaleString.h"
    if (m_pChains != TNULL) {
#include "game/ALocaleString.h"
        m_pChains->Break();
#include "game/ALocaleString.h"
        m_pChains = TNULL;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        APropBomb *pBomb = m_pHeldProp;
#include "game/ALocaleString.h"
        ReleaseBomb(0);
#include "game/ALocaleString.h"
        TVector4 vPosition = GetCentre();
#include "game/ALocaleString.h"
        vPosition.y -= GetHalfSize()->y + pBomb->GetHalfSize()->y + g_fDropBombLift;
#include "game/ALocaleString.h"
        pBomb->SetPosition(vPosition);
#include "game/ALocaleString.h"
        SetWeaponVisible(1);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    ALivesManager::ms_pSingleton->RemoveLives(1);
#include "game/ALocaleString.h"
    PlaySpecialSound();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 151.
#include "game/ALocaleString.h"
void APlayerEntity::OnCommandButton(TINT a_iReleased)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iReleased == 0) {
#include "game/ALocaleString.h"
        m_iCommandHeld = 1;
#include "game/ALocaleString.h"
        m_fCommandHoldTime = 0.0f;
#include "game/ALocaleString.h"
    } else if (m_iCommandHeld != 0) {
#include "game/ALocaleString.h"
        m_iCommandHeld = 0;
#include "game/ALocaleString.h"
        if (m_fCommandHoldTime <= g_fCommandTapTime) {
#include "game/ALocaleString.h"
            CommandTeam();
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iUnk39C = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 152.
#include "game/ALocaleString.h"
void APlayerEntity::SwitchToPlayer(TINT a_iPlayer)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iPlayer != m_iPlayerIndex && a_iPlayer != 5) {
#include "game/ALocaleString.h"
        if (APlayerManager::ms_pSingleton->GetPlayer(a_iPlayer)->IsDead() != 1) {
#include "game/ALocaleString.h"
            m_iChosenPlayer = a_iPlayer;
#include "game/ALocaleString.h"
            if (APlayerManager::ms_pSingleton->HasChosen(a_iPlayer, m_iPlayerIndex) != 0) {
#include "game/ALocaleString.h"
                APlayerManager::ms_pSingleton->SetSwapChoice(a_iPlayer, m_iPlayerIndex);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 166 helper.
#include "game/ALocaleString.h"
void APlayerEntity::ResetCommandButton()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iChosenPlayer = 5;
#include "game/ALocaleString.h"
    m_iCommandHeld = 0;
#include "game/ALocaleString.h"
    m_fCommandHoldTime = 0.0f;
#include "game/ALocaleString.h"
    FindComponent<APlayerInputComponent>()->m_iCommandHeld = 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 166.
#include "game/ALocaleString.h"
void APlayerEntity::CommandTeam()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AGroundHit oHit;
#include "game/ALocaleString.h"
    if (m_oComponents.GetMotor()->FindGroundContact(0.2f, &oHit) && oHit.m_pHit != TNULL &&
#include "game/ALocaleString.h"
        (oHit.m_pHit->m_iOwnerKind == 1 || oHit.m_pHit->m_iOwnerKind == 2) &&
#include "game/ALocaleString.h"
        oHit.m_pHit->m_pOwner->IsExactly(&APropSeesaw::ms_oClass)) {
#include "game/ALocaleString.h"
        CommandUseSeesaw(SeesawOf(oHit.m_pHit->m_pOwner));
#include "game/ALocaleString.h"
    } else if (m_pAttackTarget != TNULL && m_pAttackTarget->IsHostile()) {
#include "game/ALocaleString.h"
        CommandAttackTarget();
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        CommandFollow();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Tells the behaviour of each target in m_pUnk51C about the entity at 0x16C.
#include "game/ALocaleString.h"
void APlayerEntity::CommandAttackTarget()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TINT iCount = m_pFollowPositions->GetNumFollowers();
#include "game/ALocaleString.h"
    for (TINT i = 0; i < iCount; i++) {
#include "game/ALocaleString.h"
        AFollowPosition *pEntries = m_pFollowPositions->m_aEntries;
#include "game/ALocaleString.h"
        pEntries[i].m_pTarget->m_oComponents.m_pBehaviour->OnAttackCommand((TINT)this, m_pAttackTarget);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Offers a_pSeesaw to the behaviour of each player not under AI until one takes it.
#include "game/ALocaleString.h"
void APlayerEntity::CommandUseSeesaw(APropSeesaw *a_pSeesaw)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
#include "game/ALocaleString.h"
    for (TINT i = 0; i <= 3; i++) {
#include "game/ALocaleString.h"
        APlayerEntity *pPlayer = pPlayers->GetPlayer(i);
#include "game/ALocaleString.h"
        if (!pPlayer->IsPlayerControlled() && pPlayer->m_oComponents.m_pBehaviour->OnSeesawCommand(this, a_pSeesaw))
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::CommandFollow()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    APlayerEntity **ppPlayer = APlayerManager::ms_pSingleton->m_apPlayers.GetArray();
#include "game/ALocaleString.h"
    for (TINT i = 4; i != 0; i--) {
#include "game/ALocaleString.h"
        APlayerEntity *pPlayer = *ppPlayer++;
#include "game/ALocaleString.h"
        if (pPlayer->IsPlayerControlled() == 0) {
#include "game/ALocaleString.h"
            pPlayer->m_oComponents.m_pBehaviour->OnFollowCommand(this);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 176.
#include "game/ALocaleString.h"
void APlayerEntity::StopAttack()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_fChargeTime = 0.0f;
#include "game/ALocaleString.h"
    m_iCharging = 0;
#include "game/ALocaleString.h"
    m_iAttackState = 0;
#include "game/ALocaleString.h"
    m_iChargeAnimation = 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL APlayerEntity::CanAirAttack()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (GetState() == 0x14 || GetState() == 0x16) {
#include "game/ALocaleString.h"
        TVector4 vVelocity;
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->GetVelocity(vVelocity);
#include "game/ALocaleString.h"
        if (vVelocity.y >= -5.0f && vVelocity.y <= 3.5f)
#include "game/ALocaleString.h"
            return TTRUE;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return TFALSE;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 178.
#include "game/ALocaleString.h"
void APlayerEntity::StartJumpAttack()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (GetState() == 0x8E) {
#include "game/ALocaleString.h"
        SetState(0x90, -1.0f);
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        SetState(0x85, -1.0f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 122.
#include "game/ALocaleString.h"
void APlayerEntity::AddLife(TINT a_iLife)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (!g_cvGodMode.GetBool()) {
#include "game/ALocaleString.h"
        ANTCharEntity::AddLife(a_iLife);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::ResetPlayerState()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    ResetComponents();
#include "game/ALocaleString.h"
    SetState(2, -1.0f);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->StopImmediate();
#include "game/ALocaleString.h"
    m_iCharging = 0;
#include "game/ALocaleString.h"
    m_fChargeTime = 0.0f;
#include "game/ALocaleString.h"
    m_iChargeAnimation = 0;
#include "game/ALocaleString.h"
    m_iShieldQueued = 0;
#include "game/ALocaleString.h"
    if (m_iPodUseStep != 0) {
#include "game/ALocaleString.h"
        EndWalkTo();
#include "game/ALocaleString.h"
        if (m_iPodUseStep == 4) {
#include "game/ALocaleString.h"
            m_pAbilityPod->SetPodState(1);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iPodUseStep = 0;
#include "game/ALocaleString.h"
        m_pAbilityPod = TNULL;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TINT APlayerEntity::IsInsideObstacle()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    ANTWorldEntity *pEntity = FindTarget(3, 1);
#include "game/ALocaleString.h"
    if (pEntity != TNULL) {
#include "game/ALocaleString.h"
        ACollisionObject *pObject = pEntity->m_pCollision;
#include "game/ALocaleString.h"
        if (pObject != TNULL) {
#include "game/ALocaleString.h"
            const TVector4 &rPosition = m_vTranslation;
#include "game/ALocaleString.h"
            TVector4 *pHalf = GetHalfSize();
#include "game/ALocaleString.h"
            TBOOL bHit;
#include "game/ALocaleString.h"
            if (pObject->m_pList != TNULL)
#include "game/ALocaleString.h"
                bHit = pObject->m_pList->TestBox((TVector4 *)&rPosition, pHalf, 0xFF, TNULL);
#include "game/ALocaleString.h"
            else
#include "game/ALocaleString.h"
                bHit = TMath::AABBVsAABB(rPosition, *pHalf, pObject->m_vCentre, pObject->m_vHalfSize, TNULL);
#include "game/ALocaleString.h"
            if (bHit == TTRUE && pObject->HasCollisionFlags(ADefaultCollisionFlags::ms_iFlags | 0x188))
#include "game/ALocaleString.h"
                return 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Hands the player to its AI (a_iOn 1: the schedule, behaviour and navigator
#include "game/ALocaleString.h"
// start and the player schedule gets task 7) or takes it back (they stop, the
#include "game/ALocaleString.h"
// hand effect hides and the restart animation plays). APropStamper uses it
#include "game/ALocaleString.h"
// while it carries a player.
#include "game/ALocaleString.h"
void APlayerEntity::SetAIControlled(TINT a_iOn)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iOn == 1) {
#include "game/ALocaleString.h"
        FindComponent<AAISchedule>()->SetEnabled(1);
#include "game/ALocaleString.h"
        FindComponent<AAIBehaviour>()->SetEnabled(1);
#include "game/ALocaleString.h"
        FindComponent<AAINavigator>()->SetEnabled(1);
#include "game/ALocaleString.h"
        ResetComponents();
#include "game/ALocaleString.h"
        FindComponent<APlayerSchedule>()->StartSchedule(7);
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        FindComponent<AAISchedule>()->SetEnabled(0);
#include "game/ALocaleString.h"
        FindComponent<AAIBehaviour>()->SetEnabled(0);
#include "game/ALocaleString.h"
        FindComponent<AAINavigator>()->SetEnabled(0);
#include "game/ALocaleString.h"
        if (m_pPlayerDizzyStars->m_iShown == 1) {
#include "game/ALocaleString.h"
            m_pPlayerDizzyStars->Stop();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_pAnimatable->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 154.
#include "game/ALocaleString.h"
TINT APlayerEntity::IsStunEffectOn()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_pPlayerDizzyStars->m_iShown;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 124.
#include "game/ALocaleString.h"
TFLOAT APlayerEntity::Unk7F0804E0()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    switch (m_iPlayerIndex) {
#include "game/ALocaleString.h"
    case 3:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fDanny1;
#include "game/ALocaleString.h"
    case 0:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fJimmy1;
#include "game/ALocaleString.h"
    case 1:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fTimmy1;
#include "game/ALocaleString.h"
    case 2:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fBob1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0.001f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 125.
#include "game/ALocaleString.h"
TFLOAT APlayerEntity::Unk7F0804EC()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    switch (m_iPlayerIndex) {
#include "game/ALocaleString.h"
    case 3:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fDanny2;
#include "game/ALocaleString.h"
    case 0:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fJimmy2;
#include "game/ALocaleString.h"
    case 1:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fTimmy2;
#include "game/ALocaleString.h"
    case 2:
#include "game/ALocaleString.h"
        return AGameplayData::ms_pSingleton->m_pPerCharacter->m_fBob2;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0.001f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 155.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::CanSwitchWeapon()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBOOL bAttacking = TFALSE;
#include "game/ALocaleString.h"
    TBOOL bPulling = m_pAnimatable->IsPlayingAnimation(s_strAPlayerEntityLeverPull.m_oString);
#include "game/ALocaleString.h"
    if (m_iAttackState == 1 || m_iAttackState == 2 || GetState() == 0x84)
#include "game/ALocaleString.h"
        bAttacking = TTRUE;
#include "game/ALocaleString.h"
    TBOOL bUnk44C = TFALSE;
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter != TNULL && m_iPossessionLocked != 0)
#include "game/ALocaleString.h"
        bUnk44C = TTRUE;
#include "game/ALocaleString.h"
    TBOOL bState83 = GetState() == 0x83;
#include "game/ALocaleString.h"
    TBOOL bState12 = GetState() == 0x12;
#include "game/ALocaleString.h"
    TBOOL bCarrying = m_pHeldProp != TNULL;
#include "game/ALocaleString.h"
    return !bAttacking && !bPulling && !bCarrying && !bState83 && !bUnk44C && !bState12;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 156.
#include "game/ALocaleString.h"
void APlayerEntity::OnJumpPressed()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iJumped = 0;
#include "game/ALocaleString.h"
    TBOOL bResult = CanJumpAttack();
#include "game/ALocaleString.h"
    if (bResult == 1) {
#include "game/ALocaleString.h"
        m_iJumped = bResult;
#include "game/ALocaleString.h"
        m_fQueuedJumpTime = 0.0f;
#include "game/ALocaleString.h"
        m_oComponents.m_pMotor->Jump(0);
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_fQueuedJumpTime = 0.25f;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 157: a_iUnk 0 sets 0x2B0 when the player falls fast enough with 0x4E4 set; otherwise clears it.
#include "game/ALocaleString.h"
void APlayerEntity::OnJumpButton(TINT a_iReleased)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iReleased == 0) {
#include "game/ALocaleString.h"
        if (m_iJumpCut == 0 && g_iCutJumpOnRelease == 1) {
#include "game/ALocaleString.h"
            TFLOAT fSpeed = 0.25f;
#include "game/ALocaleString.h"
            TVector4 vVelocity;
#include "game/ALocaleString.h"
            m_oComponents.m_pMotor->GetVelocity(vVelocity);
#include "game/ALocaleString.h"
            if (vVelocity.y < -fSpeed && m_iJumped == 1)
#include "game/ALocaleString.h"
                m_iJumpCut = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_iJumpCut = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 179.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::ShouldPlayIdleAnimation()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return ARandom::ms_pSingleton->m_oRandom.GetInt(AGameplayData::ms_pSingleton->m_pIdle->m_iOneIn) == 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 180.
#include "game/ALocaleString.h"
TFLOAT APlayerEntity::GetIdleDelay()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AIdleTuning *pRange = AGameplayData::ms_pSingleton->m_pIdle;
#include "game/ALocaleString.h"
    return ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pRange->m_fMinDelay, pRange->m_fMaxDelay);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 181.
#include "game/ALocaleString.h"
void APlayerEntity::OnIdleAnimation()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iIdleCue != -1) {
#include "game/ALocaleString.h"
        TBOOL bCreated = 1;
#include "game/ALocaleString.h"
        if (ASoundManager::ms_pSingleton == TNULL) {
#include "game/ALocaleString.h"
            bCreated = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (bCreated == 1) {
#include "game/ALocaleString.h"
            ASoundManager::ms_pSingleton->IsCueActive(m_iVoice);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 182.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::ShouldSayOutOfEnergy()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TFLOAT fChance = *(TFLOAT *)AVoiceData::ms_pSingleton->m_pPlayers;
#include "game/ALocaleString.h"
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 183.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::RollVoiceChance()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TFLOAT fChance = AVoiceData::ms_pSingleton->m_pPlayers->m_fMinIdleDelay;
#include "game/ALocaleString.h"
    TFLOAT fValue = fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat();
#include "game/ALocaleString.h"
    if (fValue >= 1.0f) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iLowHealthVoiceReady != 0) {
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 184.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::RollQueuedVoiceChance()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TFLOAT fChance = AVoiceData::ms_pSingleton->m_pPlayers->m_fMaxIdleDelay;
#include "game/ALocaleString.h"
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 185.
#include "game/ALocaleString.h"
void APlayerEntity::SayOutOfEnergy()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (ShouldSayOutOfEnergy() == 1 && m_iOutOfEnergyCue != -1) {
#include "game/ALocaleString.h"
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
#include "game/ALocaleString.h"
        if (pSounds->IsCueActive(m_iVoice) == 0) {
#include "game/ALocaleString.h"
            m_iVoice = ASoundManager::ms_pSingleton->PlayCue3D(m_iOutOfEnergyCue, m_vTranslation.AsVector3(), -1.0f);
#include "game/ALocaleString.h"
            pSounds->SetCueCallback(m_iVoice, 1, VoiceEndedCallback, this);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 186.
#include "game/ALocaleString.h"
void APlayerEntity::PlayVoiceCue()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (RollVoiceChance() == 1 && m_iVoiceCue != -1) {
#include "game/ALocaleString.h"
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
#include "game/ALocaleString.h"
        if (pSounds->IsCueActive(m_iVoice) == 0) {
#include "game/ALocaleString.h"
            m_iVoice = pSounds->PlayCue3D(m_iVoiceCue, m_vTranslation.AsVector3(), -1.0f);
#include "game/ALocaleString.h"
            pSounds->SetCueCallback(m_iVoice, 1, VoiceEndedCallback, this);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_iLowHealthVoiceReady = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 187.
#include "game/ALocaleString.h"
void APlayerEntity::QueueVoice(TINT a_iQueuedVoice, TFLOAT a_fQueuedVoiceTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (RollQueuedVoiceChance() == 1 && a_iQueuedVoice != -1) {
#include "game/ALocaleString.h"
        m_iQueuedVoice = a_iQueuedVoice;
#include "game/ALocaleString.h"
        m_fQueuedVoiceTime = a_fQueuedVoiceTime;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::ClearQueuedVoice()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iQueuedVoice = -1;
#include "game/ALocaleString.h"
    m_fQueuedVoiceTime = 0.0f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::ClearVoice()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iVoice = -1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::VoiceEndedCallback(void *, TINT a_iSound, void *a_pPlayer)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (((APlayerEntity *)a_pPlayer)->m_iVoice == a_iSound && a_pPlayer != TNULL) {
#include "game/ALocaleString.h"
        ((APlayerEntity *)a_pPlayer)->ClearVoice();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 189: walks the player to *a_pPosition under AI control (the input
#include "game/ALocaleString.h"
// component off, the navigator woken), turning to *a_pDirection at the end
#include "game/ALocaleString.h"
// (slot 190); slot 191 at once if the path is already done.
#include "game/ALocaleString.h"
void APlayerEntity::WalkTo(const TVector4 *a_pPosition, const TVector4 *a_pDirection)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_pDirection != TNULL) {
#include "game/ALocaleString.h"
        m_vTurnDirection = *a_pDirection;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_vTurnDirection.w = -1.0f;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_iWalkFinished = 0;
#include "game/ALocaleString.h"
    m_iWalkReached = 0;
#include "game/ALocaleString.h"
    ResetComponents();
#include "game/ALocaleString.h"
    FindComponent<AGndMotorComponent>()->SetIgnoresPlayerSpeed(1);
#include "game/ALocaleString.h"
    FindComponent<APlayerInputComponent>()->SetEnabled(0);
#include "game/ALocaleString.h"
    if (m_oComponents.GetNavigator()->m_iEnabled == 0) {
#include "game/ALocaleString.h"
        m_oComponents.GetNavigator()->SetEnabled(1);
#include "game/ALocaleString.h"
        m_oComponents.GetNavigator()->Tick(1.0f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_oComponents.GetNavigator()->BuildPath(*a_pPosition, TNULL, 0.01f, TNULL) == 1) {
#include "game/ALocaleString.h"
        EndWalkTo();
#include "game/ALocaleString.h"
        m_iWalkReached = 0;
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        SetState(1, -1.0f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 190: once the navigator has finished (state 2), turns the player to
#include "game/ALocaleString.h"
// the direction at 0x3F0 through the motor (more than 0.1 off), or sets the
#include "game/ALocaleString.h"
// ground motor's facing and calls slot 191; a failed path calls slot 191.
#include "game/ALocaleString.h"
void APlayerEntity::UpdateWalkTo(TFLOAT a_fDeltaTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_fWalkTime += a_fDeltaTime;
#include "game/ALocaleString.h"
    if (m_oComponents.m_pNavigator->GetState() == 2) {
#include "game/ALocaleString.h"
        if (FindComponent<AAINavigator>()->GetResult() == AAINavigator::RESULT_Reached) {
#include "game/ALocaleString.h"
            SetState(2, -1.0f);
#include "game/ALocaleString.h"
            TFLOAT fAngle = 0.0f;
#include "game/ALocaleString.h"
            if (m_vTurnDirection.w != -1.0f) {
#include "game/ALocaleString.h"
                fAngle = TMath::AngleBetweenXZ(GetFacing(), m_vTurnDirection);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            if (fAngle > 0.1f || fAngle < -0.1f) {
#include "game/ALocaleString.h"
                m_oComponents.m_pMotor->SetFacing(m_vTurnDirection);
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                FindComponent<AGndMotorComponent>()->SetFacing(GetFacing());
#include "game/ALocaleString.h"
                EndWalkTo();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            EndWalkTo();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 191: ends a walk started by slot 189 and gives the player back
#include "game/ALocaleString.h"
// control (0x404: the goal was reached).
#include "game/ALocaleString.h"
void APlayerEntity::EndWalkTo()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    SetState(2, -1.0f);
#include "game/ALocaleString.h"
    m_iWalkFinished = 1;
#include "game/ALocaleString.h"
    m_iWalkReached = FindComponent<AAINavigator>()->GetResult() == AAINavigator::RESULT_Reached;
#include "game/ALocaleString.h"
    FindComponent<APlayerInputComponent>()->ResetAxes();
#include "game/ALocaleString.h"
    FindComponent<APlayerInputComponent>()->ClearShoulderHeld();
#include "game/ALocaleString.h"
    FindComponent<APlayerInputComponent>()->SetEnabled(1);
#include "game/ALocaleString.h"
    FindComponent<AGndMotorComponent>()->SetFacing(GetFacing());
#include "game/ALocaleString.h"
    FindComponent<AGndMotorComponent>()->SetIgnoresPlayerSpeed(0);
#include "game/ALocaleString.h"
    FindComponent<AAINavigator>()->SetEnabled(0);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 109.
#include "game/ALocaleString.h"
void APlayerEntity::ShowPhased(TINT a_iState)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    ANTCharEntity::ShowPhased(a_iState);
#include "game/ALocaleString.h"
    GetShield()->SetPhase(a_iState);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 83.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::SetInvulnerable(TINT a_iInvulnerable)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (a_iInvulnerable == 1 && m_iInDeathZone == 0) {
#include "game/ALocaleString.h"
        OnShieldButton(1, 1);
#include "game/ALocaleString.h"
        m_pInvulnerability->Raise();
#include "game/ALocaleString.h"
    } else if (a_iInvulnerable == 0 && m_pInvulnerability != TNULL) {
#include "game/ALocaleString.h"
        if (m_pInvulnerability->IsUp() != 0) {
#include "game/ALocaleString.h"
            m_pInvulnerability->Lower();
#include "game/ALocaleString.h"
            if (m_iPowerupEffect != 0) {
#include "game/ALocaleString.h"
                ((APowerupEffect *)m_iPowerupEffect)->Stop();
#include "game/ALocaleString.h"
                m_iPowerupEffect = a_iInvulnerable;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return ANTCharEntity::SetInvulnerable(a_iInvulnerable);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::ClearCarried()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iHoldingProp = 0;
#include "game/ALocaleString.h"
    m_iCarryingBox = 0;
#include "game/ALocaleString.h"
    m_pHeldProp = TNULL;
#include "game/ALocaleString.h"
    SetWeaponVisible(1);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Called every frame by slot 11 while 0x40C is set: the steps of using the
#include "game/ALocaleString.h"
// ability pod at 0x410. 1: when the walk to it ends, take the input away and
#include "game/ALocaleString.h"
// tell the pod (event 0x75); 2: when the pod is ready, walk onto it facing
#include "game/ALocaleString.h"
// the camera; 3: when there, tell the pod again; 4: when the pod is done,
#include "game/ALocaleString.h"
// walk back to 0x420; 5: when there, stop. A failed walk ends it.
#include "game/ALocaleString.h"
void APlayerEntity::UpdatePodUse()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    switch (m_iPodUseStep) {
#include "game/ALocaleString.h"
    case 1:
#include "game/ALocaleString.h"
        if (m_iWalkFinished == 1) {
#include "game/ALocaleString.h"
            if (m_iWalkReached == 0) {
#include "game/ALocaleString.h"
                m_iPodUseStep = 0;
#include "game/ALocaleString.h"
                m_pAbilityPod = TNULL;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_iPodUseStep = 2;
#include "game/ALocaleString.h"
                FindComponent<APlayerInputComponent>()->SetEnabled(0);
#include "game/ALocaleString.h"
                m_pAbilityPod->HandleMessage(static_cast<TObject *>(this), 0x75, TNULL);
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 2:
#include "game/ALocaleString.h"
        if (m_pAbilityPod->IsOpen()) {
#include "game/ALocaleString.h"
            TVector4 vCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
#include "game/ALocaleString.h"
            TVector4 vDirection = vCamera - GetTranslation();
#include "game/ALocaleString.h"
            vDirection.NormaliseXZ();
#include "game/ALocaleString.h"
            WalkTo(&m_pAbilityPod->m_vTranslation, &vDirection);
#include "game/ALocaleString.h"
            m_iPodUseStep = 3;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 3:
#include "game/ALocaleString.h"
        if (m_iWalkFinished == 1) {
#include "game/ALocaleString.h"
            if (m_iWalkReached == 0) {
#include "game/ALocaleString.h"
                m_iPodUseStep = 0;
#include "game/ALocaleString.h"
                m_pAbilityPod = TNULL;
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_pAbilityPod->HandleMessage(static_cast<TObject *>(this), 0x75, TNULL);
#include "game/ALocaleString.h"
                m_iPodUseStep = 4;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 4:
#include "game/ALocaleString.h"
        if (m_pAbilityPod->IsLoopDone()) {
#include "game/ALocaleString.h"
            WalkTo(&m_vPodPosition, TNULL);
#include "game/ALocaleString.h"
            m_iPodUseStep = 5;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    case 5:
#include "game/ALocaleString.h"
        if (m_iWalkFinished == 1) {
#include "game/ALocaleString.h"
            m_iPodUseStep = 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        break;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// True when the carried bomb has room in front of the player, facing
#include "game/ALocaleString.h"
// *a_pDirection: its box, grown by 0.15/0.3/0.15, placed 0.25 past its depth
#include "game/ALocaleString.h"
// ahead of the player and resting on the ground, hits nothing.
#include "game/ALocaleString.h"
TINT APlayerEntity::CanPlaceBomb(TVector4 *a_pDirection)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (GetPhasedOut() == 1 && IsInsideObstacle() == 1) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    TVector4 vBox = *m_pHeldProp->GetHalfSize() + TVector4(0.15f, 0.3f, 0.15f, 1.0f);
#include "game/ALocaleString.h"
    TVector4 vOffset(0.0f, 0.0f, 0.25f, 1.0f);
#include "game/ALocaleString.h"
    vOffset.z += vBox.z;
#include "game/ALocaleString.h"
    TMatrix44 oMatrix;
#include "game/ALocaleString.h"
    oMatrix.LookAtDirection(*a_pDirection, TVector4::VEC_NEGY);
#include "game/ALocaleString.h"
    oMatrix.GetTranslation() = m_vTranslation;
#include "game/ALocaleString.h"
    TMatrix44::TransformVector(vOffset, oMatrix, vOffset);
#include "game/ALocaleString.h"
    vOffset.y -= vBox.y;
#include "game/ALocaleString.h"
    return ACollisionManager2::ms_pSingleton->CollideAABB(vOffset, &vBox, m_pCollision, TNULL, 0, -0xB1, 0x27) == TNULL;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::ReleaseBomb(TINT a_iUnk)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iHoldingProp = 0;
#include "game/ALocaleString.h"
    if (a_iUnk == 1) {
#include "game/ALocaleString.h"
        m_pHeldProp->SetHeldLook(0);
#include "game/ALocaleString.h"
        m_pHeldProp->HandleMessage(static_cast<TObject *>(this), 0x8A, TNULL);
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        m_pHeldProp->SetHeldLook(0);
#include "game/ALocaleString.h"
        m_pHeldProp->HandleMessage(static_cast<TObject *>(this), 0x89, TNULL);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_pHeldProp->m_pCollision->m_iFlags = ADefaultCollisionFlags::ms_iFlags;
#include "game/ALocaleString.h"
    SetHalfSize(m_vHeldOffset);
#include "game/ALocaleString.h"
    UpdateRadius();
#include "game/ALocaleString.h"
    m_pCollision->m_vHalfSize = m_vHeldOffset;
#include "game/ALocaleString.h"
    m_pCollision->m_vCentre = m_vTranslation;
#include "game/ALocaleString.h"
    m_iCarryingBox = 0;
#include "game/ALocaleString.h"
    m_pHeldProp = TNULL;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::ResetHeldPropLook()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iHoldingProp == 1) {
#include "game/ALocaleString.h"
        m_pHeldProp->SetHeldLook(0);
#include "game/ALocaleString.h"
        m_pHeldProp->m_pCollision->m_iFlags = 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
AShield *APlayerEntity::GetShield()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_pShield;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::SetShielding(TINT a_iShielding)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iShielding = a_iShielding;
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetMovementLocked(a_iShielding);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 160.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::CanSwapPlayer()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_iPodUseStep != 0 || m_iPullingLever != 0 || GetState() == 6 || GetState() == 0x92 || m_pHeldProp != TNULL) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 21: tests the player's position against a_iCount planes (the original
#include "game/ALocaleString.h"
// reads r4 and r5, which its callers don't set).
#include "game/ALocaleString.h"
// Slot 21: TFALSE when the player's box (its slot 29 position and slot 28
#include "game/ALocaleString.h"
// extents) is wholly behind one of the a_iCount planes.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::IsInFrustum(const TVector4 *a_pPlanes, TINT a_iCount)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TBoundingBox oBox(GetCentre().AsVector3(), GetHalfSize()->AsVector3());
#include "game/ALocaleString.h"
    for (TINT i = 0; i < a_iCount; i++) {
#include "game/ALocaleString.h"
        if (oBox.ClassifyPlane(*(const TPlane *)&a_pPlanes[i]) == -1) {
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 20.
#include "game/ALocaleString.h"
void APlayerEntity::UpdateVisibility(void *a_pPlanes, TINT a_iCount)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    ANTWorldEntity::UpdateVisibility(a_pPlanes, a_iCount);
#include "game/ALocaleString.h"
    if (m_pShield != TNULL) {
#include "game/ALocaleString.h"
        if (m_pShield->IsUp() != 0) {
#include "game/ALocaleString.h"
            m_pShield->PreRenderUpdate();
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (IsGuarded() != 0) {
#include "game/ALocaleString.h"
        m_pInvulnerability->PreRenderUpdate();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The direction a player aims in: towards the target at 0x16C (its slot 29
#include "game/ALocaleString.h"
// position, the vertical part clipped to 0.0874 of the horizontal distance)
#include "game/ALocaleString.h"
// unless that is more than 45 degrees off the player's facing; otherwise the
#include "game/ALocaleString.h"
// facing, made level and square to the motor's up vector (slot 46).
#include "game/ALocaleString.h"
// The direction a player aims in: towards the target at 0x16C (its slot 29
#include "game/ALocaleString.h"
// position, the height clipped to 0.0874 of the level distance) unless that
#include "game/ALocaleString.h"
// is more than 45 degrees off the player's facing; otherwise the facing,
#include "game/ALocaleString.h"
// made level and square to the motor's up vector (slot 46).
#include "game/ALocaleString.h"
TVector4 APlayerEntity::GetAimDirection(APlayerEntity *a_pPlayer, const TVector4 &a_rcFrom)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    TVector4 vResult;
#include "game/ALocaleString.h"
    if (a_pPlayer->m_pAttackTarget != TNULL) {
#include "game/ALocaleString.h"
        TVector4 vDiff = a_pPlayer->m_pAttackTarget->GetCentre() - a_rcFrom;
#include "game/ALocaleString.h"
        TFLOAT fLimit = vDiff.MagnitudeXZ() * 0.0874f;
#include "game/ALocaleString.h"
        vResult = vDiff;
#include "game/ALocaleString.h"
        TMath::Clip(vResult.y, -fLimit, fLimit);
#include "game/ALocaleString.h"
        vResult.Normalise();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (a_pPlayer->m_pAttackTarget == TNULL || DotXZ(a_pPlayer->GetFacing(), vResult) < 0.707f) {
#include "game/ALocaleString.h"
        vResult = a_pPlayer->GetFacing();
#include "game/ALocaleString.h"
        vResult.NormaliseXZ();
#include "game/ALocaleString.h"
        vResult.w = 1.0f;
#include "game/ALocaleString.h"
        TVector4 vUp = a_pPlayer->m_oComponents.m_pMotor->GetGroundNormal();
#include "game/ALocaleString.h"
        TVector4 vSide;
#include "game/ALocaleString.h"
        vSide.CrossProduct(vUp, vResult);
#include "game/ALocaleString.h"
        vResult.CrossProduct(vSide, vUp);
#include "game/ALocaleString.h"
        vResult.Normalise();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return vResult;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Starts a possession of a_pTarget (Danny's overshadow): fails (0) when one
#include "game/ALocaleString.h"
// is already on, the character is busy (slot 45) or refuses the 0x8B message
#include "game/ALocaleString.h"
// (0x2B4 stays 0). Otherwise the player's collision flags are cleared, the
#include "game/ALocaleString.h"
// player's input drives the character's motor, the player's motor and
#include "game/ALocaleString.h"
// behaviour stop, every player's behaviour gets slot 8, and the shield
#include "game/ALocaleString.h"
// flashes scaled by the character's height over the player's.
#include "game/ALocaleString.h"
TINT APlayerEntity::StartPossession(ANTCharEntity *a_pTarget)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iPossessionLocked = 0;
#include "game/ALocaleString.h"
    m_fPossessionTime = 0.0f;
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter != TNULL || a_pTarget->IsDead() == 1) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    a_pTarget->HandleMessage(static_cast<TObject *>(this), 0x8B, &m_vTranslation);
#include "game/ALocaleString.h"
    if (a_pTarget->m_iPossessed == 0) {
#include "game/ALocaleString.h"
        return 0;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    SetState(2, -1.0f);
#include "game/ALocaleString.h"
    m_pCollision->m_iFlags = 0;
#include "game/ALocaleString.h"
    m_pPossessedCharacter = a_pTarget;
#include "game/ALocaleString.h"
    m_iCollisionFlags = 0;
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetEnabled(0);
#include "game/ALocaleString.h"
    FindComponent<APlayerInputComponent>()->m_pMotor = m_pPossessedCharacter->m_oComponents.m_pMotor;
#include "game/ALocaleString.h"
    m_pPossessedCharacter->m_oComponents.m_pMotor->ResetComponent();
#include "game/ALocaleString.h"
    m_oComponents.GetBehaviour()->SetEnabled(0);
#include "game/ALocaleString.h"
    m_pAnimatable->KillAllAnimations();
#include "game/ALocaleString.h"
    SetVisible(0);
#include "game/ALocaleString.h"
    m_pPossessedCharacter->m_pCollision->m_iFlags = (g_uiSolidCollisionFlags | 0x100) & ~0x10;
#include "game/ALocaleString.h"
    m_pPossessedCharacter->OnPossessed();
#include "game/ALocaleString.h"
    ResetComponents();
#include "game/ALocaleString.h"
    for (TUINT i = 0; i < 4; i++) {
#include "game/ALocaleString.h"
        APlayerManager::ms_pSingleton->GetPlayer(i)->m_oComponents.m_pBehaviour->ResetComponent();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_pPossessedCharacter->StartKnockback1();
#include "game/ALocaleString.h"
    ShowPhased(0);
#include "game/ALocaleString.h"
    if (m_pInvulnerability != TNULL) {
#include "game/ALocaleString.h"
        static_cast<AShieldInvulnerability *>(m_pInvulnerability)->SetShieldScale(m_pPossessedCharacter->GetHalfSize()->y /
#include "game/ALocaleString.h"
                                                                       GetHalfSize()->y);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    SetState(2, -1.0f);
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Ends a possession (0x44C): the player's and the character's collision
#include "game/ALocaleString.h"
// flags go back, the player reappears above the character with its own
#include "game/ALocaleString.h"
// input, motor and behaviour, and is thrown forward (3 times the character's
#include "game/ALocaleString.h"
// facing, 5 up); the shield flashes; with 0x454 set the character (an
#include "game/ALocaleString.h"
// AEnemy) gets its slot 146.
#include "game/ALocaleString.h"
void APlayerEntity::EndPossession()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter == TNULL) {
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_pCollision->m_iFlags = (g_uiSolidCollisionFlags & ~0x10) | 0x100;
#include "game/ALocaleString.h"
    m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x108;
#include "game/ALocaleString.h"
    TVector4 vPosition = m_pPossessedCharacter->m_vTranslation;
#include "game/ALocaleString.h"
    TVector4 *pExtent = m_pPossessedCharacter->GetHalfSize();
#include "game/ALocaleString.h"
    vPosition.y -= pExtent->y + pExtent->y - g_cvCollisionVerticalPushback.m_fValue;
#include "game/ALocaleString.h"
    SetPosition(vPosition);
#include "game/ALocaleString.h"
    m_pPossessedCharacter->HandleMessage(static_cast<TObject *>(this), 0x8C, &m_vTranslation);
#include "game/ALocaleString.h"
    m_pPossessedCharacter->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
#include "game/ALocaleString.h"
    FindComponent<APlayerInputComponent>()->m_pMotor = m_oComponents.m_pMotor;
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetEnabled(1);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetMovementLocked(0);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetGravityDisabled(0);
#include "game/ALocaleString.h"
    m_oComponents.GetBehaviour()->SetEnabled(1);
#include "game/ALocaleString.h"
    ResetComponents();
#include "game/ALocaleString.h"
    SetVisible(1);
#include "game/ALocaleString.h"
    TVector4 vVelocity = m_pPossessedCharacter->GetFacing() * TVector4(3.0f, 0.0f, 3.0f, 1.0f);
#include "game/ALocaleString.h"
    vVelocity.y = 5.0f;
#include "game/ALocaleString.h"
    ANTCharEntity *pCharacter = m_pPossessedCharacter;
#include "game/ALocaleString.h"
    m_pPossessedCharacter = TNULL;
#include "game/ALocaleString.h"
    SetState(2, -1.0f);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->Jump(1);
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->Push(vVelocity, 0.35f, -15.0f);
#include "game/ALocaleString.h"
    vVelocity.NormaliseXZ();
#include "game/ALocaleString.h"
    m_oComponents.m_pMotor->SetFacing(vVelocity);
#include "game/ALocaleString.h"
    SetWeapon(m_iWeapon);
#include "game/ALocaleString.h"
    if (m_pInvulnerability != TNULL) {
#include "game/ALocaleString.h"
        static_cast<AShieldInvulnerability *>(m_pInvulnerability)->SetShieldScale(1.0f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_iPossessionLocked != 0) {
#include "game/ALocaleString.h"
        ANTCharEntity &rCharacter = *pCharacter;
#include "game/ALocaleString.h"
        AEnemy &rEnemy = static_cast<AEnemy &>(rCharacter);
#include "game/ALocaleString.h"
        rEnemy.NotifyRemoved();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::StartKnockback(TINT a_iKind, const TVector4 *a_pDirection)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (CanBeKnockedBack()) {
#include "game/ALocaleString.h"
        switch (ChooseKnockbackState(a_iKind, 1, a_pDirection)) {
#include "game/ALocaleString.h"
        case 1:
#include "game/ALocaleString.h"
            Rumble(2, 2, 5);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        case 2:
#include "game/ALocaleString.h"
        case 5:
#include "game/ALocaleString.h"
        case 6:
#include "game/ALocaleString.h"
            Rumble(1, 1, 5);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        case 3:
#include "game/ALocaleString.h"
        case 8:
#include "game/ALocaleString.h"
        case 9:
#include "game/ALocaleString.h"
            Rumble(0, 0, 5);
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        ANTCharEntity::StartKnockback(a_iKind, a_pDirection);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::Rumble(TINT a_i1, TINT a_i2, TINT a_i3)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, a_i1, a_i2, a_i3, 0);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Spawns the enemy of kind 0 at the player when it has none (AEnemyManager::SpawnEnemy
#include "game/ALocaleString.h"
// returns an AEnemy: its ANTCharEntity is at 0x10) and takes control of it.
#include "game/ALocaleString.h"
void APlayerEntity::SpawnAndPossess()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter == TNULL) {
#include "game/ALocaleString.h"
        AEnemy *pEnemy = AEnemyManager::ms_pSingleton->SpawnEnemy(
#include "game/ALocaleString.h"
            0, m_vTranslation, g_oIdentityQuat, 0, 0, TNULL, 2, TNULL, 1);
#include "game/ALocaleString.h"
        StartPossession(pEnemy);
#include "game/ALocaleString.h"
        m_iPossessionLocked = 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 149 while Danny possesses a character: holding the button for 0.2
#include "game/ALocaleString.h"
// (m_fUnk450 counts up elsewhere) and letting go makes the character use its
#include "game/ALocaleString.h"
// slot 113, or its slot 114 when its slot 115 is below 0. The character must
#include "game/ALocaleString.h"
// stand on the ground (its ground motor's slot 15) and the player must have
#include "game/ALocaleString.h"
// the ability (weapon 1).
#include "game/ALocaleString.h"
void APlayerEntity::UpdatePossessedAttackButton(TINT a_iReleased)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter != TNULL) {
#include "game/ALocaleString.h"
        TBOOL bOnGround = TFALSE;
#include "game/ALocaleString.h"
        if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(1), 1) > 0 &&
#include "game/ALocaleString.h"
            m_pPossessedCharacter->FindComponent<AGndMotorComponent>()->IsOnGround()) {
#include "game/ALocaleString.h"
            bOnGround = TTRUE;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (a_iReleased != 0) {
#include "game/ALocaleString.h"
            if (m_fHoldTime < 0.2f || m_iActionHeld == 0) {
#include "game/ALocaleString.h"
                m_pPossessedCharacter->PossessedAttack();
#include "game/ALocaleString.h"
            } else if (m_pPossessedCharacter->GetChargeTime() < 0.0f && bOnGround == TTRUE) {
#include "game/ALocaleString.h"
                m_pPossessedCharacter->PossessedChargeAttack(1);
#include "game/ALocaleString.h"
            } else if (m_fHoldTime < m_pPossessedCharacter->GetChargeTime() && bOnGround == TTRUE) {
#include "game/ALocaleString.h"
                m_pPossessedCharacter->PossessedAttack();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            m_fHoldTime = -1.0f;
#include "game/ALocaleString.h"
        } else {
#include "game/ALocaleString.h"
            m_iActionHeld = a_iReleased;
#include "game/ALocaleString.h"
            m_fHoldTime = 0.0f;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Called every frame by slot 11 while Danny possesses a character (0x44C):
#include "game/ALocaleString.h"
// the held button's charge (0x450) fires the character's slot 114 or 113
#include "game/ALocaleString.h"
// once past 0.2; the possession costs one energy step a second (or lasts
#include "game/ALocaleString.h"
// the tuning time when 0x454 is set) and copies the character's transform
#include "game/ALocaleString.h"
// onto the player; it ends (EndPossession) when the character is busy, the
#include "game/ALocaleString.h"
// time is up, or the player has nothing left to pay with.
#include "game/ALocaleString.h"
void APlayerEntity::UpdatePossession(TFLOAT a_fDeltaTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter == TNULL) {
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_fHoldTime >= 0.0f) {
#include "game/ALocaleString.h"
        TBOOL bOnGround = TFALSE;
#include "game/ALocaleString.h"
        if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(1), 1) > 0 &&
#include "game/ALocaleString.h"
            m_pPossessedCharacter->FindComponent<AGndMotorComponent>()->IsOnGround()) {
#include "game/ALocaleString.h"
            bOnGround = TTRUE;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        m_fHoldTime += a_fDeltaTime;
#include "game/ALocaleString.h"
        if (m_fHoldTime > 0.2f && m_iActionHeld == 0) {
#include "game/ALocaleString.h"
            if (bOnGround) {
#include "game/ALocaleString.h"
                m_pPossessedCharacter->PossessedChargeAttack(0);
#include "game/ALocaleString.h"
            } else {
#include "game/ALocaleString.h"
                m_pPossessedCharacter->PossessedAttack();
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            m_iActionHeld = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter->IsDead() != 0 ||
#include "game/ALocaleString.h"
        (IsA(&ADanny::ms_oClass) && GetEnergy() <= GetPossessionCost() && m_iPossessionLocked == 0)) {
#include "game/ALocaleString.h"
        EndPossession();
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_fPossessionTime += a_fDeltaTime;
#include "game/ALocaleString.h"
    if (m_iPossessionLocked != 0) {
#include "game/ALocaleString.h"
        if (m_fPossessionTime >= ABossData::ms_pSingleton->m_pTuning->m_fPossessionTime) {
#include "game/ALocaleString.h"
            EndPossession();
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        SetMatrix(m_pPossessedCharacter->GetTransform());
#include "game/ALocaleString.h"
    } else {
#include "game/ALocaleString.h"
        if (m_fPossessionTime >= 1.0f) {
#include "game/ALocaleString.h"
            AddEnergy(-GetPossessionCost());
#include "game/ALocaleString.h"
            m_fPossessionTime = 0.0f;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        SetMatrix(m_pPossessedCharacter->GetTransform());
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TINT APlayerEntity::GetPossessionCost()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return AWeaponManager::ms_pSingleton->GetEnergyCost(1, 1);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TBOOL APlayerEntity::SetPossessedState(TINT a_iState, TFLOAT a_fTime)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pPossessedCharacter != TNULL) {
#include "game/ALocaleString.h"
        switch (a_iState) {
#include "game/ALocaleString.h"
        case 15:
#include "game/ALocaleString.h"
        case 16:
#include "game/ALocaleString.h"
        case 20:
#include "game/ALocaleString.h"
            break;
#include "game/ALocaleString.h"
        default:
#include "game/ALocaleString.h"
            m_pPossessedCharacter->SetState(a_iState, a_fTime);
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return 1;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::AddFollower(ANTCharEntity *a_pTarget)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_pFollowPositions->Add(a_pTarget);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::RemoveFollower(ANTWorldEntity *a_pOwner)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_pFollowPositions->Remove(a_pOwner);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TINT APlayerEntity::GetNumFollowers()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_pFollowPositions->GetNumFollowers();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void *APlayerEntity::GetFollowerPosition(ANTCharEntity *a_pTarget)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_pFollowPositions->GetPosition(a_pTarget);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Where an AI-controlled player regroups (into a_rPosition, which starts as
#include "game/ALocaleString.h"
// the player's own position): 0 when the player is visible or a spot was
#include "game/ALocaleString.h"
// found, 1 when no player is visible to lead, 2 when no path node is near
#include "game/ALocaleString.h"
// the leader or none of the g_iRegroupMaxNodes nodes around the leader is on
#include "game/ALocaleString.h"
// camera, reachable and free for the player's box (the cheapest path wins).
#include "game/ALocaleString.h"
TINT APlayerEntity::FindRegroupPosition(TVector4 &a_rPosition)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    a_rPosition = m_vTranslation;
#include "game/ALocaleString.h"
    if (!(m_ucEntityBits & 0x10)) {
#include "game/ALocaleString.h"
        APlayerEntity *pLeader = TNULL;
#include "game/ALocaleString.h"
        APlayerEntity **ppPlayer = APlayerManager::ms_pSingleton->m_apPlayers.GetArray();
#include "game/ALocaleString.h"
        for (TINT i = 0; i <= 3; i++, ppPlayer++) {
#include "game/ALocaleString.h"
            if ((*ppPlayer)->m_ucEntityBits & 0x10) {
#include "game/ALocaleString.h"
                pLeader = *ppPlayer;
#include "game/ALocaleString.h"
                break;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (pLeader == TNULL) {
#include "game/ALocaleString.h"
            return 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        TFLOAT fRange = ACameraController::ms_pSingleton->GetExactViewRadius();
#include "game/ALocaleString.h"
        AAINetwork::ClosestNodes &rNodes =
#include "game/ALocaleString.h"
            AAINetwork::GetSingleton()->GetClosestNodes2(pLeader->m_vTranslation, g_iRegroupMaxNodes, fRange, 0x80);
#include "game/ALocaleString.h"
        AAINetwork::ClosestNodes::Iterator it;
#include "game/ALocaleString.h"
        AAINetwork::ClosestNodes::Iterator itEnd;
#include "game/ALocaleString.h"
        itEnd = rNodes.End();
#include "game/ALocaleString.h"
        TFLOAT fBestCost = g_fMaxFloat;
#include "game/ALocaleString.h"
        AAINode *pBest = TNULL;
#include "game/ALocaleString.h"
        AAINode *pLeaderNode = AAINetwork::GetSingleton()->GetClosestNode(pLeader->m_vTranslation, 20.0f, TNULL, 0);
#include "game/ALocaleString.h"
        if (pLeaderNode == TNULL) {
#include "game/ALocaleString.h"
            return 2;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
#include "game/ALocaleString.h"
        TVector4 vCameraUnk40 = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
#include "game/ALocaleString.h"
        TVector4 vCameraPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
#include "game/ALocaleString.h"
        T2DynamicVector<AAINode *> oPath(&g_oGlobalAllocator, 0x20, 0x20);
#include "game/ALocaleString.h"
        TINT iStaleFlags = FindComponent<AAIPathFinder>()->m_iMoveMask;
#include "game/ALocaleString.h"
        for (it = rNodes.Begin(); it != itEnd; ++it) {
#include "game/ALocaleString.h"
            AAINode *pNode = it.Value().pNode;
#include "game/ALocaleString.h"
            if (pNode->IsFlagged(0x100) || pNode == pLeaderNode || !pCamera->IsPointInsideFrustum(pNode->m_vPosition)) {
#include "game/ALocaleString.h"
                continue;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            TFLOAT fCost;
#include "game/ALocaleString.h"
            if (!AAINetwork::GetSingleton()->FindPath(pNode, pLeaderNode, &oPath, this, iStaleFlags, 0, &fCost) ||
#include "game/ALocaleString.h"
                fCost >= fBestCost) {
#include "game/ALocaleString.h"
                continue;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
            TVector4 vPosition = pNode->m_vPosition;
#include "game/ALocaleString.h"
            vPosition.y -= GetHalfSize()->y;
#include "game/ALocaleString.h"
            if (ACollisionManager2::ms_pSingleton->CollideAABB(vPosition, GetHalfSize(), m_pCollision, TNULL, 2, m_iCollisionFlags,
#include "game/ALocaleString.h"
                                                         0x27) == TNULL) {
#include "game/ALocaleString.h"
                fBestCost = fCost;
#include "game/ALocaleString.h"
                pBest = pNode;
#include "game/ALocaleString.h"
            }
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (pBest != TNULL) {
#include "game/ALocaleString.h"
            a_rPosition = pBest->m_vPosition;
#include "game/ALocaleString.h"
            return 0;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        return 2;
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    return 0;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 140.
#include "game/ALocaleString.h"
TBOOL APlayerEntity::SetWeapon(TINT a_iState)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (m_pHudElement != TNULL) {
#include "game/ALocaleString.h"
        m_pHudElement->ShowWeaponPicture();
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_iWeapon = a_iState;
#include "game/ALocaleString.h"
    return 1;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TINT APlayerEntity::IsShieldUp()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return GetShield()->IsUp();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
void APlayerEntity::Shrink(TINT a_iShrink)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    if (IsResized() != 0) {
#include "game/ALocaleString.h"
        TINT iReady = 0;
#include "game/ALocaleString.h"
        if (m_iGrowsBack != 0 && CanGrow() != 0) {
#include "game/ALocaleString.h"
            iReady = 1;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
        if (iReady == 0 && a_iShrink != 0) {
#include "game/ALocaleString.h"
            return;
#include "game/ALocaleString.h"
        }
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    if (m_pShield != TNULL && m_pShield->IsUp() == 1)
#include "game/ALocaleString.h"
        return;
#include "game/ALocaleString.h"
    m_fShrunkTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkTime;
#include "game/ALocaleString.h"
    SetScale(AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkScale);
#include "game/ALocaleString.h"
    m_iGrowsBack = a_iShrink;
#include "game/ALocaleString.h"
    AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 0, 2, 4, 0);
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Sets the player id at 0x314 and refreshes the HUD element at 0x310.
#include "game/ALocaleString.h"
void APlayerEntity::SetCharacterId(TINT a_iId)
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    m_iCharacterId = a_iId;
#include "game/ALocaleString.h"
    m_pHudElement->m_pElement->UpdateName();
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// Slot 161.
#include "game/ALocaleString.h"
void APlayerEntity::DropBomb()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    APropBomb *pBomb = m_pHeldProp;
#include "game/ALocaleString.h"
    m_iHoldingProp = 0;
#include "game/ALocaleString.h"
    m_iCarryingBox = 0;
#include "game/ALocaleString.h"
    if (pBomb != TNULL) {
#include "game/ALocaleString.h"
        pBomb->HandleMessage(static_cast<TObject *>(this), 0x89, TNULL);
#include "game/ALocaleString.h"
        SetState(2, -1.0f);
#include "game/ALocaleString.h"
    }
#include "game/ALocaleString.h"
    m_pHeldProp = TNULL;
#include "game/ALocaleString.h"
    m_fActionDelay = 5.0f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
TINT AFollowPositions::GetNumFollowers()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return m_iCount;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"

#include "game/ALocaleString.h"
// The original's last constant, -1.0f, is read by no code: a constant of a
#include "game/ALocaleString.h"
// function the linker removed (TSTRIPPED). This stand-in gives it.
#include "game/ALocaleString.h"
static TSTRIPPED TFLOAT APlayerEntity_StrippedConstant()
#include "game/ALocaleString.h"
{
#include "game/ALocaleString.h"
    return -1.0f;
#include "game/ALocaleString.h"
}
#include "game/ALocaleString.h"
