// Unit 0x7F1617F0-0x7F1684F4: APropInteractable. It also emits the inline
// destructor and vtables of its abstract base, TUnk7F168064.
#pragma implementation "TUnk7F168064.h"
#pragma implementation "TUnk7F168320.h"
#pragma implementation "TUnk7F0A7C68.h"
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
#include "game/TUnk7F14A874.h"
#include "game/TUnk80197CFC.h"
#include "game/ARandom.h"
#include "game/TUnk80195DB8.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk7F1FE320.h"
#include "game/AEntityHash.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TMath.h"
#include "game/TUnk7F16C240.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/TUnk7F022F6C.h"
#include "game/ANamedAnimationSet.h"
#include "game/AProjectileDebris.h"
#include "game/AIceCube.h"

extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");

extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

extern const TFLOAT lbl_801984F0 __asm__("lbl_801984F0");

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0"); // 2 pi

extern const TVector4 lbl_8012A6D0 __asm__("lbl_8012A6D0"); // the glow colour

TFLOAT Unk7F312390(TFLOAT a_fAngle) __asm__("fn_7F312390"); // cos

extern TPString8 lbl_80196E78 __asm__("lbl_80196E78");

extern TPString8 lbl_80196F5C __asm__("lbl_80196F5C");

extern TPString8 lbl_80196F64 __asm__("lbl_80196F64");

extern TPString8 lbl_80196F14 __asm__("lbl_80196F14");

extern TPString8 lbl_80196F18 __asm__("lbl_80196F18");

// Helpers in other units (names from their addresses).
TINT Unk7F16C240(TINT a_iType) __asm__("fn_7F16C240");

// The random-position helpers (defined in game/Unk7F1AA84C.cpp, whose header
// declares their results). Unk7F1AA84C is declared void here, as this TU's
// caller saw it in the original (the definition returns the vector): only
// the void declaration sets up the arguments in the original's order (see
// docs/prodg_notes.md, "An unused return value changes the order of constant
// arguments"; APropBreakable declares Unk7F1AAA8C the same way). The
// mangled name is unchanged, as the return type is not mangled.
void Unk7F1AA84C(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2);

TVector4 &Unk7F1AAA8C(TVector4 &a_rOut, TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2);

TINT Unk7F1AAE10(TINT a_iMin, TINT a_iMax);

TINT Unk7F076FD0(TINT a_iUnk) __asm__("fn_7F076FD0");

TBOOL Unk7F0776EC(TINT a_iUnk) __asm__("fn_7F0776EC");

TBOOL Unk7F07768C(TINT a_iUnk) __asm__("fn_7F07768C");

TBOOL Unk7F077714(TINT a_iUnk) __asm__("fn_7F077714");

TINT Unk7F0768D4(TINT a_iUnk) __asm__("fn_7F0768D4"); // an attack's damage

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088"); // sqrt

TDEFINE_CLASS(APropInteractable, AWorldPropAnimated, 0x10000, 16);

static TVector4 lbl_8012B330(4.0f, -8.0f, 4.0f, 1.0f);

static TVector4 lbl_8012B340(1.0f, 1.0f, 1.0f, 1.0f);

static TPString8Static s_strCarShrink("dw_02_carshrinkl");

static TPString8Static s_strEntityInstance15("NToons Entity Instance15");

static TPString8Static s_strEntityInstance111("NToons Entity Instance111");

// Entity-hash callback used by the interactable's searches (Unk7F164210,
// Unk96). Its vtable is lbl_80088438 (slot 1 is fn_7F168248, Unk1).
// The other callback, TUnk7F168320 (include/game/TUnk7F168320.h, vtable
// lbl_800883E8), filters the sweep tests.
class TUnk7F168248 : public AEntityHashCallback {
public:
    TUnk7F168248(ANTWorldEntity *a_pEntity) : m_pEntity4(a_pEntity) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity4; // 0x4
};

// After TUnk7F168248: the original writes these classes' vtables first (the
// last class defined comes first: TUnk7F0A7C68, TUnk7F168320, TUnk7F168248).
#include "game/TUnk7F168320.h"
#include "game/TUnk7F0A7C68.h"

// The entity whose TObject part (at 0x18) a slot-33 event names.
static inline ANTWorldEntity *SenderEntity(void *a_pUnk) { return (ANTWorldEntity *)((TUINT8 *)a_pUnk - 0x18); }

APropInteractable::APropInteractable(TINT a_iUnk1, TINT a_iUnk2)
    : TUnk7F168064(),
      m_vUnk170(TVector4::VEC_ZERO),
      m_fUnk180(1.0f),
      m_pUnk184(TNULL),
      m_vUnk190(TVector4::VEC_ZERO),
      m_iUnk1A0(0),
      m_fUnk1A4(3.0f),
      m_fUnk1A8(0.0f),
      m_fUnk1AC(0.4f),
      m_fUnk1B0(0.1f),
      m_iUnk1B4(-1),
      m_iUnk1B6(-1),
      m_fUnk1B8(0.0f),
      m_iUnk1BC(0),
      m_fUnk1C0(0.0f),
      m_fUnk1C8(-1.0f),
      m_iType1D4(0),
      m_fUnk1EC(0.4f),
      m_fUnk1F0(-1.0f),
      m_pFilter1F8(TNULL),
      m_pUnk1FC(TNULL),
      m_iUnk200(0),
      m_vUnk210(TVector4::VEC_ZERO),
      m_fUnk220(0.0f),
      m_fUnk224(20.0f),
      m_vUnk230(0.5f, 0.5f, 0.5f, 1.0f),
      m_fUnk240(1.0f),
      m_iUnk244(0),
      m_iUnk246(-1),
      m_iUnk248(0),
      m_pUnk250(TNULL),
      m_oClasses254(&lbl_80197624, 0, 8),
      m_oClasses26C(&lbl_80197624, 0, 4),
      m_oClasses284(&lbl_80197624, 0, 4),
      m_oClasses29C(&lbl_80197624, 0, 4),
      m_iUnk2B4(0),
      m_fUnk2B8(0.0f),
      m_iUnk2BC(0),
      m_strUnk2C0((T2Allocator *)TNULL),
      m_fUnk2CC(5.0f),
      m_fUnk2D0(8.0f),
      m_fUnk2D4(0.0f),
      m_iUnk2D8(0),
      m_pAnimation304(TNULL),
      m_fUnk308(0.0f),
      m_qUnk310(lbl_8012EEC0),
      m_qUnk320(lbl_8012EEC0),
      m_fUnk330(1.0f),
      m_fUnk334(0.0f),
      m_pAnimation33C(TNULL),
      m_iUnk340(0),
      m_iUnk344(0),
      m_iUnk348(10),
      m_iUnk35C(0),
      m_iUnk360(-1)
{
    m_ucUnkB8 |= 0x80;
    TUnk7F161D0 &rFlags = m_oFlags1D0;
    rFlags.SetFlag(0x01000000, (TUnk7F16810C)a_iUnk1);
    rFlags.SetFlag(0x02000000, (TUnk7F16810C)a_iUnk2);
    rFlags.m_au[0] = 2;
    m_pFilter1F8 = new TUnk7F068444(this, -1);
    for (TINT i = 4; i >= 0; i--)
        m_apAnimations2F0[i] = TNULL;
}

APropInteractable::~APropInteractable()
{
    m_pUnk20 = m_pUnk1FC;
    AModelInstance *pModel = m_pFilter1F4;
    if (pModel) {
        m_pFilter1F4 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pFilter1F8->m_pList)
        m_pFilter1F8->m_pList->Unk7F067DFC(3);
    delete m_pFilter1F8;
    if (m_pAnimD0) {
        for (TINT i = 0; i < m_iUnk2BC; i++) {
            if (m_apAnimations2F0[i]) {
                m_pAnimD0->m_oUnk18.GetNamedAnimationSet()->Unk7F023B6C(m_apAnimations2F0[i]);
                delete m_apAnimations2F0[i];
            }
        }
    }
    Unk7F13E4D0(m_pAnimation304);
    Unk7F13E4D0(m_pAnimation33C);
}

