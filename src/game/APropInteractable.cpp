// Unit 0x7F1617F0-0x7F1684F4: APropInteractable. It also emits the inline
// destructor and vtables of its abstract base, ACarryableProp.
#pragma implementation "ACarryableProp.h"
#pragma implementation "AThrownPropFunctor.h"
#pragma implementation "ASnapToCallback.h"
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APropInteractable.h"
#include "game/APropBreakable.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTEntityManager.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/AProjectileGhostWail.h"
#include "game/ATimmy.h"
#include "game/APropSnapTo.h"
#include "game/APickup2.h"
#include "game/ARewardPickups.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ARandom.h"
#include "game/AExplosionManager.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEntityParams.h"
#include "game/AModelManager.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/AProjectileManager.h"
#include "game/APlayerManager.h"
#include "game/ASpawnRingManager.h"
#include "game/AEntityHash.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TMath.h"
#include "toshi/TLoopIndex.h"
#include "game/APickupKinds.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/ANamedAnimation.h"
#include "game/ANamedAnimationSet.h"
#include "game/AProjectileDebris.h"
#include "game/AIceCube.h"

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi"); // 2 pi

extern const TVector4 g_vPropPulseColour __asm__("g_vPropPulseColour"); // the glow colour

TFLOAT cosf(TFLOAT a_fAngle) __asm__("cosf"); // cos

extern TPString8 g_strAnimShake __asm__("g_strAnimShake");

extern TPString8 g_strExplosionBarrel __asm__("g_strExplosionBarrel");

extern TPString8 g_strExplosionGlass __asm__("g_strExplosionGlass");

extern TPString8 g_strDdtrooperExplodeDark __asm__("g_strDdtrooperExplodeDark");

extern TPString8 g_strDdtrooperExplodeLight __asm__("g_strDdtrooperExplodeLight");

// Helpers in other units (names from their addresses).

// The random-position helpers (defined in game/ARandomHelpers.cpp, whose header
// declares their results). GetRandomInBox is declared void here, as this TU's
// caller saw it in the original (the definition returns the vector): only
// the void declaration sets up the arguments in the original's order (see
// docs/prodg_notes.md, "An unused return value changes the order of constant
// arguments"). The mangled name is unchanged, as the return type is not
// mangled. GetRandomThrowVelocity returns its vector by value.
void GetRandomInBox(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2);

TVector4 GetRandomThrowVelocity(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2);

TINT GetRandomInt(TINT a_iMin, TINT a_iMax);

TINT GetAttackPlayer(TINT a_iUnk) __asm__("GetAttackPlayer__Fi");

TBOOL IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");

TBOOL IsAttack(TINT a_iUnk) __asm__("IsAttack__Fi");

TBOOL IsPropAttack(TINT a_iUnk) __asm__("IsPropAttack__Fi");

TINT GetAttackDamage(TINT a_iUnk) __asm__("GetAttackDamage__Fi"); // an attack's damage

TFLOAT sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf"); // sqrt

TDEFINE_CLASS(APropInteractable, AWorldPropAnimated, 0x10000, 16);

static TVector4 s_vThrowImpulse(4.0f, -8.0f, 4.0f, 1.0f);

static TVector4 s_vFullScale(1.0f, 1.0f, 1.0f, 1.0f);

static TPString8Static s_strCarShrink("dw_02_carshrinkl");

static TPString8Static s_strEntityInstance15("NToons Entity Instance15");

static TPString8Static s_strEntityInstance111("NToons Entity Instance111");

// Entity-hash callback used by the interactable's searches (UpdatePhysics,
// Unk96). Its vtable is _vt.21ASplashDamageCallback (slot 1 is ASplashDamageCallback::Accept,
// Unk1). The other callback, AThrownPropFunctor (include/game/AThrownPropFunctor.h, vtable
// _vt.18AThrownPropFunctor), filters the sweep tests.
class ASplashDamageCallback : public AEntityHashCallback {
public:
    ASplashDamageCallback(ANTWorldEntity *a_pEntity) : m_pEntity4(a_pEntity) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity4; // 0x4
};

// The functions below are inline members in the original: GCC emits them
// after the static initialiser, in the order it reads them (AThrownPropFunctor's
// destructor, in its header, comes after them).
inline TBOOL APropInteractable::CanBeThrown()
{
    if (m_oFlags1D0.m_au[0] & 4)
        return 1;
    return 0;
}

inline TBOOL APropInteractable::IsHeld()
{
    if (m_oFlags1D0.m_au[0] & 0x04000000)
        return 1;
    return 0;
}

inline TINT APropInteractable::IsDead() { return m_iHitPointsLeft <= 0; }

inline TBOOL APropInteractable::IsShakable()
{
    if (m_oFlags1D0.m_au[0] & 0x20)
        return 1;
    return 0;
}

inline void APropInteractable::SetHurtsOnTouch(TUnk7F16810C a_eOn) { m_oFlags1D0.Set(7, a_eOn); }

inline void APropInteractable::SetShielded(TUnk7F16810C a_eOn) { m_oFlags1D0.Set(8, a_eOn); }

inline APropHitListener *APropInteractable::GetHitListener() { return (APropHitListener *)m_iHitListener; }

inline TINT APropInteractable::CanBeFrozen()
{
    if (m_oFlags1D0.m_au[0] & 0x40)
        return 1;
    return 0;
}

inline void APropInteractable::SetFreezeable(TUnk7F16810C a_eOn) { m_oFlags1D0.Set(6, a_eOn); }

inline TINT APropInteractable::GetSplashDamage() { return m_iSplashDamage; }

inline TINT APropInteractable::IsVisible()
{
    TINT iResult = 0;
    if (m_pAnimatable->GetModelInstance()->m_iFlags & 1) {
        iResult = 1;
    } else {
        TBOOL bModel = m_pFilter1F4 != TNULL;
        if (bModel) {
            if (m_pFilter1F4->m_iFlags & 1)
                iResult = 1;
        }
    }
    return iResult;
}

inline TFLOAT APropInteractable::GetEyeHeight() { return GetHalfSize()->y * 0.5f; }

// Accepts the other interactable and breakable props.
inline TBOOL ASplashDamageCallback::Accept(ANTWorldEntity *a_pEntity)
{
    if (m_pEntity4 != a_pEntity) {
        if (a_pEntity->IsA(&APropInteractable::ms_oClass) ||
            a_pEntity->IsA(&APropBreakable::ms_oClass))
            return TTRUE;
        if (a_pEntity->IsA(&APlayerEntity::ms_oClass))
            return TFALSE;
    }
    return TFALSE;
}

// After ASplashDamageCallback: the original writes these classes' vtables first (the
// last class defined comes first: ASnapToCallback, AThrownPropFunctor, ASplashDamageCallback).
#include "game/AThrownPropFunctor.h"
#include "game/ASnapToCallback.h"

// The entity whose TObject part (at 0x18) a slot-33 event names.
static inline ANTWorldEntity *SenderEntity(void *a_pUnk) { return (ANTWorldEntity *)((TUINT8 *)a_pUnk - 0x18); }

APropInteractable::APropInteractable(TINT a_iUnk1, TINT a_iUnk2)
    : ACarryableProp(),
      m_vPropVelocity(TVector4::VEC_ZERO),
      m_fObjectWeight(1.0f),
      m_pPropThrower(TNULL),
      m_vRespawnPosition(TVector4::VEC_ZERO),
      m_iPropState(0),
      m_fRespawn(3.0f),
      m_fRespawnTime(0.0f),
      m_fDamping(0.4f),
      m_fGroundFriction(0.1f),
      m_iHitPoints(-1),
      m_iHitPointsLeft(-1),
      m_fSplashDamageRadius(0.0f),
      m_iSplashDamage(0),
      m_fUnk1C0(0.0f),
      m_fDestructionDelay(-1.0f),
      m_iType1D4(0),
      m_fHitCooldown(0.4f),
      m_fShrinkTime(-1.0f),
      m_pFilter1F8(TNULL),
      m_pFullSizeCollision(TNULL),
      m_iShrinkState(0),
      m_vShrinkScale(TVector4::VEC_ZERO),
      m_fRattleTime(0.0f),
      m_fRattleDelay(20.0f),
      m_vShrunkenScale(0.5f, 0.5f, 0.5f, 1.0f),
      m_fScaleProgress(1.0f),
      m_iNoOfPickups(0),
      m_iPickupType(-1),
      m_iBroken(0),
      m_pPickupTarget(TNULL),
      m_oClasses254(&g_oGlobalAllocator, 0, 8),
      m_oClasses26C(&g_oGlobalAllocator, 0, 4),
      m_oClasses284(&g_oGlobalAllocator, 0, 4),
      m_oClasses29C(&g_oGlobalAllocator, 0, 4),
      m_iCauseDamageOnTouch(0),
      m_fRandomAnimationDelay(0.0f),
      m_iNumRandomAnimations(0),
      m_strRandomAnimation((T2Allocator *)TNULL),
      m_fMaxRandomAnimTime(5.0f),
      m_fMinRandomAnimTime(8.0f),
      m_fInitialDelayRandomAnim(0.0f),
      m_iHitListener(0),
      m_pAnimation304(TNULL),
      m_fGhostAlphaTime(0.0f),
      m_qTargetRotation(g_oIdentityQuat),
      m_qStartRotation(g_oIdentityQuat),
      m_fPullRate(1.0f),
      m_fPullTime(0.0f),
      m_pAnimation33C(TNULL),
      m_iCallback(0),
      m_iCallbackArg(0),
      m_iPropMaterial(10),
      m_iNumExplosions(0),
      m_iLastAttack(-1)
{
    m_ucEntityBits |= 0x80;
    AFlagWord &rFlags = m_oFlags1D0;
    rFlags.Set(24, a_iUnk1);
    rFlags.Set(25, a_iUnk2);
    rFlags.m_au[0] = 2;
    m_pFilter1F8 = new ACollisionObject(this, -1);
    for (TINT i = 4; i >= 0; i--)
        m_apAnimations2F0[i] = TNULL;
}

APropInteractable::~APropInteractable()
{
    m_pCollision = m_pFullSizeCollision;
    AModelInstance *pModel = m_pFilter1F4;
    if (pModel) {
        m_pFilter1F4 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_pFilter1F8->m_pList)
        m_pFilter1F8->m_pList->Destruct(3);
    delete m_pFilter1F8;
    if (m_pAnimatable) {
        for (TINT i = 0; i < m_iNumRandomAnimations; i++) {
            if (m_apAnimations2F0[i]) {
                m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_apAnimations2F0[i]);
                delete m_apAnimations2F0[i];
            }
        }
    }
    DeleteNamedAnimation(m_pAnimation304);
    DeleteNamedAnimation(m_pAnimation33C);
}

// Reads the prop's properties. Not matched (155 differ, same 983
// instructions): the original keeps &m_oFlags1D0 in r29 (here r31), and its
// first flag store also goes through it.
void APropInteractable::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);
    if (m_iTouchKnockback != 0 || m_iTouchDamage > 0)
        m_oFlags1D0.Set(7, TTRUE);
    AFlagWord &rFlags = m_oFlags1D0;
    m_pFullSizeCollision = m_pCollision;
    a_pProperties->GetFloat(m_fObjectWeight, "ObjectWeight");
    TBOOL bThrow;
    a_pProperties->GetIntAsBool(bThrow, "BreakOnThrow");
    rFlags.Set(25, bThrow);
    a_pProperties->GetIntAsBool(bThrow, "DamageEnemies");
    rFlags.Set(24, bThrow);
    a_pProperties->GetValue(m_fRespawn, "Respawn");
    m_fRespawnTime = m_fRespawn;
    if (m_fRespawn >= 0.0f)
        rFlags.Set(3, TTRUE);
    TBOOL bCanBeThrown;
    if (a_pProperties->GetIntAsBool(bCanBeThrown, "CanBeThrown"))
        rFlags.Set(2, bCanBeThrown);
    TBOOL bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "Freezeable");
    rFlags.Set(6, bValue);
    TINT iHitPoints;
    a_pProperties->GetValue(iHitPoints, "HitPoints");
    m_iHitPointsLeft = iHitPoints;
    m_iHitPoints = iHitPoints;
    bValue = TFALSE;
    a_pProperties->GetFlag(bValue, "Pickupable");
    rFlags.Set(1, bValue);
    TPString8 strSize;
    a_pProperties->GetValue(strSize, "PropSize");
    m_iType1D4 = GetSizeByName(strSize.GetString());
    bValue = TFALSE;
    a_pProperties->GetValue(m_fDestructionDelay, "DestructionDelay");
    bValue = TFALSE;
    a_pProperties->GetFlag(bValue, "TriggerOnDestroy");
    rFlags.Set(16, bValue);
    bValue = TFALSE;
    a_pProperties->GetFlag(bValue, "TriggerOnInteract");
    rFlags.Set(17, bValue);
    bValue = TFALSE;
    a_pProperties->GetFlag(bValue, "TriggerOnTouch");
    rFlags.Set(18, bValue);
    bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "TriggerOnShake");
    rFlags.Set(19, bValue);
    bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "TriggerOnSpecialAttack");
    rFlags.Set(20, bValue);
    bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "TriggerOnFrozen");
    rFlags.Set(21, bValue);
    bValue = TFALSE;
    a_pProperties->GetFlag(bValue, "TriggerOnce");
    rFlags.Set(13, bValue);
    bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "ShakeOnce");
    rFlags.Set(14, bValue);
    bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "InteractOnce");
    rFlags.Set(15, bValue);
    a_pProperties->GetString(m_strAnimationOnDestroy, "AnimationOnDestroy");
    a_pProperties->GetString(m_strAnimationOnInteract, "AnimationOnInteract");
    a_pProperties->GetString(m_strAnimationOnTouch, "AnimationOnTouch");
    a_pProperties->GetString(m_strAnimationOnTrigger, "AnimationOnTrigger");
    a_pProperties->GetString(m_strAnimationOnFrozen, "AnimationOnFrozen");
    a_pProperties->GetString(m_strAnimationOnAttack, "AnimationOnAttack");
    bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "DestroyOnInteract");
    rFlags.Set(23, bValue);
    bValue = TFALSE;
    a_pProperties->GetIntAsBool(bValue, "DestroyOnTrigger");
    rFlags.Set(22, bValue);
    bValue = TFALSE;
    a_pProperties->GetFlag(bValue, "Shakable");
    rFlags.Set(5, bValue);
    if (rFlags.IsBitSet(5)) {
        TPString8 strPickupType;
        a_pProperties->GetString(strPickupType, "PickupType");
        m_iPickupType = GetPickupKind(strPickupType.GetString());
        TINT iCount;
        a_pProperties->GetInt(iCount, "NoOfPickups");
        m_iNoOfPickups = iCount;
        a_pProperties->GetString(m_strPickupTarget24C, "PickupTarget");
    }
    a_pProperties->GetIntAsBool(m_iCauseDamageOnTouch, "CauseDamageOnTouch");
    // One property pointer for the five lists below (the original keeps it
    // in one register throughout).
    AEntityParam *pProperty = a_pProperties->FindParam("CanTriggerOnTouch");
    if (pProperty) {
        if (pProperty->m_iType == 7) {
            const char **pNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount; i++) {
                const TClass *pClass = TClass::Find(pNames[i], TNULL);
                if (pClass)
                    m_oClasses254.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pNames, TNULL);
            if (pClass)
                m_oClasses254.PushBack(pClass);
        }
    }
    pProperty = a_pProperties->FindParam("CanTriggerOnSpecialAttack");
    if (pProperty) {
        if (pProperty->m_iType == 7) {
            const char **pNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount; i++) {
                const TClass *pClass = TClass::Find(pNames[i], TNULL);
                if (pClass)
                    m_oClasses26C.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pNames, TNULL);
            if (pClass)
                m_oClasses26C.PushBack(pClass);
        }
    }
    pProperty = a_pProperties->FindParam("CanDamageOnAttack");
    if (pProperty) {
        if (pProperty->m_iType == 7) {
            const char **pNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount; i++) {
                const TClass *pClass = TClass::Find(pNames[i], TNULL);
                if (pClass)
                    m_oClasses284.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pNames, TNULL);
            if (pClass)
                m_oClasses284.PushBack(pClass);
        }
    }
    pProperty = a_pProperties->FindParam("CanAnimateOnAttack");
    if (pProperty) {
        if (pProperty->m_iType == 7) {
            const char **pNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount; i++) {
                const TClass *pClass = TClass::Find(pNames[i], TNULL);
                if (pClass)
                    m_oClasses29C.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pNames, TNULL);
            if (pClass)
                m_oClasses29C.PushBack(pClass);
        }
    }
    a_pProperties->GetFlag(bValue, "Shrinkable");
    rFlags.Set(0, bValue);
    if (rFlags.IsBitSet(0)) {
        TPString8 strModel;
        a_pProperties->GetValue(strModel, "ShrukenModel");
        m_pFilter1F4 = g_pModelManager->CreateInstance(TString8(strModel.GetString()));
        m_pFilter1F4->SetVisible(0);
        ACollisionModelSet *pSet = m_pFilter1F4->m_pModel->m_pCollision;
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        pList->Create(pSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
        m_pFilter1F8->m_pList = pList;
        TFLOAT fScale;
        if (a_pProperties->GetFloat(fScale, "ShrinkScale") == TTRUE && fScale > 0.0f) {
            m_vShrunkenScale.x = m_vShrunkenScale.y = m_vShrunkenScale.z = fScale * 0.01f;
        } else {
            a_pProperties->GetFloat(m_vShrunkenScale.x, "ShrinkScaleX");
            a_pProperties->GetFloat(m_vShrunkenScale.y, "ShrinkScaleY");
            a_pProperties->GetFloat(m_vShrunkenScale.z, "ShrinkScaleZ");
            m_vShrunkenScale.x *= 0.01f;
            m_vShrunkenScale.y *= 0.01f;
            m_vShrunkenScale.z *= 0.01f;
        }
        rFlags.Set(4, TTRUE);
    }
    pProperty = a_pProperties->FindParam("RandomAnimations");
    if (pProperty) {
        if (pProperty->m_iType == 7) {
            const char **pNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount && i <= 4; i++) {
                m_aAnimations2DC[i] = TPString8::Create(TStringPools::GetTPString8Pool(), pNames[i]);
                m_iNumRandomAnimations++;
            }
        } else {
            m_aAnimations2DC[0] = TPString8::Create(TStringPools::GetTPString8Pool(), (const char *)pProperty->m_pNames);
            m_iNumRandomAnimations++;
        }
    }
    a_pProperties->GetFloat(m_fMaxRandomAnimTime, "MaxRandomAnimTime");
    a_pProperties->GetFloat(m_fMinRandomAnimTime, "MinRandomAnimTime");
    a_pProperties->GetFloat(m_fInitialDelayRandomAnim, "InitialDelayRandomAnim");
    a_pProperties->GetFloat(m_fSplashDamageRadius, "SplashDamageRadius");
    TINT iSplashDamage;
    a_pProperties->GetInt(iSplashDamage, "SplashDamage");
    m_iSplashDamage = iSplashDamage;
    {
        TPString8 strType;
        a_pProperties->GetString(strType, "ExplosionType");
        SetMaterialByName(strType.GetString());
    }
}