// Reads the prop's properties. Not matched (155 differ, same 983
// instructions): the original keeps &m_oFlags1D0 in r29 (here r31), and its
// first flag store also goes through it.
void APropInteractable::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);
    if (m_iUnkC4 != 0 || m_iUnkC8 > 0)
        m_oFlags1D0.Set(7, TTRUE);
    TUnk7F161D0 &rFlags = m_oFlags1D0;
    m_pUnk1FC = m_pUnk20;
    a_pProperties->Unk7F069C10(m_fUnk180, "ObjectWeight");
    TBOOL bThrow;
    a_pProperties->Unk7F069CC4(bThrow, "BreakOnThrow");
    rFlags.SetFlag(0x02000000, (TUnk7F16810C)bThrow);
    a_pProperties->Unk7F069CC4(bThrow, "DamageEnemies");
    rFlags.SetFlag(0x01000000, (TUnk7F16810C)bThrow);
    a_pProperties->Unk7F069E78(m_fUnk1A4, "Respawn");
    m_fUnk1A8 = m_fUnk1A4;
    if (!(m_fUnk1A4 < 0.0f))
        rFlags.Set(3, TTRUE);
    TBOOL bCanBeThrown;
    if (a_pProperties->Unk7F069CC4(bCanBeThrown, "CanBeThrown"))
        rFlags.SetFlag(0x4, (TUnk7F16810C)bCanBeThrown);
    TBOOL bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "Freezeable");
    rFlags.SetFlag(0x40, (TUnk7F16810C)bValue);
    TINT iHitPoints;
    a_pProperties->Unk7F069E58(iHitPoints, "HitPoints");
    m_iUnk1B4 = iHitPoints;
    m_iUnk1B6 = iHitPoints;
    bValue = TFALSE;
    a_pProperties->Unk7F069E98(bValue, "Pickupable");
    rFlags.SetFlag(0x2, (TUnk7F16810C)bValue);
    TPString8 strSize;
    a_pProperties->Unk7F06A0D4(strSize, "PropSize");
    m_iType1D4 = Unk7F166A9C(strSize.GetString());
    bValue = TFALSE;
    a_pProperties->Unk7F069E78(m_fUnk1C8, "DestructionDelay");
    bValue = TFALSE;
    a_pProperties->Unk7F069E98(bValue, "TriggerOnDestroy");
    rFlags.SetFlag(0x10000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069E98(bValue, "TriggerOnInteract");
    rFlags.SetFlag(0x20000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069E98(bValue, "TriggerOnTouch");
    rFlags.SetFlag(0x40000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "TriggerOnShake");
    rFlags.SetFlag(0x80000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "TriggerOnSpecialAttack");
    rFlags.SetFlag(0x100000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "TriggerOnFrozen");
    rFlags.SetFlag(0x200000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069E98(bValue, "TriggerOnce");
    rFlags.SetFlag(0x2000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "ShakeOnce");
    rFlags.SetFlag(0x4000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "InteractOnce");
    rFlags.SetFlag(0x8000, (TUnk7F16810C)bValue);
    a_pProperties->Unk7F069F8C(m_strUnk1D8, "AnimationOnDestroy");
    a_pProperties->Unk7F069F8C(m_strUnk1DC, "AnimationOnInteract");
    a_pProperties->Unk7F069F8C(m_strUnk1E0, "AnimationOnTouch");
    a_pProperties->Unk7F069F8C(m_strUnk1E4, "AnimationOnTrigger");
    a_pProperties->Unk7F069F8C(m_strUnk338, "AnimationOnFrozen");
    a_pProperties->Unk7F069F8C(m_strUnk1E8, "AnimationOnAttack");
    bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "DestroyOnInteract");
    rFlags.SetFlag(0x800000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069CC4(bValue, "DestroyOnTrigger");
    rFlags.SetFlag(0x400000, (TUnk7F16810C)bValue);
    bValue = TFALSE;
    a_pProperties->Unk7F069E98(bValue, "Shakable");
    rFlags.SetFlag(0x20, (TUnk7F16810C)bValue);
    if (rFlags.IsBitSet(5)) {
        TPString8 strPickupType;
        a_pProperties->Unk7F069F8C(strPickupType, "PickupType");
        m_iUnk246 = Unk7F16C368(strPickupType.GetString());
        TINT iCount;
        a_pProperties->Unk7F069AA8(iCount, "NoOfPickups");
        m_iUnk244 = iCount;
        a_pProperties->Unk7F069F8C(m_strPickupTarget24C, "PickupTarget");
    }
    a_pProperties->Unk7F069CC4(m_iUnk2B4, "CauseDamageOnTouch");
    {
        TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("CanTriggerOnTouch");
        if (pProperty) {
            if (pProperty->m_iUnk08 == 7) {
                const char **pNames = pProperty->m_pUnk10;
                for (TINT i = 0; i < pProperty->m_iUnk0C; i++) {
                    const TClass *pClass = TClass::Find(pNames[i], TNULL);
                    if (pClass)
                        m_oClasses254.PushBack(pClass);
                }
            } else {
                const TClass *pClass = TClass::Find((const char *)pProperty->m_pUnk10, TNULL);
                if (pClass)
                    m_oClasses254.PushBack(pClass);
            }
        }
    }
    {
        TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("CanTriggerOnSpecialAttack");
        if (pProperty) {
            if (pProperty->m_iUnk08 == 7) {
                const char **pNames = pProperty->m_pUnk10;
                for (TINT i = 0; i < pProperty->m_iUnk0C; i++) {
                    const TClass *pClass = TClass::Find(pNames[i], TNULL);
                    if (pClass)
                        m_oClasses26C.PushBack(pClass);
                }
            } else {
                const TClass *pClass = TClass::Find((const char *)pProperty->m_pUnk10, TNULL);
                if (pClass)
                    m_oClasses26C.PushBack(pClass);
            }
        }
    }
    {
        TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("CanDamageOnAttack");
        if (pProperty) {
            if (pProperty->m_iUnk08 == 7) {
                const char **pNames = pProperty->m_pUnk10;
                for (TINT i = 0; i < pProperty->m_iUnk0C; i++) {
                    const TClass *pClass = TClass::Find(pNames[i], TNULL);
                    if (pClass)
                        m_oClasses284.PushBack(pClass);
                }
            } else {
                const TClass *pClass = TClass::Find((const char *)pProperty->m_pUnk10, TNULL);
                if (pClass)
                    m_oClasses284.PushBack(pClass);
            }
        }
    }
    {
        TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("CanAnimateOnAttack");
        if (pProperty) {
            if (pProperty->m_iUnk08 == 7) {
                const char **pNames = pProperty->m_pUnk10;
                for (TINT i = 0; i < pProperty->m_iUnk0C; i++) {
                    const TClass *pClass = TClass::Find(pNames[i], TNULL);
                    if (pClass)
                        m_oClasses29C.PushBack(pClass);
                }
            } else {
                const TClass *pClass = TClass::Find((const char *)pProperty->m_pUnk10, TNULL);
                if (pClass)
                    m_oClasses29C.PushBack(pClass);
            }
        }
    }
    a_pProperties->Unk7F069E98(bValue, "Shrinkable");
    rFlags.SetFlag(0x1, (TUnk7F16810C)bValue);
    if (rFlags.IsBitSet(0)) {
        TPString8 strModel;
        a_pProperties->Unk7F06A0D4(strModel, "ShrukenModel");
        m_pFilter1F4 = lbl_801958A0->Unk7F05F25C(TString8(strModel.GetString()));
        m_pFilter1F4->Unk7F05C010(0);
        TUnk7F067434 *pSet = m_pFilter1F4->m_pUnk18->m_pCollision;
        TUnk7F067DE0 *pList = new TUnk7F067DE0();
        pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)m_pAnimD0->GetModelRef()->m_pUnk04);
        m_pFilter1F8->m_pList = pList;
        TFLOAT fScale;
        if (a_pProperties->Unk7F069C10(fScale, "ShrinkScale") == TTRUE && !(fScale <= 0.0f)) {
            m_vUnk230.x = m_vUnk230.y = m_vUnk230.z = fScale * 0.01f;
        } else {
            a_pProperties->Unk7F069C10(m_vUnk230.x, "ShrinkScaleX");
            a_pProperties->Unk7F069C10(m_vUnk230.y, "ShrinkScaleY");
            a_pProperties->Unk7F069C10(m_vUnk230.z, "ShrinkScaleZ");
            m_vUnk230.x *= 0.01f;
            m_vUnk230.y *= 0.01f;
            m_vUnk230.z *= 0.01f;
        }
        rFlags.Set(4, TTRUE);
    }
    {
        TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("RandomAnimations");
        if (pProperty) {
            if (pProperty->m_iUnk08 == 7) {
                const char **pNames = pProperty->m_pUnk10;
                for (TINT i = 0; i < pProperty->m_iUnk0C && i <= 4; i++) {
                    m_aAnimations2DC[i] = TPString8::Create(TUnk80196050::GetTPString8Pool(), pNames[i]);
                    m_iUnk2BC++;
                }
            } else {
                m_aAnimations2DC[0] = TPString8::Create(TUnk80196050::GetTPString8Pool(), (const char *)pProperty->m_pUnk10);
                m_iUnk2BC++;
            }
        }
    }
    a_pProperties->Unk7F069C10(m_fUnk2CC, "MaxRandomAnimTime");
    a_pProperties->Unk7F069C10(m_fUnk2D0, "MinRandomAnimTime");
    a_pProperties->Unk7F069C10(m_fUnk2D4, "InitialDelayRandomAnim");
    a_pProperties->Unk7F069C10(m_fUnk1B8, "SplashDamageRadius");
    TINT iSplashDamage;
    a_pProperties->Unk7F069AA8(iSplashDamage, "SplashDamage");
    m_iUnk1BC = iSplashDamage;
    {
        TPString8 strType;
        a_pProperties->Unk7F069F8C(strType, "ExplosionType");
        Unk7F167048(strType.GetString());
    }
}

void APropInteractable::Unk7F163144()
{
    Unk7F08461C(1);
    Unk7F084118(m_vUnk190);
    TUnk7F1FE320::ms_pSingleton->Unk7F1FE384(this);
    TUnk7F16810C eOn = TUnk7F16810C_0;
    m_iUnk1A0 = 0;
    m_oFlags1D0.SetFlag(0x20000000, eOn);
    Unk84(0);
    m_iUnk1B6 = m_iUnk1B4;
}

// Slot 11, the update: the glow when a player is near, the state timers,
// the shrink/grow animation, then the random animations. Not matched (4
// differ): in the grow-back branch the original stores m_iUnk200 before it
// loads m_pFilter1F4 (with the stores the other way round, r0/r9 swap).
void APropInteractable::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);
    if (!(m_fUnk1F0 <= 0.0f))
        m_fUnk1F0 -= a_fDeltaTime;
    if (Unk7F08470C() != 0 && m_iUnk1A0 != 10) {
        TBOOL bNear = TFALSE;
        for (TINT i = 0; i <= 3; i++) {
            APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
            if (pPlayer && pPlayer->Unk7F080388() == TTRUE) {
                if (TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnkA8 >=
                    TVector4::DistanceSqXZ(GetTranslation(), pPlayer->m_vTranslation)) {
                    bNear = TTRUE;
                    break;
                }
            }
        }
        if (bNear == TTRUE) {
            m_fUnk308 += a_fDeltaTime;
            TVector4 vColour = lbl_8012A6D0 * ((1.0f - Unk7F312390(m_fUnk308 * lbl_801984D0)) * 0.5f);
            m_pAnimD0->GetModelRef()->m_vUnk50 = vColour;
        } else if (m_fUnk308 != 0.0f) {
            m_fUnk308 += a_fDeltaTime;
            TFLOAT fGlow = (1.0f - Unk7F312390(m_fUnk308 * lbl_801984D0)) * 0.5f;
            if (!(fGlow > 0.1f)) {
                m_fUnk308 = 0.0f;
            } else {
                TVector4 vColour = lbl_8012A6D0 * fGlow;
                m_pAnimD0->GetModelRef()->m_vUnk50 = vColour;
            }
        } else {
            m_pAnimD0->GetModelRef()->m_vUnk50 = TVector4::VEC_ZERO;
        }
    } else if (Unk7F13E2B8() == 0) {
        m_pAnimD0->GetModelRef()->m_vUnk50 = TVector4::VEC_ZERO;
        m_fUnk308 = 0.0f;
    }

    m_fUnk1EC -= a_fDeltaTime;
    switch (m_iUnk1A0) {
    case 10:
        if (m_pAnimation33C == TNULL)
            m_pAnimD0->KillAllAnimations();
        else if (!m_pAnimD0->Unk7F020E64(m_strUnk338))
            m_pAnimD0->PlayAnimation(m_strUnk338);
        break;
    case 1:
        m_fUnk1A8 -= a_fDeltaTime;
        if (!(m_fUnk1A8 > 0.0f)) {
            Unk7F163144();
            m_ucUnkB8 &= ~0x40;
        }
        break;
    case 5:
        m_fUnk1CC -= a_fDeltaTime;
        if (!(m_fUnk1CC > 0.0f))
            Unk7F166B04();
        break;
    case 6:
        m_fUnk1CC -= a_fDeltaTime;
        if (!(m_fUnk1CC > 0.0f))
            Unk7F166C10();
        break;
    case 8:
        m_fUnk1CC -= a_fDeltaTime;
        if (!(m_fUnk1CC > 0.0f))
            m_iUnk1A0 = 0;
        break;
    case 9:
        Unk7F164210(a_fDeltaTime);
        break;
    }

    switch (m_iUnk200) {
    case 2:
        if (!(m_fUnk240 >= 1.0f)) {
            m_fUnk240 += a_fDeltaTime;
            TFLOAT fProgress = m_fUnk240;
            TFLOAT fT = TMath::Min(fProgress, 1.0f);
            TVector4 vScale = lbl_8012B340 - (lbl_8012B340 - m_vUnk230) * fT;
            m_pAnimD0->GetModelRef()->m_vUnk20 = vScale;
            if (*m_pAnimD0->GetModelRef()->Unk7F05BBD0() == *(const TString8 *)s_strCarShrink.m_oString) {
                if (TPString8(m_strUnkB4) == s_strEntityInstance15.m_oString)
                    ANTWorldEntity::Unk7F082B04(TVector4(vScale.z, vScale.x, vScale.y, 1.0f));
                else if (TPString8(m_strUnkB4) == s_strEntityInstance111.m_oString)
                    ANTWorldEntity::Unk7F082B04(TVector4(vScale.z, vScale.x, vScale.y, 1.0f));
                else
                    ANTWorldEntity::Unk7F082B04(m_vUnk210 * vScale);
            } else {
                ANTWorldEntity::Unk7F082B04(m_vUnk210 * vScale);
            }
        } else {
            m_iUnk200 = 3;
            m_pFilter1F4->Unk7F05C010(1);
            m_pAnimD0->GetModelRef()->Unk7F05C010(0);
            m_fUnk240 = 0.0f;
        }
        break;
    case 4:
        if (!(m_fUnk240 + m_fUnk240 >= 1.0f)) {
            m_fUnk240 += a_fDeltaTime;
            TFLOAT fProgress = m_fUnk240 + m_fUnk240;
            TFLOAT fT = TMath::Min(fProgress, 1.0f);
            TVector4 vScale = m_vUnk230 + (lbl_8012B340 - m_vUnk230) * fT;
            m_pAnimD0->GetModelRef()->m_vUnk20 = vScale;
        } else {
            m_iUnk200 = 0;
        }
        break;
    case 3:
        if (!m_oFlags1D0.IsSet(0x10)) {
            m_fUnk220 -= a_fDeltaTime;
            if (!(m_fUnk220 > 0.0f)) {
                if (Unk7F16770C()) {
                    m_pUnk20 = m_pUnk1FC;
                    m_iUnk200 = 4;
                    m_pFilter1F4->Unk7F05C010(0);
                    m_pAnimD0->GetModelRef()->Unk7F05C010(1);
                    ANTWorldEntity::Unk7F082B04(m_vUnk210);
                    ASoundManager::ms_pSingleton->Unk7F03CE84(0x49, m_vTranslation.AsVector3(), -1.0f);
                } else {
                    m_fUnk220 = 0.5f;
                }
            }
        }
        break;
    }
    Unk7F164960(a_fDeltaTime);
}