void APropInteractable::RespawnProp()
{
    SetVisible(1);
    SetPosition(m_vRespawnPosition);
    ASpawnRingManager::ms_pSingleton->Spawn(this);
    m_iPropState = 0;
    m_oFlags1D0.Set(29, TFALSE);
    SetHeldLook(0);
    m_iHitPointsLeft = m_iHitPoints;
}

// Slot 11, the update: the glow when a player is near, the state timers,
// the shrink/grow animation, then the random animations.
void APropInteractable::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);
    if (m_fShrinkTime > 0.0f)
        m_fShrinkTime -= a_fDeltaTime;
    if (CanBeFrozen() != 0 && m_iPropState != 10) {
        TBOOL bNear = TFALSE;
        for (TINT i = 0; i <= 3; i++) {
            APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
            if (pPlayer && pPlayer->IsPlayerControlled() == TTRUE) {
                if (AGameplayData::ms_pSingleton->m_pGeneral->m_fPlayerNearDistanceSq >=
                    TVector4::DistanceSqXZ(GetTranslation(), pPlayer->m_vTranslation)) {
                    bNear = TTRUE;
                    break;
                }
            }
        }
        if (bNear == TTRUE) {
            m_fGhostAlphaTime += a_fDeltaTime;
            TVector4 vColour = g_vPropPulseColour * ((1.0f - cosf(m_fGhostAlphaTime * g_fTwoPi)) * 0.5f);
            m_pAnimatable->GetModelRef()->m_vHitColour = vColour;
        } else if (m_fGhostAlphaTime != 0.0f) {
            m_fGhostAlphaTime += a_fDeltaTime;
            TFLOAT fGlow = (1.0f - cosf(m_fGhostAlphaTime * g_fTwoPi)) * 0.5f;
            if (fGlow <= 0.1f) {
                m_fGhostAlphaTime = 0.0f;
            } else {
                TVector4 vColour = g_vPropPulseColour * fGlow;
                m_pAnimatable->GetModelRef()->m_vHitColour = vColour;
            }
        } else {
            m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
        }
    } else if (IsPhaseable() == 0) {
        m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
        m_fGhostAlphaTime = 0.0f;
    }

    m_fHitCooldown -= a_fDeltaTime;
    switch (m_iPropState) {
    case 10:
        if (m_pAnimation33C == TNULL)
            m_pAnimatable->KillAllAnimations();
        else if (!m_pAnimatable->IsPlayingAnimation(m_strAnimationOnFrozen))
            m_pAnimatable->PlayAnimation(m_strAnimationOnFrozen);
        break;
    case 1:
        m_fRespawnTime -= a_fDeltaTime;
        if (m_fRespawnTime <= 0.0f) {
            RespawnProp();
            m_ucEntityBits &= ~0x40;
        }
        break;
    case 5:
        m_fDestructionTime -= a_fDeltaTime;
        if (m_fDestructionTime <= 0.0f)
            Break();
        break;
    case 6:
        m_fDestructionTime -= a_fDeltaTime;
        if (m_fDestructionTime <= 0.0f)
            FinishBreaking();
        break;
    case 8:
        m_fDestructionTime -= a_fDeltaTime;
        if (m_fDestructionTime <= 0.0f)
            m_iPropState = 0;
        break;
    case 9:
        UpdatePhysics(a_fDeltaTime);
        break;
    }

    switch (m_iShrinkState) {
    case 2:
        if (m_fScaleProgress < 1.0f) {
            m_fScaleProgress += a_fDeltaTime;
            TFLOAT fProgress = m_fScaleProgress;
            TFLOAT fT = TMath::Min(fProgress, 1.0f);
            TVector4 vScale = s_vFullScale - (s_vFullScale - m_vShrunkenScale) * fT;
            m_pAnimatable->GetModelRef()->m_vScale = vScale;
            if (*m_pAnimatable->GetModelRef()->GetModelName() == *(const TString8 *)s_strCarShrink.m_oString) {
                if (TPString8(m_strEntityName) == s_strEntityInstance15.m_oString)
                    ANTWorldEntity::SetHalfSize(TVector4(vScale.z, vScale.x, vScale.y, 1.0f));
                else if (TPString8(m_strEntityName) == s_strEntityInstance111.m_oString)
                    ANTWorldEntity::SetHalfSize(TVector4(vScale.z, vScale.x, vScale.y, 1.0f));
                else
                    ANTWorldEntity::SetHalfSize(m_vShrinkScale * vScale);
            } else {
                ANTWorldEntity::SetHalfSize(m_vShrinkScale * vScale);
            }
        } else {
            m_iShrinkState = 3;
            m_pFilter1F4->SetVisible(1);
            m_pAnimatable->GetModelRef()->SetVisible(0);
            m_fScaleProgress = 0.0f;
        }
        break;
    case 4:
        if (m_fScaleProgress + m_fScaleProgress < 1.0f) {
            m_fScaleProgress += a_fDeltaTime;
            TFLOAT fProgress = m_fScaleProgress + m_fScaleProgress;
            TFLOAT fT = TMath::Min(fProgress, 1.0f);
            TVector4 vScale = m_vShrunkenScale + (s_vFullScale - m_vShrunkenScale) * fT;
            m_pAnimatable->GetModelRef()->m_vScale = vScale;
        } else {
            m_iShrinkState = 0;
        }
        break;
    case 3:
        if (!m_oFlags1D0.IsSet(0x10)) {
            m_fRattleTime -= a_fDeltaTime;
            if (m_fRattleTime <= 0.0f) {
                // CONSTLOCAL: the function matches only with this constant in a local; the
                // name is a guess.
                TINT iStateGrowBack = 4;
                if (HasRoomToGrow()) {
                    m_pCollision = m_pFullSizeCollision;
                    m_iShrinkState = iStateGrowBack;
                    m_pFilter1F4->SetVisible(0);
                    m_pAnimatable->GetModelRef()->SetVisible(1);
                    ANTWorldEntity::SetHalfSize(m_vShrinkScale);
                    ASoundManager::ms_pSingleton->PlayCue3D(0x49, m_vTranslation.AsVector3(), -1.0f);
                } else {
                    m_fRattleTime = 0.5f;
                }
            }
        }
        break;
    }
    UpdateRandomAnimation(a_fDeltaTime);
}