void APropInteractable::Unk96()
{
    TUnk7F168248 oCallback(this);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vTranslation, &uiCount, &oCallback, 1, 0x1F4, 0, m_fUnk1B8);
    for (TUINT32 i = 0; i < uiCount; i++)
        pResults[i].m_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x6A, &m_vTranslation);
}

void APropInteractable::Unk7F083C50()
{
    ANTWorldEntityAnimated::Unk7F083C50();
}

// Moves the prop by its velocity (0x170): turns it upright over time, adds
// gravity, sweeps its box along the move, and bounces it off what it hits.
// Not matched (16 differ): the original keeps &vNormal in r30 from before
// the reflection's dot product, and sets up the Unk7F0836B8 call's last
// argument and vtable load in another order.
void APropInteractable::Unk7F164210(TFLOAT a_fDeltaTime)
{
    if (((m_ucUnkB8 >> 4) & 1) == 0 && m_oFlags1D0.IsBitSet(30) == TTRUE)
        return;
    if (GetTranslation().y > 200.0f)
        return;
    if (m_oFlags1D0.IsBitSet(31) == TTRUE && !(m_fUnk334 * m_fUnk330 > 1.0f)) {
        m_fUnk334 += a_fDeltaTime;
        TFLOAT fProgress = m_fUnk334 * m_fUnk330;
        TQuaternion oQuat;
        TMatrix44 oMatrix;
        TFLOAT fT = TMath::Min(1.0f, fProgress);
        TQuaternion::Slerp(oQuat, m_qUnk320, m_qUnk310, fT);
        oMatrix.SetFromQuaternion(oQuat);
        oMatrix.SetTranslation(GetTranslation());
        Unk7F083FF4(oMatrix);
    }
    m_vUnk170.y += a_fDeltaTime * 18.0f;
    if (!(m_vUnk170.y <= 18.0f))
        m_vUnk170.y = 18.0f;
    if (m_vUnk170.MagnitudeSq() <= 0.0f)
        return;

    TVector4 vNormal;
    TVector4 vDir = m_vUnk170 * a_fDeltaTime;
    TFLOAT fDistance = vDir.Magnitude();
    vDir.Divide(fDistance);
    TUnk7F168320 oCallback(this);
    if (m_oFlags1D0.IsBitSet(27))
        oCallback.m_pUnk8 = m_pUnk184;
    TINT iOut;
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    TUnk7F068444 *pHit = (TUnk7F068444 *)pWorld->Unk7F063110(
        Unk7F0847A8(), *Unk7F084640(), vDir, &fDistance, &vNormal, 0.0f, &iOut, m_pUnk20, &oCallback, 0,
        m_iUnk24, 0x27);
    if (m_oFlags1D0.IsBitSet(27) == TTRUE && oCallback.m_iUnkC == 0)
        m_oFlags1D0.Set(27, TFALSE);

    if (pHit == TNULL) {
        Unk7F084118(GetTranslation() + vDir * (fDistance * 0.95f));
        if (m_oFlags1D0.IsBitSet(31) == TTRUE) {
            ANTWorldEntity *pTarget = m_pUnk30C;
            if (!(TVector4::DistanceSqXZ(GetTranslation(), pTarget->m_vTranslation) >= 0.01f)) {
                m_vUnk170.x = m_vUnk170.z = 0.0f;
                pTarget->Unk7F08467C(this, 0);
                m_pUnk30C = TNULL;
                m_oFlags1D0.Set(31, TFALSE);
            }
        }
    } else {
        if (m_oFlags1D0.IsBitSet(28) == TTRUE) {
            if (m_oFlags1D0.IsBitSet(25))
                Unk7F084650(static_cast<TObject *>(this), 0x6E, TNULL);
            if (m_oFlags1D0.IsBitSet(24)) {
                TUnk7F168248 oFinder(this);
                TUINT32 uiCount = 0;
                AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
                    &m_vTranslation, &uiCount, &oFinder, 1, 0x1F4, 0, 1.0f);
                for (TUINT32 i = 0; i < uiCount; i++)
                    pResults[i].m_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x6F, &m_vTranslation);
            }
            m_oFlags1D0.Set(28, TFALSE);
        }
        if (pHit->m_pUnk34->IsA(&ANTWorldEntity::ms_oClass)) {
            TObject &rObject = *pHit->m_pUnk34;
            TPString8 strName;
            ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
            rEntity.Unk7F0836B8(*static_cast<TObject *>(this), &pHit->m_vUnk10, &vNormal, &strName);
        }
        if (!(m_vUnk170.Magnitude() >= a_fDeltaTime * 18.0f)) {
            m_vUnk170 = TVector4::VEC_ZERO;
            if (m_iUnk1A0 != 1 && pHit->m_iUnk3C == 0)
                m_iUnk1A0 = pHit->m_iUnk3C;
            m_oFlags1D0.Set(30, TTRUE);
        } else {
            TFLOAT fDot = TVector4::DotProduct3(m_vUnk170, vNormal);
            TVector4 vReflect = vNormal;
            vReflect *= fDot + fDot;
            m_vUnk170 -= vReflect;
            m_vUnk170.Multiply(m_fUnk1AC);
            TVector4 vDown = TVector4::VEC_NEGY;
            TFLOAT fUp = TMath::Abs(TVector4::DotProduct3(vNormal, vDown));
            if (!(fUp <= lbl_801984F0)) {
                m_vUnk170.x -= m_vUnk170.x * m_fUnk1B0 * fUp;
                m_vUnk170.z -= m_vUnk170.z * m_fUnk1B0 * fUp;
            }
        }
    }
}

// Plays one of the random animations when its timer runs out.
void APropInteractable::Unk7F164960(TFLOAT a_fDeltaTime)
{
    if (m_iUnk2BC <= 0)
        return;
    m_fUnk2D4 -= a_fDeltaTime;
    if (m_fUnk2D4 >= 0.0f)
        return;
    m_fUnk2B8 -= a_fDeltaTime;
    if (m_fUnk2B8 > 0.0f)
        return;
    if (m_strUnk2C0.Length() == 0) {
        TINT iIndex = Unk7F1AAE10(0, m_iUnk2BC);
        if (m_pAnimD0->Unk7F020C54(
                TPString8::Create(TUnk80196050::GetTPString8Pool(), *(const TString8 *)m_aAnimations2DC[iIndex]))) {
            if (m_pAnimD0->PlayAnimation(
                    TPString8::Create(TUnk80196050::GetTPString8Pool(), *(const TString8 *)m_aAnimations2DC[iIndex])))
                m_strUnk2C0 = *(const TString8 *)m_aAnimations2DC[iIndex];
        }
    } else {
        if (!m_pAnimD0->Unk7F020ECC(TPString8::Create(TUnk80196050::GetTPString8Pool(), m_strUnk2C0)))
            return;
        m_strUnk2C0 = "";
        TFLOAT fDelay = m_fUnk2D0;
        ARandom::GetSingleton()->m_oRandom.RandRaw();
        m_fUnk2B8 = fDelay;
        if (m_pAnimD0->Unk7F020C54(m_strUnkEC))
            m_pAnimD0->PlayAnimation(m_strUnkEC);
    }
}

// Slot 33: an event from a_pUnk (a TObject). 0x88 picks the prop up, 0x89
// and 0x8A throw it (at the snap-to prop in reach, if any), 0x8E puts it
// down, 4 and 5 shrink it; attacks animate, trigger and damage it.
void APropInteractable::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    m_iUnk360 = a_iUnk;
    if ((TUINT)(a_iUnk - 1) <= 1) {
        if (m_fUnk1F0 >= 0.0f)
            return;
        m_fUnk1F0 = 0.7f;
    }
    switch (a_iUnk) {
    case 0x88:
        m_oFlags1D0.Set(26, TTRUE);
        m_pUnk184 = SenderEntity(a_pUnk);
        Unk7F165A68(m_strUnk1DC);
        Unk7F165B34();
        break;
    case 0x89:
    case 0x8A: {
        ANTWorldEntity *pTarget = Unk7F167B6C();
        if (pTarget) {
            TVector4 vDir;
            vDir = pTarget->GetTranslation() - GetTranslation();
            vDir.NormaliseXZ();
            TBOOL bReach = TFALSE;
            TVector4 vFacing = m_pUnk184->Unk7F084050();
            if (vDir.x * vFacing.x + vDir.z * vFacing.z > 0.0f ||
                !(TVector4::DistanceXZ(pTarget->GetTranslation(), GetTranslation()) >= 0.25f))
                bReach = TTRUE;
            if (bReach) {
                TFLOAT fTime = Unk7F312088(TMath::Abs(GetTranslation().y - pTarget->GetTranslation().y) * 2.0f * (1.0f / 18.0f));
                m_vUnk170 = pTarget->GetTranslation() - GetTranslation();
                m_vUnk170.y = 0.0f;
                m_vUnk170.Divide(fTime);
                TFLOAT fSpeed = m_vUnk170.Magnitude();
                if (fSpeed > 5.0f || !(fSpeed >= 0.5f)) {
                    TMath::Clip(fSpeed, 0.5f, 5.0f);
                    fTime = TVector4::DistanceXZ(GetTranslation(), pTarget->GetTranslation()) / fSpeed;
                    m_vUnk170 = (pTarget->GetTranslation() - GetTranslation()) / fTime;
                    m_vUnk170.y = TMath::Abs(GetTranslation().y - pTarget->GetTranslation().y) / fTime - fTime * 9.0f;
                }
                m_oFlags1D0.Set(31, TTRUE);
                m_pUnk30C = pTarget;
                if (!(fTime <= 0.3f)) {
                    m_qUnk320.Unk7F293890(Unk7F083F24());
                    m_qUnk310.Unk7F293890(pTarget->Unk7F083F24());
                    m_fUnk334 = 0.0f;
                    m_fUnk330 = 1.0f / fTime;
                } else {
                    TMatrix44 oTransform = pTarget->Unk7F083F24();
                    oTransform.GetTranslation() = m_vTranslation;
                    Unk7F083FF4(oTransform);
                }
                goto thrown;
            }
        }
        m_oFlags1D0.Set(31, TFALSE);
        m_pUnk30C = TNULL;
        m_vUnk170 = m_pUnk184->Unk7F084050();
        m_vUnk170.w = 1.0f;
        m_vUnk170.NormaliseXZ();
        if (a_iUnk == 0x89) {
            m_vUnk170.x *= 1.5f;
            m_vUnk170.z *= 1.5f;
            m_vUnk170.y = -1.5f;
        } else {
            TFLOAT fX = lbl_8012B330.x / m_fUnk180;
            TFLOAT fZ = lbl_8012B330.z / m_fUnk180;
            m_vUnk170.y = lbl_8012B330.y / m_fUnk180;
            m_vUnk170.x *= fX;
            m_vUnk170.z *= fZ;
        }
    thrown:
        m_oFlags1D0.Set(27, TTRUE);
        m_oFlags1D0.Set(28, a_iUnk == 0x8A);
        m_oFlags1D0.Set(30, TFALSE);
        m_oFlags1D0.Set(26, TFALSE);
        m_iUnk1A0 = 9;
        break;
    }
    case 4:
    case 5:
        if (Unk7F084664()) {
            m_iUnk200 = 2;
            m_pUnk20 = m_pFilter1F8;
            m_fUnk220 = m_fUnk224;
            m_fUnk240 = 0.0f;
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x48, m_vTranslation.AsVector3(), -1.0f);
            if (m_iType1D4 == 2)
                m_iType1D4 = 1;
            else if (m_iType1D4 == 1)
                m_iType1D4 = 0;
        }
        break;
    case 0x11:
        if (m_iUnk1A0 == 10 && m_pUnk38) {
            m_pUnk38->Unk7F1FD024();
            m_pUnk38 = TNULL;
        }
        break;
    case 0x8E:
        if (m_iUnk200 == 0) {
            if (m_oFlags1D0.IsBitSet(11) && m_oFlags1D0.IsBitSet(15))
                break;
            Unk7F165A68(m_strUnk1DC);
            Unk7F165B34();
            if (m_oFlags1D0.IsBitSet(23))
                Unk7F166B04();
            m_oFlags1D0.Set(11, TTRUE);
        }
        break;
    case 0x6E:
        m_iUnk1B6 = 0;
    case 0x38:
    case 0x6A:
    default:
        if (Unk7F1666A0())
            break;
        if (!Unk7F07768C(a_iUnk) && !Unk7F077714(a_iUnk))
            break;
        if (m_iType1D4 != 0 && (m_iType1D4 != 1 || !Unk89(a_iUnk)))
            break;
        if (m_strUnk1E8.GetString8().Length() > 0 && !m_oFlags1D0.IsBitSet(12)) {
            if (m_oClasses29C.Size() == 0 || Unk7F167960((TObject *)a_pUnk, &m_oClasses29C)) {
                Unk7F165A68(m_strUnk1E8);
                m_oFlags1D0.Set(12, TTRUE);
            }
        } else if (!(m_oFlags1D0.IsBitSet(10) && m_oFlags1D0.IsBitSet(14))) {
            if (m_pAnimation304 && !m_pAnimD0->Unk7F020E64(lbl_80196E78))
                m_pAnimD0->PlayAnimation(lbl_80196E78);
            m_oFlags1D0.Set(10, TTRUE);
        }
        if (m_oFlags1D0.IsBitSet(20) &&
            (m_oClasses26C.Size() == 0 || Unk7F167960((TObject *)a_pUnk, &m_oClasses26C)))
            Unk7F165CB4();
        if (m_oFlags1D0.IsBitSet(5) && Unk7F0776EC(a_iUnk)) {
            if (m_iUnk1B6 < 0 && m_iUnk248 == 0) {
                Unk7F165860(a_iUnk);
                m_iUnk248 = 1;
            }
            if (m_oFlags1D0.IsBitSet(19))
                Unk7F165CB4();
            if (Unk93()) {
                Unk93()->Unk179(a_pUnk, a_iUnk, a_pOut);
                Unk94(0);
            }
        }
        if (a_iUnk == 0x68 || (m_iUnk1B6 >= 0 && !(m_fUnk1EC > 0.0f) && Unk7F1657C0((TObject *)a_pUnk))) {
            m_fUnk1EC = 0.4f;
            TINT16 iDamage;
            switch (a_iUnk) {
            case 0x6A:
                iDamage = static_cast<APropInteractable *>(SenderEntity(a_pUnk))->Unk97();
                m_iUnk1B6 -= iDamage;
                break;
            case 6:
                m_iUnk1B6--;
                break;
            case 0x68:
                m_iUnk1B6 -= (TINT8)Unk7F0768D4(0x68) * 100;
                break;
            default:
                iDamage = Unk7F0768D4(a_iUnk);
                m_iUnk1B6 -= iDamage;
                break;
            }
            if (m_iUnk1B6 <= 0) {
                if (!(m_fUnk1C8 > 0.0f)) {
                    Unk7F166B04();
                } else {
                    m_fUnk1CC = m_fUnk1C8;
                    m_iUnk1A0 = 5;
                }
            }
        }
        break;
    }
}

TBOOL APropInteractable::Unk89(TINT a_iAttack)
{
    TBOOL b = 0;
    if ((a_iAttack == 0x36) || (a_iAttack == 0x12) || (a_iAttack == 0x13) ||
        (a_iAttack == 0x14) || (a_iAttack == 0x15) || (a_iAttack == 0x6E) ||
        (a_iAttack == 0x68))
        b = 1;
    return b;
}

TBOOL APropInteractable::Unk7F1657C0(TObject *a_pObject)
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x100))
        b = TFALSE;
    if (b)
        return TFALSE;
    TBOOL b2 = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x40))
        b2 = TFALSE;
    if (b2 && m_iUnk1A0 != 10)
        return TFALSE;
    if (m_oClasses284.Size() == 0)
        return TTRUE;
    return Unk7F167960(a_pObject, &m_oClasses284);
}