void APropInteractable::ApplySplashDamage()
{
    ASplashDamageCallback oCallback(this);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, m_fSplashDamageRadius, &uiCount,
                                                                          &oCallback, 1, 0x1F4, 0);
    for (TUINT32 i = 0; i < uiCount; i++)
        pResults[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 0x6A, &m_vTranslation);
}

void APropInteractable::PreRenderUpdate()
{
    ANTWorldEntityAnimated::PreRenderUpdate();
}

// Moves the prop by its velocity (0x170): turns it upright over time, adds
// gravity, sweeps its box along the move, and bounces it off what it hits.
// Not matched (16 differ): the original keeps &vNormal in r30 from before
// the reflection's dot product, and sets up the OnTouched call's last
// argument and vtable load in another order.
void APropInteractable::UpdatePhysics(TFLOAT a_fDeltaTime)
{
    if (((m_ucEntityBits >> 4) & 1) == 0 && m_oFlags1D0.IsBitSet(30) == TTRUE)
        return;
    if (GetTranslation().y > 200.0f)
        return;
    if (m_oFlags1D0.IsBitSet(31) == TTRUE && m_fPullTime * m_fPullRate <= 1.0f) {
        m_fPullTime += a_fDeltaTime;
        TFLOAT fProgress = m_fPullTime * m_fPullRate;
        TQuaternion oQuat;
        TMatrix44 oMatrix;
        TFLOAT fT = TMath::Min(1.0f, fProgress);
        TQuaternion::Slerp(oQuat, m_qStartRotation, m_qTargetRotation, fT);
        oMatrix.SetFromQuaternion(oQuat);
        oMatrix.SetTranslation(GetTranslation());
        SetMatrix(oMatrix);
    }
    m_vPropVelocity.y += a_fDeltaTime * 18.0f;
    if (m_vPropVelocity.y > 18.0f)
        m_vPropVelocity.y = 18.0f;
    if (m_vPropVelocity.MagnitudeSq() <= 0.0f)
        return;

    TVector4 vNormal;
    TVector4 vDir = m_vPropVelocity * a_fDeltaTime;
    TFLOAT fDistance = vDir.Magnitude();
    vDir.Divide(fDistance);
    AThrownPropFunctor oCallback(this);
    if (m_oFlags1D0.IsBitSet(27))
        oCallback.m_pThrower = m_pPropThrower;
    TINT iOut;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    ACollisionObject *pHit = (ACollisionObject *)pWorld->CollideSweptAABB(
        GetCentre(), *GetHalfSize(), vDir, &fDistance, &vNormal, 0.0f, &iOut, m_pCollision, &oCallback, 0,
        m_iCollisionFlags, 0x27);
    if (m_oFlags1D0.IsBitSet(27) == TTRUE && oCallback.m_iHitThrower == 0)
        m_oFlags1D0.Set(27, TFALSE);

    if (pHit == TNULL) {
        SetPosition(GetTranslation() + vDir * (fDistance * 0.95f));
        if (m_oFlags1D0.IsBitSet(31) == TTRUE) {
            ANTWorldEntity *pTarget = m_pMovingTo;
            if (TVector4::DistanceSqXZ(GetTranslation(), pTarget->m_vTranslation) < 0.01f) {
                m_vPropVelocity.x = m_vPropVelocity.z = 0.0f;
                pTarget->OnTriggered(this, 0);
                m_pMovingTo = TNULL;
                m_oFlags1D0.Set(31, TFALSE);
            }
        }
    } else {
        if (m_oFlags1D0.IsBitSet(28) == TTRUE) {
            if (m_oFlags1D0.IsBitSet(25))
                HandleMessage(static_cast<TObject *>(this), 0x6E, TNULL);
            if (m_oFlags1D0.IsBitSet(24)) {
                ASplashDamageCallback oFinder(this);
                TUINT32 uiCount = 0;
                AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, 1.0f, &uiCount,
                                                                                      &oFinder, 1, 0x1F4, 0);
                for (TUINT32 i = 0; i < uiCount; i++)
                    pResults[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 0x6F, &m_vTranslation);
            }
            m_oFlags1D0.Set(28, TFALSE);
        }
        if (pHit->m_pOwner->IsA(&ANTWorldEntity::ms_oClass)) {
            TObject &rObject = *pHit->m_pOwner;
            TPString8 strName;
            ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
            rEntity.OnTouched(*static_cast<TObject *>(this), &pHit->m_vCentre, &vNormal, &strName);
        }
        if (m_vPropVelocity.Magnitude() < a_fDeltaTime * 18.0f) {
            m_vPropVelocity = TVector4::VEC_ZERO;
            if (m_iPropState != 1 && pHit->m_iOwnerKind == 0)
                m_iPropState = pHit->m_iOwnerKind;
            m_oFlags1D0.Set(30, TTRUE);
        } else {
            TFLOAT fDot = TVector4::DotProduct3(m_vPropVelocity, vNormal);
            TVector4 vReflect = vNormal;
            vReflect *= fDot + fDot;
            m_vPropVelocity -= vReflect;
            m_vPropVelocity.Multiply(m_fDamping);
            TVector4 vDown = TVector4::VEC_NEGY;
            TFLOAT fUp = TMath::Abs(TVector4::DotProduct3(vNormal, vDown));
            if (fUp > g_fEpsilon) {
                m_vPropVelocity.x -= m_vPropVelocity.x * m_fGroundFriction * fUp;
                m_vPropVelocity.z -= m_vPropVelocity.z * m_fGroundFriction * fUp;
            }
        }
    }
}

// Plays one of the random animations when its timer runs out.
void APropInteractable::UpdateRandomAnimation(TFLOAT a_fDeltaTime)
{
    if (m_iNumRandomAnimations <= 0)
        return;
    m_fInitialDelayRandomAnim -= a_fDeltaTime;
    if (m_fInitialDelayRandomAnim >= 0.0f)
        return;
    m_fRandomAnimationDelay -= a_fDeltaTime;
    if (m_fRandomAnimationDelay > 0.0f)
        return;
    if (m_strRandomAnimation.Length() == 0) {
        TINT iIndex = GetRandomInt(0, m_iNumRandomAnimations);
        if (m_pAnimatable->HasAnimation(
                TPString8::Create(TStringPools::GetTPString8Pool(), *(const TString8 *)m_aAnimations2DC[iIndex]))) {
            if (m_pAnimatable->PlayAnimation(
                    TPString8::Create(TStringPools::GetTPString8Pool(), *(const TString8 *)m_aAnimations2DC[iIndex])))
                m_strRandomAnimation = *(const TString8 *)m_aAnimations2DC[iIndex];
        }
    } else {
        if (!m_pAnimatable->IsAnimationDone(TPString8::Create(TStringPools::GetTPString8Pool(), m_strRandomAnimation)))
            return;
        m_strRandomAnimation = "";
        TFLOAT fDelay = m_fMinRandomAnimTime;
        ARandom::GetSingleton()->m_oRandom.RandRaw();
        m_fRandomAnimationDelay = fDelay;
        if (m_pAnimatable->HasAnimation(m_strDefaultAnimation))
            m_pAnimatable->PlayAnimation(m_strDefaultAnimation);
    }
}