void APropInteractable::Unk7F165860(TINT a_iUnk)
{
    if (m_iUnk244 > 0) {
        TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
        APlayerEntity *pPlayer = pPlayers->GetPlayer(Unk7F076FD0(a_iUnk));
        if (pPlayer) {
            TVector4 vDir = pPlayer->m_vTranslation - GetTranslation();
            vDir.Normalise();
            for (TINT i = 0; i < m_iUnk244; i++) {
                TINT iType = Unk7F16C240(m_iUnk246);
                TVector4 vTo;
                TVector4 vFrom = vDir;
                Unk7F1AA84C(vTo, &vFrom, 2, 4, 4.0f, 10.0f);
                APickup2 *pPickup = static_cast<APickup2 *>(TUnk7F14A874::ms_pSingleton->Unk7F14AA28(iType));
                if (pPickup) {
                    if (((const TString8 *)m_strPickupTarget24C)->Length() > 0) {
                        m_pUnk250 = ANTWorldEntity::Unk7F0835F0(m_strPickupTarget24C);
                        pPickup->Unk7F13EFD0(m_pUnk250);
                    }
                    pPickup->Unk7F084118(m_vTranslation);
                    pPickup->Unk7F083FF4(Unk7F083F24());
                    pPickup->Unk7F1429D8((TUnk801958E8 *)this, vTo);
                }
            }
        }
    }
}

void APropInteractable::Unk7F165A68(TPString8 a_strName)
{
    if (a_strName.GetString8().Length() > 0) {
        m_pAnimD0->KillAllAnimations();
        m_fUnk1CC = Unk7F13DC64(a_strName, 1.0f, TFALSE);
        if (m_iUnk1A0 == 0)
            m_iUnk1A0 = 8;
    }
}

void APropInteractable::Unk7F165B34()
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x20000))
        b = TFALSE;
    if (b)
        Unk7F165CB4();
}

void APropInteractable::Unk7F165B70()
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x10000))
        b = TFALSE;
    if (b)
        Unk7F165CB4();
}

void APropInteractable::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_oFlags1D0.IsSet(0x80))
        ANTWorldEntity::Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
    if (m_iUnk1A0 == 0)
        Unk7F165A68(m_strUnk1E0);
    if (m_oFlags1D0.IsSet(0x40000) && Unk7F167960(&a_rObject, &m_oClasses254))
        Unk7F165CB4();
    if (m_iUnk2B4 == 1)
        Unk7F084650(&a_rObject, 0x38, a_pUnk);
}

void APropInteractable::Unk7F165CB4()
{
    if (m_oFlags1D0.IsSet(0x200) && m_oFlags1D0.IsSet(0x2000))
        return;
    if (!Unk7F13F218()) {
        TString8 strName = Unk7F13EF18(0);
        if (strName.Length() != 0) {
            ANTWorldEntity *pEntity = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), strName));
            if (pEntity)
                Unk7F13F020(pEntity, 0);
        }
    }
    Unk7F13F230(this);
    m_oFlags1D0.Set(9, TTRUE);
}

void APropInteractable::Unk84(TINT a_iUnk)
{
    m_oFlags1D0.SetFlag(0x20000000, (TUnk7F16810C)a_iUnk);
    TINT iShow = a_iUnk;
    if (iShow != 0) {
        TBOOL bPlain;
        {
            TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
            bPlain = oModel->Unk7F05C628() ^ 1;
        }
        if (bPlain)
            iShow = 0;
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        AModelInstance *pModel = oModel;
        if (iShow)
            pModel->m_uiUnk14 |= 8;
        else
            pModel->m_uiUnk14 &= ~8;
    }
    if (a_iUnk == 1) {
        m_pUnk20->m_iUnk38 = 0x10;
        m_iUnk24 = 0x50;
    } else {
        m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
        m_iUnk24 = TUnk80197CFC::ms_iFlags & ~0x10;
    }
}

// Finds the explosion bones ("explosion01".."explosion04"), sets up the
// model, builds the random animations, and reads the starting rotation.
void APropInteractable::Unk7F084654()
{
    TString8 strName;
    for (TINT i = 0; i < 4; i++) {
        strName.Format("explosion0%d", i + 1);
        m_aiBones34C[i] = m_pAnimD0->GetModelRef()->Unk7F05C16C(strName);
        if (m_aiBones34C[i] != -1)
            m_iUnk35C++;
    }
    if (m_iUnk35C == 0)
        m_iUnk35C = 1;
    if (!m_oFlags1D0.IsBitSet(1))
        m_oFlags1D0.Set(2, TFALSE);
    if (m_oFlags1D0.IsBitSet(0) && m_iType1D4 == 0)
        m_oFlags1D0.Set(0, TFALSE);
    if (m_oFlags1D0.IsBitSet(1)) {
        if (m_iType1D4 == 0)
            m_pAnimD0->GetModelRef()->Unk7F05C628();
        if (m_iType1D4 == 1 && m_oFlags1D0.IsBitSet(0))
            m_pFilter1F4->Unk7F05C628();
    }
    m_pAnimD0->GetModelRef()->Unk7F05D870();
    m_pAnimD0->GetModelRef()->m_uiUnk14 &= ~8;
    m_vUnk190 = m_vTranslation;
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();
    for (TINT i = 0; i < m_iUnk2BC; i++) {
        m_apAnimations2F0[i] = new TUnk7F022F6C(&lbl_80197624);
        TUnk7F023748 oVec;
        TBOOL bResult = m_apAnimations2F0[i]->Unk7F02322C(&m_aAnimations2DC[i],
                                                         m_pAnimD0->GetModelRef()->Unk7F05BBAC(), oVec);
        if (bResult) {
            pSet->Unk7F023B34(m_apAnimations2F0[i]);
        } else {
            delete m_apAnimations2F0[i];
            m_apAnimations2F0[i] = TNULL;
        }
    }
    m_pAnimation304 = Unk7F13E2C0(lbl_80196E78, 1.0f, 0);
    if (m_strUnk338.GetString8().Length() > 0)
        m_pAnimation33C = Unk7F13E2C0(m_strUnk338, 1.0f, 0);
    TUnk7F02132C::ms_pSingleton->Unk7F0215AC(m_pAnimD0);
    m_qUnk320.Unk7F293890(Unk7F083F24());
    m_qUnk310.Unk7F293890(Unk7F083F24());
}

TINT APropInteractable::Unk7F1666A0()
{
    TINT iResult = 0;
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x04000000))
        b = TFALSE;
    if (b) {
        iResult = 1;
    } else {
        TINT i = m_iUnk1A0;
        if (i != 0 && i != 9)
            iResult = 1;
    }
    return iResult;
}

TBOOL APropInteractable::Unk7F0846A4(ANTWorldEntity *a_pOther)
{
    if (m_iType1D4 == 2)
        return TFALSE;
    TBOOL bTimmy = TFALSE;
    if (a_pOther && m_iType1D4 == 1 && m_oFlags1D0.IsBitSet(1) && a_pOther->IsA(&ATimmy::ms_oClass) &&
        ((ANTCharEntity *)a_pOther)->m_iUnk174 == 2)
        bTimmy = TTRUE;
    if (!(m_oFlags1D0.IsBitSet(1) && (m_iType1D4 != 1 || bTimmy) && !Unk7F1666A0() &&
          !m_oFlags1D0.IsBitSet(26)))
        return TFALSE;
    if (m_iUnk1A0 != 0) {
        if (m_iUnk1A0 != 9 || m_oFlags1D0.IsBitSet(30))
            return TTRUE;
        return TFALSE;
    }
    return TTRUE;
}

TINT APropInteractable::Unk88()
{
    if (m_iType1D4 == 1 && m_oFlags1D0.IsBitSet(1) && !Unk7F1666A0() && !m_oFlags1D0.IsBitSet(26)) {
        if (m_iUnk1A0 == 0 || (m_iUnk1A0 == 9 && m_oFlags1D0.IsBitSet(30)))
            return 1;
    }
    return 0;
}

TBOOL APropInteractable::Unk7F08469C()
{
    TBOOL bResult = TFALSE;
    if (!Unk7F1666A0()) {
        if (m_oFlags1D0.IsBitSet(17) || m_oFlags1D0.IsBitSet(23) ||
            (m_oFlags1D0.IsBitSet(1) && m_iType1D4 != 2 &&
             (m_iUnk1A0 == 0 || (m_iUnk1A0 == 9 && m_oFlags1D0.IsBitSet(30)))))
            bResult = TTRUE;
    }
    return bResult;
}