// Slot 33: an event from a_pUnk (a TObject). 0x88 picks the prop up, 0x89
// and 0x8A throw it (at the snap-to prop in reach, if any), 0x8E puts it
// down, 4 and 5 shrink it; attacks animate, trigger and damage it.
void APropInteractable::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    m_iLastAttack = a_iUnk;
    if ((TUINT)(a_iUnk - 1) <= 1) {
        if (m_fShrinkTime >= 0.0f)
            return;
        m_fShrinkTime = 0.7f;
    }
    switch (a_iUnk) {
    case 0x88:
        m_oFlags1D0.Set(26, TTRUE);
        m_pPropThrower = SenderEntity(a_pUnk);
        PlayStateNamedAnimation(m_strAnimationOnInteract);
        TriggerOnUse();
        break;
    case 0x89:
    case 0x8A: {
        TVector4 vDir;
        ANTWorldEntity *pTarget = FindSnapTo();
        if (pTarget) {
            vDir = pTarget->GetTranslation() - GetTranslation();
            vDir.NormaliseXZ();
            TBOOL bReach = TFALSE;
            TVector4 vFacing = m_pPropThrower->GetFacing();
            if (vDir.x * vFacing.x + vDir.z * vFacing.z > 0.0f ||
                TVector4::DistanceXZ(pTarget->GetTranslation(), GetTranslation()) < 0.25f)
                bReach = TTRUE;
            if (bReach) {
                TFLOAT fTime = sqrtf(TMath::Abs(GetTranslation().y - pTarget->GetTranslation().y) * 2.0f * (1.0f / 18.0f));
                m_vPropVelocity = pTarget->GetTranslation() - GetTranslation();
                m_vPropVelocity.y = 0.0f;
                m_vPropVelocity.Divide(fTime);
                TFLOAT fSpeed = m_vPropVelocity.Magnitude();
                if (fSpeed > 5.0f || fSpeed < 0.5f) {
                    TMath::Clip(fSpeed, 0.5f, 5.0f);
                    fTime = TVector4::DistanceXZ(GetTranslation(), pTarget->GetTranslation()) / fSpeed;
                    m_vPropVelocity = (pTarget->GetTranslation() - GetTranslation()) / fTime;
                    m_vPropVelocity.y = TMath::Abs(GetTranslation().y - pTarget->GetTranslation().y) / fTime - fTime * 9.0f;
                }
                m_oFlags1D0.Set(31, TTRUE);
                m_pMovingTo = pTarget;
                if (fTime > 0.3f) {
                    m_qStartRotation.MatToQuat(GetTransform());
                    m_qTargetRotation.MatToQuat(pTarget->GetTransform());
                    m_fPullTime = 0.0f;
                    m_fPullRate = 1.0f / fTime;
                } else {
                    TMatrix44 oTransform = pTarget->GetTransform();
                    oTransform.GetTranslation() = m_vTranslation;
                    SetMatrix(oTransform);
                }
                goto thrown;
            }
        }
        {
            // DEADLOCAL: the facing is at 0x30 in the original's frame and nothing
            // touches the 16 bytes before it here (as in APropPickupable); the type
            // and name are guesses.
            TVector4 vUnused;
            m_oFlags1D0.Set(31, TFALSE);
            m_pMovingTo = TNULL;
            m_vPropVelocity = m_pPropThrower->GetFacing();
            m_vPropVelocity.w = 1.0f;
            m_vPropVelocity.NormaliseXZ();
            if (a_iUnk == 0x89) {
                m_vPropVelocity.x *= 1.5f;
                m_vPropVelocity.z *= 1.5f;
                m_vPropVelocity.y = -1.5f;
            } else {
                TFLOAT fX = s_vThrowImpulse.x / m_fObjectWeight;
                TFLOAT fZ = s_vThrowImpulse.z / m_fObjectWeight;
                m_vPropVelocity.y = s_vThrowImpulse.y / m_fObjectWeight;
                m_vPropVelocity.x *= fX;
                m_vPropVelocity.z *= fZ;
            }
        }
    thrown:
        m_oFlags1D0.Set(27, TTRUE);
        m_oFlags1D0.Set(28, a_iUnk == 0x8A);
        m_oFlags1D0.Set(30, TFALSE);
        m_oFlags1D0.Set(26, TFALSE);
        m_iPropState = 9;
        break;
    }
    case 4:
    case 5:
        if (CanBeShrunk()) {
            m_iShrinkState = 2;
            m_pCollision = m_pFilter1F8;
            m_fRattleTime = m_fRattleDelay;
            m_fScaleProgress = 0.0f;
            ASoundManager::ms_pSingleton->PlayCue3D(0x48, m_vTranslation.AsVector3(), -1.0f);
            if (m_iType1D4 == 2)
                m_iType1D4 = 1;
            else if (m_iType1D4 == 1)
                m_iType1D4 = 0;
        }
        break;
    case 0x11:
        if (m_iPropState == 10 && m_pIceCube) {
            m_pIceCube->Explode();
            m_pIceCube = TNULL;
        }
        break;
    case 0x8E:
        if (m_iShrinkState == 0) {
            if (m_oFlags1D0.IsBitSet(11) && m_oFlags1D0.IsBitSet(15))
                break;
            PlayStateNamedAnimation(m_strAnimationOnInteract);
            TriggerOnUse();
            if (m_oFlags1D0.IsBitSet(23))
                Break();
            m_oFlags1D0.Set(11, TTRUE);
        }
        break;
    case 0x6E:
        m_iHitPointsLeft = 0;
    case 0x38:
    case 0x6A:
    default:
        if (IsBusy())
            break;
        if (!IsAttack(a_iUnk) && !IsPropAttack(a_iUnk))
            break;
        if (m_iType1D4 != 0 && (m_iType1D4 != 1 || !IsPickupHitAttack(a_iUnk)))
            break;
        if (m_strAnimationOnAttack.GetString8().Length() > 0 && !m_oFlags1D0.IsBitSet(12)) {
            if (m_oClasses29C.Size() == 0 || IsInClassList((TObject *)a_pUnk, &m_oClasses29C)) {
                PlayStateNamedAnimation(m_strAnimationOnAttack);
                m_oFlags1D0.Set(12, TTRUE);
            }
        } else if (!(m_oFlags1D0.IsBitSet(10) && m_oFlags1D0.IsBitSet(14))) {
            if (m_pAnimation304 && !m_pAnimatable->IsPlayingAnimation(g_strAnimShake))
                m_pAnimatable->PlayAnimation(g_strAnimShake);
            m_oFlags1D0.Set(10, TTRUE);
        }
        if (m_oFlags1D0.IsBitSet(20) &&
            (m_oClasses26C.Size() == 0 || IsInClassList((TObject *)a_pUnk, &m_oClasses26C)))
            TriggerPropTargets();
        if (m_oFlags1D0.IsBitSet(5) && IsPlayerAttack(a_iUnk)) {
            if (m_iHitPointsLeft < 0 && m_iBroken == 0) {
                ThrowPickups(a_iUnk);
                m_iBroken = 1;
            }
            if (m_oFlags1D0.IsBitSet(19))
                TriggerPropTargets();
            if (GetHitListener()) {
                GetHitListener()->OnPropHit(a_pUnk, a_iUnk, a_pOut);
                SetHitListener(0);
            }
        }
        if (a_iUnk == 0x68 || (m_iHitPointsLeft >= 0 && m_fHitCooldown <= 0.0f && IsHitBy((TObject *)a_pUnk))) {
            m_fHitCooldown = 0.4f;
            TINT16 iDamage;
            switch (a_iUnk) {
            case 0x6A:
                iDamage = static_cast<APropInteractable *>(SenderEntity(a_pUnk))->GetSplashDamage();
                m_iHitPointsLeft -= iDamage;
                break;
            case 6:
                m_iHitPointsLeft--;
                break;
            case 0x68:
                m_iHitPointsLeft -= (TINT8)GetAttackDamage(0x68) * 100;
                break;
            default:
                iDamage = GetAttackDamage(a_iUnk);
                m_iHitPointsLeft -= iDamage;
                break;
            }
            if (m_iHitPointsLeft <= 0) {
                if (m_fDestructionDelay <= 0.0f) {
                    Break();
                } else {
                    m_fDestructionTime = m_fDestructionDelay;
                    m_iPropState = 5;
                }
            }
        }
        break;
    }
}

TBOOL APropInteractable::IsPickupHitAttack(TINT a_iAttack)
{
    TBOOL b = 0;
    if ((a_iAttack == 0x36) || (a_iAttack == 0x12) || (a_iAttack == 0x13) ||
        (a_iAttack == 0x14) || (a_iAttack == 0x15) || (a_iAttack == 0x6E) ||
        (a_iAttack == 0x68))
        b = 1;
    return b;
}

TBOOL APropInteractable::IsHitBy(TObject *a_pObject)
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x100))
        b = TFALSE;
    if (b)
        return TFALSE;
    TBOOL b2 = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x40))
        b2 = TFALSE;
    if (b2 && m_iPropState != 10)
        return TFALSE;
    if (m_oClasses284.Size() == 0)
        return TTRUE;
    return IsInClassList(a_pObject, &m_oClasses284);
}

void APropInteractable::ThrowPickups(TINT a_iUnk)
{
    if (m_iNoOfPickups > 0) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        APlayerEntity *pPlayer = pPlayers->GetPlayer(GetAttackPlayer(a_iUnk));
        if (pPlayer) {
            TVector4 vDir = pPlayer->m_vTranslation - GetTranslation();
            vDir.Normalise();
            for (TINT i = 0; i < m_iNoOfPickups; i++) {
                TINT iType = PickRandomPickup(m_iPickupType);
                TVector4 vTo;
                TVector4 vFrom = vDir;
                GetRandomInBox(vTo, &vFrom, 2, 4, 4.0f, 10.0f);
                APickup2 *pPickup = static_cast<APickup2 *>(ARewardPickups::ms_pSingleton->TakePickup(iType));
                if (pPickup) {
                    if (((const TString8 *)m_strPickupTarget24C)->Length() > 0) {
                        m_pPickupTarget = ANTWorldEntity::FindEntity(m_strPickupTarget24C);
                        pPickup->AddTarget(m_pPickupTarget);
                    }
                    pPickup->SetPosition(m_vTranslation);
                    pPickup->SetMatrix(GetTransform());
                    pPickup->Throw(this, vTo);
                }
            }
        }
    }
}

void APropInteractable::PlayStateNamedAnimation(TPString8 a_strName)
{
    if (a_strName.GetString8().Length() > 0) {
        m_pAnimatable->KillAllAnimations();
        m_fDestructionTime = PlayNamedAnimation(a_strName, 1.0f, TFALSE);
        if (m_iPropState == 0)
            m_iPropState = 8;
    }
}

void APropInteractable::TriggerOnUse()
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x20000))
        b = TFALSE;
    if (b)
        TriggerPropTargets();
}

void APropInteractable::TriggerOnBreak()
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x10000))
        b = TFALSE;
    if (b)
        TriggerPropTargets();
}

void APropInteractable::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_oFlags1D0.IsSet(0x80))
        ANTWorldEntity::OnTouched(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
    if (m_iPropState == 0)
        PlayStateNamedAnimation(m_strAnimationOnTouch);
    if (m_oFlags1D0.IsSet(0x40000) && IsInClassList(&a_rObject, &m_oClasses254))
        TriggerPropTargets();
    if (m_iCauseDamageOnTouch == 1)
        HandleMessage(&a_rObject, 0x38, a_pUnk);
}

void APropInteractable::TriggerPropTargets()
{
    if (m_oFlags1D0.IsSet(0x200) && m_oFlags1D0.IsSet(0x2000))
        return;
    if (!GetFirstTarget()) {
        TString8 strName = GetTargetName(0);
        if (strName.Length() != 0) {
            ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), strName));
            if (pEntity)
                SetTargetEntity(pEntity, 0);
        }
    }
    TriggerAllTargets(this);
    m_oFlags1D0.Set(9, TTRUE);
}

void APropInteractable::SetHeldLook(TINT a_iUnk)
{
    m_oFlags1D0.Set(29, a_iUnk);
    TINT iShow = a_iUnk;
    if (iShow != 0) {
        TBOOL bPlain;
        {
            TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
            bPlain = oModel->HasSkinMaterial() ^ 1;
        }
        if (bPlain)
            iShow = 0;
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        AModelInstance *pModel = oModel;
        if (iShow)
            pModel->m_iFlags |= 8;
        else
            pModel->m_iFlags &= ~8;
    }
    if (a_iUnk == 1) {
        m_pCollision->m_iFlags = 0x10;
        m_iCollisionFlags = 0x50;
    } else {
        m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
        m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags & ~0x10;
    }
}

// Finds the explosion bones ("explosion01".."explosion04"), sets up the
// model, builds the random animations, and reads the starting rotation.
void APropInteractable::PostCreate()
{
    TString8 strName;
    for (TINT i = 0; i < 4; i++) {
        strName.Format("explosion0%d", i + 1);
        m_aiBones34C[i] = m_pAnimatable->GetModelRef()->FindBone(strName);
        if (m_aiBones34C[i] != -1)
            m_iNumExplosions++;
    }
    if (m_iNumExplosions == 0)
        m_iNumExplosions = 1;
    if (!m_oFlags1D0.IsBitSet(1))
        m_oFlags1D0.Set(2, TFALSE);
    if (m_oFlags1D0.IsBitSet(0) && m_iType1D4 == 0)
        m_oFlags1D0.Set(0, TFALSE);
    if (m_oFlags1D0.IsBitSet(1)) {
        if (m_iType1D4 == 0)
            m_pAnimatable->GetModelRef()->HasSkinMaterial();
        if (m_iType1D4 == 1 && m_oFlags1D0.IsBitSet(0))
            m_pFilter1F4->HasSkinMaterial();
    }
    m_pAnimatable->GetModelRef()->SetPhase1();
    m_pAnimatable->GetModelRef()->m_iFlags &= ~8;
    m_vRespawnPosition = m_vTranslation;
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    for (TINT i = 0; i < m_iNumRandomAnimations; i++) {
        m_apAnimations2F0[i] = new ANamedAnimation(&g_oGlobalAllocator);
        ANamedAnimationSettings oVec;
        TBOOL bResult = m_apAnimations2F0[i]->Create(&m_aAnimations2DC[i],
                                                         m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
        if (bResult) {
            pSet->AddAnimation(m_apAnimations2F0[i]);
        } else {
            delete m_apAnimations2F0[i];
            m_apAnimations2F0[i] = TNULL;
        }
    }
    m_pAnimation304 = CreateNamedAnimation(g_strAnimShake, 1.0f, 0);
    if (m_strAnimationOnFrozen.GetString8().Length() > 0)
        m_pAnimation33C = CreateNamedAnimation(m_strAnimationOnFrozen, 1.0f, 0);
    AAnimatableObjectManager::ms_pSingleton->AddBreakpoints(m_pAnimatable);
    m_qStartRotation.MatToQuat(GetTransform());
    m_qTargetRotation.MatToQuat(GetTransform());
}

TINT APropInteractable::IsBusy()
{
    TINT iResult = 0;
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x04000000))
        b = TFALSE;
    if (b) {
        iResult = 1;
    } else {
        TINT i = m_iPropState;
        if (i != 0 && i != 9)
            iResult = 1;
    }
    return iResult;
}

TBOOL APropInteractable::CanBePickedUpBy(ANTWorldEntity *a_pOther)
{
    if (m_iType1D4 == 2)
        return TFALSE;
    TBOOL bTimmy = TFALSE;
    if (a_pOther && m_iType1D4 == 1 && m_oFlags1D0.IsBitSet(1) && a_pOther->IsA(&ATimmy::ms_oClass) &&
        ((ANTCharEntity *)a_pOther)->m_iWeapon == 2)
        bTimmy = TTRUE;
    if (!(m_oFlags1D0.IsBitSet(1) && (m_iType1D4 != 1 || bTimmy) && !IsBusy() &&
          !m_oFlags1D0.IsBitSet(26)))
        return TFALSE;
    if (m_iPropState != 0) {
        if (m_iPropState != 9 || m_oFlags1D0.IsBitSet(30))
            return TTRUE;
        return TFALSE;
    }
    return TTRUE;
}