TBOOL APropInteractable::Unk7F084694()
{
    TBOOL bResult = 0;
    if (m_iUnk1B6 >= 0) {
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

TINT APropInteractable::Unk7F084664()
{
    if (!m_oFlags1D0.IsSet(1) || Unk7F1666A0() || m_iUnk200 != 0)
        return 0;
    return 1;
}

TINT APropInteractable::Unk7F08466C()
{
    return (m_iUnk1A0 ^ 2) == 0;
}

TINT APropInteractable::Unk7F084674()
{
    return (m_iUnk1A0 ^ 3) == 0;
}

// The size and material names are defined where the original has their
// strings.
static const TCHAR *s_aszSizes[] = { "Small", "Medium", "Large" };

TINT APropInteractable::Unk7F166A9C(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(a_szName, s_aszSizes[i], -1) == 0)
            return i;
    }
    return 0;
}

void APropInteractable::Unk7F166B04()
{
    Unk7F166D54();
    TBOOL bSound = TFALSE;
    if (m_iType1D4 == 1) {
        ASoundManager::ms_pSingleton->Unk7F03CE84(0xBA, m_vTranslation.AsVector3(), -1.0f);
        bSound = TTRUE;
    }
    for (TINT i = 0; i < m_oClasses284.Size(); i++) {
        if (m_oClasses284.At(i)->IsA(&AProjectileGhostWail::ms_oClass)) {
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x81, m_vTranslation.AsVector3(), -1.0f);
            bSound = TTRUE;
        }
    }
    if (!bSound)
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x11D, m_vTranslation.AsVector3(), -1.0f);
    Unk7F165B70();
    TFLOAT f = Unk7F167690();
    m_fUnk1CC = f;
    if (!(f > 0.0f))
        Unk7F166C10();
    else
        m_iUnk1A0 = 6;
}

void APropInteractable::Unk7F166C10()
{
    if (Unk7F0776EC(m_iUnk360) && m_iUnk248 == 0) {
        Unk7F165860(m_iUnk360);
        m_iUnk248 = 1;
    }
    Unk7F1670AC();
    if (!(m_fUnk1B8 <= 0.0f))
        Unk96();
    m_pAnimD0->KillAllAnimations();
    Unk7F08461C(0);
    if (m_pFilter1F4)
        m_pFilter1F4->Unk7F05C010(0);
    m_pUnk20->m_iUnk38 = 0;
    if (m_oFlags1D0.IsBitSet(3)) {
        m_iUnk1A0 = 1;
        m_fUnk1A8 = m_fUnk1A4;
        Unk7F08461C(0);
        m_ucUnkB8 |= 0x40;
    } else {
        m_iUnk1A0 = 7;
        ANTWorldEntity::Unk7F0823C4(TFALSE);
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

void APropInteractable::Unk7F166D54()
{
    TVector4 avPositions[4];
    TMatrix44 oBone;
    for (TINT i = 0; i < m_iUnk35C; i++) {
        if (m_aiBones34C[i] != -1) {
            m_pAnimD0->GetModelRef()->Unk7F05C25C(m_aiBones34C[i], oBone);
            avPositions[i] = oBone.GetTranslation();
        } else {
            avPositions[i] = m_vTranslation;
        }
    }
    for (TINT i = 0; i < m_iUnk35C; i++) {
        switch (m_iUnk348) {
        case 1:
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F5C, avPositions[i], TVector4::VEC_NEGY, 1);
            break;
        case 5:
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F64, avPositions[i], TVector4::VEC_NEGY, 1);
            break;
        case 8:
            {
                TUnk80195DB8 *pEffects = TUnk80195DB8::ms_pSingleton;
                pEffects->Unk7F1FF90C(Unk7F0847A8(), lbl_80196F18, lbl_80196F14,
                    TString8("fx_ddaytrooperexplosion"), TString8("fx_ddaytrooperexplosionadd"), 0,
                    TVector4(0.992157f, 0.55686f, 0.298039f, 1.0f), 1, 0.75f);
            }
            break;
        default:
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F5C, avPositions[i], TVector4::VEC_NEGY, 1);
            break;
        }
    }
}

static const TCHAR *s_aszMaterials[] = {
    "default", "barrel", "wood", "metal", "shell", "glass", "rock", "barricade", "machine"
};

void APropInteractable::Unk7F167048(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 9; i++) {
        if (TStringManager::String8CompareNoCase(s_aszMaterials[i], a_szName, -1) == 0)
            m_iUnk348 = i;
    }
}

// Throws out the material's debris, shared out over the explosion bones.
// Not matched (12 differ): the original hoists the random-float scale out of
// both loops and 1.5f only out of the inner one (f27/f28 swapped here), and
// sets the random-vector call's r3 first.
void APropInteractable::Unk7F1670AC()
{
    if (m_iUnk348 == 10)
        return;
    TVector4 vDir = TVector4::VEC_ZERO;
    TVector4 vDebrisScale;
    TFLOAT fScaleX = 1.0f;
    TFLOAT fScaleY = 1.0f;
    TFLOAT fScaleZ = 1.0f;
    TMatrix44 oBone;
    TVector4 avPositions[4];
    TINT iPositions = m_iUnk35C;
    for (TINT i = 0; i < m_iUnk35C; i++) {
        if (m_aiBones34C[i] != -1) {
            m_pAnimD0->GetModelRef()->Unk7F05C25C(m_aiBones34C[i], oBone);
            avPositions[i] = oBone.GetTranslation();
        } else {
            avPositions[i] = m_vTranslation;
        }
    }
    TVector4 *pPositions = avPositions;
    TVector4 vPos = *pPositions; // unused; the original still makes the copy
    TINT iPosition = 0;
    for (TINT iKind = 0; iKind <= 10; iKind++) {
        TINT iCount = s_aaiAPropInteractableDebrisCounts[m_iUnk348][iKind];
        TINT iPerPosition = iCount / iPositions;
        TINT iDone = 0;
        for (TINT j = 0; j < s_aaiAPropInteractableDebrisCounts[m_iUnk348][iKind]; j++) {
            {
                TVector4 vRandom;
                Unk7F1AAA8C(vRandom, 2, 4.0f, 7.0f, 4);
                vDir = vRandom;
            }
            AProjectileDebris *pDebris =
                (AProjectileDebris *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(7, pPositions[iPosition], vDir);
            if (pDebris) {
                fScaleX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(Unk7F084640()->x, Unk7F084640()->x * 1.5f);
                fScaleY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(Unk7F084640()->y, Unk7F084640()->y * 1.5f);
                fScaleZ = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(Unk7F084640()->z, Unk7F084640()->z * 1.5f);
                TMath::Clip(fScaleX, 1.0f, 3.0f);
                TMath::Clip(fScaleY, 1.0f, 3.0f);
                TMath::Clip(fScaleZ, 1.0f, 3.0f);
                vDebrisScale = TVector4(fScaleX, fScaleY, fScaleZ, 1.0f);
                pDebris->Unk7F17B148(iKind, vDebrisScale);
                pDebris->m_pUnk40 = this;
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

TFLOAT APropInteractable::Unk7F167690()
{
    if (m_strUnk1D8.GetString8().Length() > 0)
        return Unk7F13DC64(m_strUnk1D8, 1.0f, TFALSE);
    return 0.0f;
}

TBOOL APropInteractable::Unk7F16770C()
{
    if (Unk7F1666A0())
        return TFALSE;
    TVector4 vPos = m_vTranslation;
    vPos.y -= m_vUnk210.y;
    return TUnk801958E8::ms_pSingleton->Unk7F062DA0(vPos, &m_vUnk210, m_pUnk20, TNULL, 2, 1, 0x27) == TNULL;
}

void APropInteractable::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    Unk7F165A68(m_strUnk1E4);
    if (m_oFlags1D0.IsSet(0x400000))
        Unk7F166B04();
}

void APropInteractable::Unk7F082B04(const TVector4 &a_rcColour)
{
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_vUnk210 = a_rcColour;
}

void APropInteractable::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);
    if (m_pFilter1F4)
        m_pFilter1F4->Unk7F05BBDC(a_rcTransform);
    m_pFilter1F8->m_vUnk10 = m_vTranslation;
}

void APropInteractable::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);
    if (m_pFilter1F4)
        m_pFilter1F4->Unk7F05BEC0(m_vTranslation);
    m_pFilter1F8->m_vUnk10 = m_vTranslation;
}