TINT APropInteractable::CanBePickedUp()
{
    if (m_iType1D4 == 1 && m_oFlags1D0.IsBitSet(1) && !IsBusy() && !m_oFlags1D0.IsBitSet(26)) {
        if (m_iPropState == 0 || (m_iPropState == 9 && m_oFlags1D0.IsBitSet(30)))
            return 1;
    }
    return 0;
}

TBOOL APropInteractable::CanInteract()
{
    TBOOL bResult = TFALSE;
    if (!IsBusy()) {
        if (m_oFlags1D0.IsBitSet(17) || m_oFlags1D0.IsBitSet(23) ||
            (m_oFlags1D0.IsBitSet(1) && m_iType1D4 != 2 &&
             (m_iPropState == 0 || (m_iPropState == 9 && m_oFlags1D0.IsBitSet(30)))))
            bResult = TTRUE;
    }
    return bResult;
}

TBOOL APropInteractable::IsAttackableProp()
{
    TBOOL bResult = 0;
    if (m_iHitPointsLeft >= 0) {
        bResult = TTRUE;
    } else {
        TBOOL b1 = TTRUE;
        if (!(m_oFlags1D0.m_au[0] & 0x20))
            b1 = TFALSE;
        if (b1) {
            TBOOL b2 = TTRUE;
            if (!(m_oFlags1D0.m_au[0] & 0x400))
                b2 = TFALSE;
            if (!b2)
                bResult = TTRUE;
            else {
                TBOOL b3 = TTRUE;
                if (!(m_oFlags1D0.m_au[0] & 0x4000))
                    b3 = TFALSE;
                if (!b3)
                    bResult = TTRUE;
            }
        }
    }
    return bResult;
}

TINT APropInteractable::CanBeShrunk()
{
    if (!m_oFlags1D0.IsSet(1) || IsBusy() || m_iShrinkState != 0)
        return 0;
    return 1;
}

bool APropInteractable::IsResizing()
{
    return (m_iPropState ^ 2) == 0;
}

TINT APropInteractable::IsResized()
{
    return (m_iPropState ^ 3) == 0;
}

// The size and material names are defined where the original has their
// strings.
static const TCHAR *s_aszSizes[] = { "Small", "Medium", "Large" };

TINT APropInteractable::GetSizeByName(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(a_szName, s_aszSizes[i], -1) == 0)
            return i;
    }
    return 0;
}

void APropInteractable::Break()
{
    StartBreakEffects();
    TBOOL bSound = TFALSE;
    if (m_iType1D4 == 1) {
        ASoundManager::ms_pSingleton->PlayCue3D(0xBA, m_vTranslation.AsVector3(), -1.0f);
        bSound = TTRUE;
    }
    for (TINT i = 0; i < m_oClasses284.Size(); i++) {
        if (m_oClasses284.At(i)->IsA(&AProjectileGhostWail::ms_oClass)) {
            ASoundManager::ms_pSingleton->PlayCue3D(0x81, m_vTranslation.AsVector3(), -1.0f);
            bSound = TTRUE;
        }
    }
    if (!bSound)
        ASoundManager::ms_pSingleton->PlayCue3D(0x11D, m_vTranslation.AsVector3(), -1.0f);
    TriggerOnBreak();
    TFLOAT f = PlayBreakAnimation();
    m_fDestructionTime = f;
    if (f <= 0.0f)
        FinishBreaking();
    else
        m_iPropState = 6;
}

void APropInteractable::FinishBreaking()
{
    if (IsPlayerAttack(m_iLastAttack) && m_iBroken == 0) {
        ThrowPickups(m_iLastAttack);
        m_iBroken = 1;
    }
    ThrowDebris();
    if (m_fSplashDamageRadius > 0.0f)
        ApplySplashDamage();
    m_pAnimatable->KillAllAnimations();
    SetVisible(0);
    if (m_pFilter1F4)
        m_pFilter1F4->SetVisible(0);
    m_pCollision->m_iFlags = 0;
    if (m_oFlags1D0.IsBitSet(3)) {
        m_iPropState = 1;
        m_fRespawnTime = m_fRespawn;
        SetVisible(0);
        m_ucEntityBits |= 0x40;
    } else {
        m_iPropState = 7;
        ANTWorldEntity::SetInHash(TFALSE);
    }
}

// Plays the destruction effects at the explosion bones.
// Debris pieces of each of the 11 kinds, per material (m_iUnk348). External,
// so it is written here, as in the original.
extern const TINT s_aaiAPropInteractableDebrisCounts[9][11] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0 },
    { 0, 3, 3, 0, 0, 0, 4, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

void APropInteractable::StartBreakEffects()
{
    TVector4 avPositions[4];
    TMatrix44 oBone;
    for (TINT i = 0; i < m_iNumExplosions; i++) {
        if (m_aiBones34C[i] != -1) {
            m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aiBones34C[i], oBone);
            avPositions[i] = oBone.GetTranslation();
        } else {
            avPositions[i] = m_vTranslation;
        }
    }
    for (TINT i = 0; i < m_iNumExplosions; i++) {
        switch (m_iPropMaterial) {
        case 1:
            AParticleManager::ms_pSingleton->StartEffect(g_strExplosionBarrel, avPositions[i], TVector4::VEC_NEGY, 1);
            break;
        case 5:
            AParticleManager::ms_pSingleton->StartEffect(g_strExplosionGlass, avPositions[i], TVector4::VEC_NEGY, 1);
            break;
        case 8:
            {
                AExplosionManager *pEffects = AExplosionManager::ms_pSingleton;
                pEffects->StartExplosion(GetCentre(), g_strDdtrooperExplodeLight, g_strDdtrooperExplodeDark,
                    TString8("fx_ddaytrooperexplosion"), TString8("fx_ddaytrooperexplosionadd"), 0,
                    TVector4(0.992157f, 0.55686f, 0.298039f, 1.0f), 1, 0.75f);
            }
            break;
        default:
            AParticleManager::ms_pSingleton->StartEffect(g_strExplosionBarrel, avPositions[i], TVector4::VEC_NEGY, 1);
            break;
        }
    }
}

static const TCHAR *s_aszMaterials[] = {
    "default", "barrel", "wood", "metal", "shell", "glass", "rock", "barricade", "machine"
};

void APropInteractable::SetMaterialByName(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 9; i++) {
        if (TStringManager::String8CompareNoCase(s_aszMaterials[i], a_szName, -1) == 0)
            m_iPropMaterial = i;
    }
}

// Throws out the material's debris, shared out over the explosion bones.
void APropInteractable::ThrowDebris()
{
    if (m_iPropMaterial == 10)
        return;
    TVector4 vDir = TVector4::VEC_ZERO;
    TVector4 vDebrisScale;
    TFLOAT fScaleX = 1.0f;
    TFLOAT fScaleY = 1.0f;
    TFLOAT fScaleZ = 1.0f;
    TMatrix44 oBone;
    TVector4 avPositions[4];
    TINT iPositions = m_iNumExplosions;
    for (TINT i = 0; i < m_iNumExplosions; i++) {
        if (m_aiBones34C[i] != -1) {
            m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aiBones34C[i], oBone);
            avPositions[i] = oBone.GetTranslation();
        } else {
            avPositions[i] = m_vTranslation;
        }
    }
    TVector4 *pPositions = avPositions;
    TVector4 vPos = *pPositions; // unused; the original still makes the copy
    TINT iPosition = 0;
    for (TINT iKind = 0; iKind <= 10; iKind++) {
        TINT iCount = s_aaiAPropInteractableDebrisCounts[m_iPropMaterial][iKind];
        TINT iPerPosition = iCount / iPositions;
        TINT iDone = 0;
        for (TLoopIndex it(0); it.Index() < s_aaiAPropInteractableDebrisCounts[m_iPropMaterial][iKind]; it++) {
            vDir = GetRandomThrowVelocity(2, 4.0f, 7.0f, 4);
            AProjectileDebris *pDebris =
                (AProjectileDebris *)AProjectileManager::ms_pSingleton->Fire(7, pPositions[iPosition], vDir);
            if (pDebris) {
                fScaleX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(GetHalfSize()->x, GetHalfSize()->x * 1.5f);
                fScaleY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(GetHalfSize()->y, GetHalfSize()->y * 1.5f);
                fScaleZ = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(GetHalfSize()->z, GetHalfSize()->z * 1.5f);
                TMath::Clip(fScaleX, 1.0f, 3.0f);
                TMath::Clip(fScaleY, 1.0f, 3.0f);
                TMath::Clip(fScaleZ, 1.0f, 3.0f);
                vDebrisScale = TVector4(fScaleX, fScaleY, fScaleZ, 1.0f);
                pDebris->SetMaterial(iKind, vDebrisScale);
                pDebris->m_pThrower = this;
            }
            iDone++;
            if (iDone >= iPerPosition && iDone < iCount) {
                iCount -= iPerPosition;
                iPositions--;
                iPerPosition = iCount / iPositions;
                iPosition++;
                iDone = 0;
            }
        }
    }
}