// (Not matched: the original's "found" jumps to the empty list's
// bFound = TTRUE; a `goto` past the loop gives that, `break` doesn't.)
TBOOL APropInteractable::Unk7F167960(TObject *a_pObject, TClassVector *a_pList)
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

TBOOL APropInteractable::Unk94(TINT a_iUnk)
{
    if (m_iUnk2D8 != 0)
        return 0;
    m_iUnk2D8 = a_iUnk;
    return 1;
}

void APropInteractable::Unk7F083758(TVector4 &a_rOut)
{
    ANTWorldEntity::Unk7F083758(a_rOut);
    TVector4 v(1.2f, 1.2f, 1.2f, 1.0f);
    a_rOut.Multiply(v);
}

void APropInteractable::Unk7F084714(TINT a_iUnk)
{
    if (a_iUnk) {
        m_iUnk1A0 = 0xA;
        m_fUnk1EC = 0.4f;
        TBOOL b = TTRUE;
        if (!(m_oFlags1D0.m_au[0] & 0x200000))
            b = TFALSE;
        if (b)
            Unk7F165CB4();
    } else {
        m_iUnk1A0 = a_iUnk;
    }
}

void APropInteractable::Unk7F084718()
{
    if (m_iUnk1B6 >= 0) {
        TFLOAT f = m_fUnk1C8;
        if (!(f > 0.0f)) {
            Unk7F166B04();
        } else {
            m_fUnk1CC = f;
            m_iUnk1A0 = 5;
        }
    } else {
        Unk7F084714(0);
    }
    TINT iFunc = m_iUnk340;
    if (iFunc) {
        TINT i = m_iUnk344;
        ((void (*)(APropInteractable *, TINT))iFunc)(this, i);
    }
}

ANTWorldEntity *APropInteractable::Unk7F167B6C()
{
    TUnk7F0A7C68 oFilter;
    TUINT32 uiCount;
    TFLOAT fRadius; // passed unset, as in the original
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Unk7F07596C(this, &uiCount, &oFilter, 1, 0x1F4, fRadius);
    ANTWorldEntity *pFound = TNULL;
    TFLOAT fMaxDistSq = lbl_801984EC;
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (static_cast<APropSnapTo *>(pResults[i].m_pEntity)->CanSnap() != TTRUE)
            continue;
        if (TVector4::DistanceSq(m_pUnk184->m_vTranslation, pResults[i].m_pEntity->m_vTranslation) >= fMaxDistSq)
            continue;
        TVector4 vA = m_pUnk184->Unk7F0847A8();
        TVector4 vB = pResults[i].m_pEntity->Unk7F0847A8();
        if (Unk7F167CCC(vA, vB, *pResults[i].m_pEntity->Unk7F084640()))
            pFound = pResults[i].m_pEntity;
    }
    return pFound;
}

TBOOL APropInteractable::Unk7F167CCC(const TVector4 &a_rcPos, const TVector4 &a_rcCentre, const TVector4 &a_rcExtent)
{
    TBOOL bIn = TFALSE;
    if (!(a_rcPos.x < a_rcCentre.x - a_rcExtent.x) && !(a_rcPos.x > a_rcCentre.x + a_rcExtent.x) &&
        !(a_rcPos.y < a_rcCentre.y - a_rcExtent.y) && !(a_rcPos.y > a_rcCentre.y + a_rcExtent.y) &&
        !(a_rcPos.z < a_rcCentre.z - a_rcExtent.z))
        bIn = a_rcPos.z <= a_rcCentre.z + a_rcExtent.z;
    return bIn;
}

void APropInteractable::Unk7F08461C(TINT a_iUnk)
{
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
    if (m_oFlags1D0.IsSet(1) && m_pFilter1F4 && m_iUnk200 == 3)
        m_pFilter1F4->Unk7F05C010(a_iUnk);
}

void APropInteractable::Unk87()
{
    TUnk7F16810C eOn = TUnk7F16810C_0;
    m_oFlags1D0.SetFlag(0x04000000, eOn);
    m_pUnk184 = TNULL;
}

TFLOAT APropInteractable::Unk7F08479C()
{
    TBOOL bExtra = (TPString8(m_strUnkB4) == s_strEntityInstance15.m_oString || TPString8(m_strUnkB4) == s_strEntityInstance111.m_oString) && m_iUnk200 == 3;
    if (bExtra)
        return ANTWorldEntity::Unk7F08479C() + 0.5f;
    return ANTWorldEntity::Unk7F08479C();
}

// The functions below are inline members in the original: GCC emits them
// after the static initialiser, in this order.
inline TBOOL APropInteractable::Unk85()
{
    if (m_oFlags1D0.m_au[0] & 4)
        return 1;
    return 0;
}

inline TBOOL APropInteractable::Unk86()
{
    if (m_oFlags1D0.m_au[0] & 0x04000000)
        return 1;
    return 0;
}

inline TINT APropInteractable::Unk7F084688() { return m_iUnk1B6 <= 0; }

inline TBOOL APropInteractable::Unk90()
{
    if (m_oFlags1D0.m_au[0] & 0x20)
        return 1;
    return 0;
}

inline void APropInteractable::Unk91(TUnk7F16810C a_eOn) { m_oFlags1D0.SetFlag(0x80, a_eOn); }

inline void APropInteractable::Unk92(TUnk7F16810C a_eOn) { m_oFlags1D0.SetFlag(0x100, a_eOn); }

inline TUnk7F1610D0 *APropInteractable::Unk93() { return (TUnk7F1610D0 *)m_iUnk2D8; }

inline TINT APropInteractable::Unk7F08470C()
{
    if (m_oFlags1D0.m_au[0] & 0x40)
        return 1;
    return 0;
}

inline void APropInteractable::Unk95(TUnk7F16810C a_eOn) { m_oFlags1D0.SetFlag(0x40, a_eOn); }

inline TINT APropInteractable::Unk97() { return m_iUnk1BC; }

inline TINT APropInteractable::Unk7F084614()
{
    TINT iResult = 0;
    if (m_pAnimD0->GetModelInstance()->m_uiUnk14 & 1) {
        iResult = 1;
    } else {
        TBOOL bModel = m_pFilter1F4 != TNULL;
        if (bModel) {
            if (m_pFilter1F4->m_uiUnk14 & 1)
                iResult = 1;
        }
    }
    return iResult;
}

inline TFLOAT APropInteractable::Unk7F082CE0() { return Unk7F084640()->y * 0.5f; }

// Inline members emitted after the static initialiser (continued).
// Accepts the other interactable and breakable props.
inline TBOOL TUnk7F168248::Unk1(ANTWorldEntity *a_pEntity)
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

// The collision callback's slot 7: a_pEntity is the collision object hit.
inline TBOOL TUnk7F168320::Unk7(ANTWorldEntity *a_pEntity)
{
    TUnk7F068444 *pHit = (TUnk7F068444 *)a_pEntity;
    if (pHit->m_pUnk34 == m_pUnk8) {
        m_iUnkC = 1;
        return TTRUE;
    }
    return TFALSE;
}

// The collision callback's slot 5: tells the entity that owns the object hit
// that the prop touched it.
inline TBOOL TUnk7F168320::Unk5(TUnk7F068444 *a_pHit)
{
    if (a_pHit->m_pUnk34->IsA(&ANTWorldEntity::ms_oClass)) {
        TVector4 vZero = TVector4::VEC_ZERO;
        TPString8 strName;
        TObject &rObject = *a_pHit->m_pUnk34;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        rEntity.Unk7F0836B8(*(TObject *)m_pOwner, &a_pHit->m_vUnk10, &vZero, &strName);
    }
    return TFALSE;
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT APropInteractable_StrippedConstant() { return -1.0f; }