TFLOAT APropInteractable::PlayBreakAnimation()
{
    if (m_strAnimationOnDestroy.GetString8().Length() > 0)
        return PlayNamedAnimation(m_strAnimationOnDestroy, 1.0f, TFALSE);
    return 0.0f;
}

TBOOL APropInteractable::HasRoomToGrow()
{
    if (IsBusy())
        return TFALSE;
    TVector4 vPos = m_vTranslation;
    vPos.y -= m_vShrinkScale.y;
    return ACollisionManager2::ms_pSingleton->CollideAABB(vPos, &m_vShrinkScale, m_pCollision, TNULL, 2, 1, 0x27) == TNULL;
}

void APropInteractable::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    PlayStateNamedAnimation(m_strAnimationOnTrigger);
    if (m_oFlags1D0.IsSet(0x400000))
        Break();
}

void APropInteractable::SetHalfSize(const TVector4 &a_rcColour)
{
    ANTWorldEntity::SetHalfSize(a_rcColour);
    m_vShrinkScale = a_rcColour;
}

void APropInteractable::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::SetMatrix(a_rcTransform);
    if (m_pFilter1F4)
        m_pFilter1F4->SetMatrix(a_rcTransform);
    m_pFilter1F8->m_vCentre = m_vTranslation;
}

void APropInteractable::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);
    if (m_pFilter1F4)
        m_pFilter1F4->SetPosition(m_vTranslation);
    m_pFilter1F8->m_vCentre = m_vTranslation;
}

// (Not matched: the original's "found" jumps to the empty list's
// bFound = TTRUE; a `goto` past the loop gives that, `break` doesn't.)
TBOOL APropInteractable::IsInClassList(TObject *a_pObject, TClassVector *a_pList)
{
    TBOOL bFound = TFALSE;
    if (a_pList->IsEmpty()) {
        bFound = TTRUE;
    } else {
        for (TINT i = 0; i < a_pList->Size(); i++) {
            const TClass *pClass = a_pList->At(i);
            if (a_pObject->GetClass() == pClass) {
                // A goto, not a break: a break jumps to the loop's own end,
                // and GCC then rotates the loop with this block inside it.
                bFound = TTRUE;
                goto done;
            }
        }
    }
done:
    return bFound;
}

TBOOL APropInteractable::SetHitListener(TINT a_iUnk)
{
    if (m_iHitListener != 0)
        return 0;
    m_iHitListener = a_iUnk;
    return 1;
}

void APropInteractable::GetIceCubeSize(TVector4 &a_rOut)
{
    ANTWorldEntity::GetIceCubeSize(a_rOut);
    TVector4 v(1.2f, 1.2f, 1.2f, 1.0f);
    a_rOut.Multiply(v);
}

void APropInteractable::OnFrozen(TINT a_iUnk)
{
    if (a_iUnk) {
        m_iPropState = 0xA;
        m_fHitCooldown = 0.4f;
        TBOOL b = TTRUE;
        if (!(m_oFlags1D0.m_au[0] & 0x200000))
            b = TFALSE;
        if (b)
            TriggerPropTargets();
    } else {
        m_iPropState = a_iUnk;
    }
}

void APropInteractable::OnIceCubeBroken()
{
    if (m_iHitPointsLeft >= 0) {
        TFLOAT f = m_fDestructionDelay;
        if (f <= 0.0f) {
            Break();
        } else {
            m_fDestructionTime = f;
            m_iPropState = 5;
        }
    } else {
        OnFrozen(0);
    }
    TINT iFunc = m_iCallback;
    if (iFunc) {
        TINT i = m_iCallbackArg;
        ((void (*)(APropInteractable *, TINT))iFunc)(this, i);
    }
}

ANTWorldEntity *APropInteractable::FindSnapTo()
{
    ASnapToCallback oFilter;
    TUINT32 uiCount;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->FindNearEntity(this, &uiCount, &oFilter, 1, 0x1F4);
    ANTWorldEntity *pFound = TNULL;
    TFLOAT fMaxDistSq = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (static_cast<APropSnapTo *>(pResults[i].m_pEntity)->CanSnap() != TTRUE)
            continue;
        if (TVector4::DistanceSq(m_pPropThrower->m_vTranslation, pResults[i].m_pEntity->m_vTranslation) >= fMaxDistSq)
            continue;
        TVector4 vA = m_pPropThrower->GetCentre();
        TVector4 vB = pResults[i].m_pEntity->GetCentre();
        if (IsInsideBoxAt(vA, vB, *pResults[i].m_pEntity->GetHalfSize()))
            pFound = pResults[i].m_pEntity;
    }
    return pFound;
}

TBOOL APropInteractable::IsInsideBoxAt(const TVector4 &a_rcPos, const TVector4 &a_rcCentre, const TVector4 &a_rcExtent)
{
    TBOOL bIn = TFALSE;
    if (a_rcPos.x >= a_rcCentre.x - a_rcExtent.x && a_rcPos.x <= a_rcCentre.x + a_rcExtent.x &&
        a_rcPos.y >= a_rcCentre.y - a_rcExtent.y && a_rcPos.y <= a_rcCentre.y + a_rcExtent.y &&
        a_rcPos.z >= a_rcCentre.z - a_rcExtent.z)
        bIn = a_rcPos.z <= a_rcCentre.z + a_rcExtent.z;
    return bIn;
}

void APropInteractable::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    if (m_oFlags1D0.IsSet(1) && m_pFilter1F4 && m_iShrinkState == 3)
        m_pFilter1F4->SetVisible(a_iUnk);
}

void APropInteractable::OnReleased()
{
    m_oFlags1D0.Set(26, TFALSE);
    m_pPropThrower = TNULL;
}

TFLOAT APropInteractable::GetMarkerHeight()
{
    TBOOL bExtra = (TPString8(m_strEntityName) == s_strEntityInstance15.m_oString || TPString8(m_strEntityName) == s_strEntityInstance111.m_oString) && m_iShrinkState == 3;
    if (bExtra)
        return ANTWorldEntity::GetMarkerHeight() + 0.5f;
    return ANTWorldEntity::GetMarkerHeight();
}

// The collision callback's slot 7: a_pEntity is the collision object hit.
inline TBOOL AThrownPropFunctor::HitIgnorableObject(ANTWorldEntity *a_pEntity)
{
    ACollisionObject *pHit = (ACollisionObject *)a_pEntity;
    if (pHit->m_pOwner == m_pThrower) {
        m_iHitThrower = 1;
        return TTRUE;
    }
    return TFALSE;
}

// The collision callback's slot 5: tells the entity that owns the object hit
// that the prop touched it.
inline TBOOL AThrownPropFunctor::HitNonSolidObject(ACollisionObject *a_pHit)
{
    if (a_pHit->m_pOwner->IsA(&ANTWorldEntity::ms_oClass)) {
        TVector4 vZero = TVector4::VEC_ZERO;
        TPString8 strName;
        TObject &rObject = *a_pHit->m_pOwner;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        rEntity.OnTouched(*(TObject *)m_pOwner, &a_pHit->m_vCentre, &vZero, &strName);
    }
    return TFALSE;
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT APropInteractable_StrippedConstant() { return -1.0f; }
