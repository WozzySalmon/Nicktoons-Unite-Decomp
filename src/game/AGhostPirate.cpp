// Unit 0x7F0DCBC4-0x7F0DE2B8: AGhostPirate (include/game/AGhostPirate.h).
// The sword-wielding ghost: a mace-like cutlass, a homing swing attack and a
// rage projectile aimed at the nearest shield or player.

#include <new>
void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

// The original's .rodata has TTextureFactory.h's strings after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TVector2.h"
#include "game/AGhostPirate.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AGhostPirateSchedule.h"
#include "game/AGhostSchedule.h"
#include "game/AAISchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F2A7624.h"
#include "game/AProjectileGhostRageVortex.h"
#include "game/AShield.h"
#include "game/ATriggerCounter.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195B34.h"
#include "game/TUnk80195C20.h"
#include "game/ACameraCollisionEdge.h"

// The pooled strings of this unit, in the order of the static initialiser.
static TPString8Static s_strGhostPirateName = "ghostpirate";
static TPString8Static s_strGhostSwing = "ghost_swing";
static TPString8Static s_strTrailStart = "TrailStart";
static TPString8Static s_strGhostRageStart = "ghost_rage_start";
static TPString8Static s_strGhostRageLoop = "ghost_rage_loop";
static TPString8Static s_strGhostRageEnd = "ghost_rage_end";
static TPString8Static s_strStunnedFlinch = "stunned_flinch";
static TPString8Static s_strStunnedLp = "stunned_lp";
static TPString8Static s_strStunnedAwaken = "stunned_awaken";

// The two colour tables used by slot 126 (fn_7F0DD2AC).
static TFLOAT s_aAGhostPirateColourNormal[4];
static TFLOAT s_aAGhostPirateColourStunned[4];

TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }
extern TFLOAT lbl_801984EC __asm__("lbl_801984EC");
extern TINT lbl_801973C4 __asm__("lbl_801973C4");
extern const TINT lbl_80197CFC;

TDEFINE_CLASS(AGhostPirate, AGhost, 0x10000, 16);

AGhostPirate::AGhostPirate()
    : AGhost(s_strGhostPirateName.m_oString), m_iUnk470(0), m_fUnk474(0.0f),
      m_pUnk47C(TNULL)
{
    Unk7F0D6570();
    Unk7F0D65B0();

    {
        TRef<AModelInstance> ref(((AAnimatableObject *)m_oListenerD4.m_pCaller)->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        TString8 sLocator("ch_r_locator");
        m_iUnk404 = pUnk->Unk7F05C1C0(sLocator);
    }

    m_pUnk400 = new AWeaponGhostCutlass();
    m_pUnk400->Unk7F18BA14((ANTCharEntity *)this);

    TBOOL bUnk = (m_iUnk430 == 3) ? TFALSE : TTRUE;
    m_pUnk400->Unk7F1940D4(bUnk);
    Unk7F084708();

    AModelInstance *pModel = m_pUnk400->Unk7F18B468();
    {
        TString8 sSecondLocator("locator_01");
        m_iUnk41C = pModel->Unk7F05C1C0(sSecondLocator);
    }

    m_uiUnk420 = 0xBED5E4FF;
    m_iUnk414 = 1;
    m_fUnk424 = 0.4f;
    m_iUnk410 = 0;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    TINT iTuning = *(TINT *)&TUnk80195B34::ms_pSingleton->m_fUnk0C;

    pChar->m_iUnk180 = iTuning;
    pChar->m_iUnk17C = iTuning;

    {
        TRef<AModelInstance> ref(((AAnimatableObject *)m_oListenerD4.m_pCaller)->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        pUnk->Unk7F05D948(&AGhostPirate::Unk7F0DD9AC, this);
    }

    pChar->m_oComponents.m_pMotor->Unk13(pChar->m_fUnk15C * pChar->m_fUnk160 + pChar->m_fUnk15C);
}

AGhostPirate::~AGhostPirate()
{
    delete m_pUnk400;
}

void AGhostPirate::Unk7F0D6570()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    pChar->Unk7F079494();
    pChar->Unk7F079564();
    pChar->Unk7F082720();
}

AGhostPirateBehaviour *AGhostPirate::Unk7F079730()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AGhostPirateBehaviour *pBehaviour =
        (AGhostPirateBehaviour *)AGhostPirateBehaviour::ms_oClass.CreateObject();

    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AGhostPirate::Unk7F0797A4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AGhostPirateSchedule *pSchedule =
        (AGhostPirateSchedule *)AGhostPirateSchedule::ms_oClass.CreateObject();

    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AGhostPirate::Unk7F0BCCC0(TINT a_iUnk)
{
    AGhost::Unk7F0BCCC0(a_iUnk);
    Unk7F0DD9E4(0);
}

void AGhostPirate::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk474 <= 0.0f))
        m_fUnk474 -= a_fDeltaTime;

    if (Unk7F084624() == 0x39) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
        TVector4 vDirection = pChar->Unk7F084050();

        vDirection.RotateY(2.0f * -lbl_801984C8 * (a_fDeltaTime * 3.7037036f));
        static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor->Unk25(vDirection);
        Unk7F0DD3C4();

        if (m_pUnk47C == TNULL) {
            if (m_bUnk478) {
                m_bUnk478 = TFALSE;
                m_pUnk47C = (AProjectile *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(
                    0x17, pChar->m_vTranslation, TVector4::VEC_ZERO);
                if (m_pUnk47C != TNULL)
                    ((AProjectileGhostRageVortex *)m_pUnk47C)->Unk10(
                        pChar, 0.5f, 3.24f, 0.5f);
            }
        }
    }

    if (m_pUnk47C != TNULL) {
        if (m_pUnk47C->m_iUnk30 == 0)
            m_pUnk47C = TNULL;
    }

    AGhost::Unk7F082B5C(a_fDeltaTime);
}

void AGhostPirate::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    if (lbl_801973C4 == 0) {
        TFLOAT *pBase = s_aAGhostPirateColourNormal;

        memset(pBase, 0, 0x10);
        pBase[2] = 9.0f;
        s_aAGhostPirateColourNormal[0] = lbl_801984C8;
        pBase[1] = 0.1f;
        pBase[3] = 18.0f;
        memset(pBase + 4, 0, 0x10);
        pBase[7] = 18.0f;
        pBase[4] = lbl_801984C8 * 4.0f;
        pBase[5] = 0.1f;
        pBase[6] = 118.0f;
        lbl_801973C4 = 1;
    }

    TINT *pSource;
    if (a_iUnk == 0x39)
        pSource = (TINT *)s_aAGhostPirateColourStunned;
    else
        pSource = (TINT *)s_aAGhostPirateColourNormal;
    TINT *pDest = (TINT *)&a_rOut;

    TINT v0 = pSource[0];
    TINT v3 = pSource[3];
    TINT v4 = pSource[1];
    TINT v8 = pSource[2];

    pDest[3] = v3;
    pDest[0] = v0;
    pDest[1] = v4;
    pDest[2] = v8;
}

void AGhostPirate::Unk7F0DD3C4()
{
    m_fUnk480 = lbl_801984EC;
    m_vUnk490 = TVector4::VEC_ZERO;
    m_iUnk4A0 = 0;

    TBOOL bHit = Unk7F0C00D4(static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->Unk7F084050(),
                             TUnk80195B34::ms_pSingleton->m_fUnk08, Unk7F312390(DegreesToRadians(180.0f)),
                             0x45, 1, TVector4::VEC_ZERO);
    if (bHit) {
        if (m_iUnk4A0 != 0)
            ((AGhostPirateBehaviour *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pBehaviour)->Unk7F0DE7F8();

        if (m_vUnk490.IsEqual(TVector4::VEC_ZERO) != TTRUE) {
            ((TUnk7F0DB188Motor *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor)->Unk18(TVector4::VEC_ZERO);
            TVector4 vDelta = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_vTranslation - m_vUnk490;
            vDelta.NormaliseXZ();
            ((TUnk7F0DB188Motor *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor)
                ->Unk7F0BB154(vDelta * TUnk80195B34::ms_pSingleton->m_fUnk18, 0.5f, -15.0f);
            ((TUnk7F0DB188Motor *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor)->Unk7F0BB14C(TVector2(0.2f, 0.2f), 0.7f);
            TUnk7F0DB188Motor *pMotor = (TUnk7F0DB188Motor *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor;
            pMotor->m_fUnk64 = pMotor->m_vUnk30.MagnitudeXZ();
        }
    }
}

void AGhostPirate::Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    (void)a_iUnk;

    if (a_pEntity == TNULL)
        return;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    TVector4 *pTargetPos = &a_pEntity->m_vTranslation;
    TFLOAT fDistance = TVector4::DistanceSq(pChar->m_vTranslation, *pTargetPos);
    TFLOAT fThreshold = fDistance - a_pEntity->m_fUnk80;

    if (!(m_fUnk480 <= fThreshold)) {
        m_vUnk490 = a_pEntity->m_vTranslation;
        m_fUnk480 = fDistance;
    }

    if (m_iUnk4A0 == 0) {
        TUnk7F074AC0 *pComponents = &pChar->m_oComponents;
        AAIBehaviour *pBehaviour = (AAIBehaviour *)pComponents->m_pBehaviour;

        if (a_pEntity == pBehaviour->Unk7F1B9338()) {
            m_iUnk4A0 = 1;
        } else if (a_pEntity->GetClass()->IsA(&AShield::ms_oClass)) {
            const TClass *pClass = &AShield::ms_oClass;
            TUnk7F0DDBACEntity *pTarget = (TUnk7F0DDBACEntity *)a_pEntity;

            (void)pClass;
            if (pTarget->m_pUnk160 == pBehaviour->Unk7F1B9338())
                m_iUnk4A0 = 1;
        }
    }
}

// Stand-ins for the removed inline members whose constants follow slot 126.
void AGhostPirate::UnkStripped3()
{
    TVector4 v(0.7f, 0.0f, 0.0f, -1.0f);
}

void AGhostPirate::Unk7F084708()
{
    TMatrix44 mBone, mLocal, mMiddle, mOut, mResult;

    {
        TRef<AModelInstance> ref(((AAnimatableObject *)m_oListenerD4.m_pCaller)->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        pUnk->Unk7F05C214(m_iUnk404, mBone);
    }
    {
        TRef<AModelInstance> ref(((AAnimatableObject *)m_oListenerD4.m_pCaller)->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        pUnk->m_pUnk04->GetLocalMatrixImp(mLocal);
    }

    mResult.Multiply(mLocal, mBone);
    mMiddle = mResult;
    mOut = mMiddle;

    m_pUnk400->Unk7F18B468()->Unk7F05BBDC(mOut);
}

void AGhostPirate::Unk7F0DD9AC(void *a_pArg)
{
    static_cast<AGhostPirate *>(a_pArg)->Unk7F084708();
}

void AGhostPirate::Unk7F0DD9E4(TINT a_iUnk)
{
    if (a_iUnk != 0) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

        pChar->m_iUnk164 = 0xF;
        pChar->m_pUnk20->m_iUnk38 = 0x10;
        pChar->m_iUnk24 = 0x50;
        return;
    }

    if (Unk7F0803B8() != TNULL) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

        pChar->m_iUnk164 = 7;
        pChar->m_pUnk20->m_iUnk38 = 0x10;
        pChar->m_iUnk24 = 0x50;
        return;
    }

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    pChar->m_iUnk164 = 1;
    pChar->m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
    pChar->m_iUnk24 = lbl_80197CFC | 8;
}

void AGhostPirate::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    (void)a_iUnk;
    (void)a_pOut;

    if (a_iUnk == 0x68) {
        AGhost::Unk7F084650(a_pUnk, 0x68, a_pOut);
        return;
    }

    if (Unk7F084624() != 0x39) {
        if (!(m_fUnk474 <= 0.0f))
            Unk7F0DDEF0(0);
        AGhost::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
    }
}

void AGhostPirate::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    (void)a_pUnk2;

    if (a_pUnk != TNULL) {
        const TClass *pClass = &ATriggerCounter::ms_oClass;
        if (a_pUnk->GetClass()->IsA(pClass))
            m_iUnk470 = 1;
    }
}

void AGhostPirate::Unk7F0BE470()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    ANTWorldEntity *pWorld = static_cast<ANTWorldEntity *>(pChar);

    if (m_iUnk470 != 0) {
        TUnk7F13ED24 *pList = static_cast<TUnk7F13ED24 *>(static_cast<AEnemy *>(this));
        if (pList->Unk7F13F218() != TNULL) {
            pList->Unk7F13F218()->Unk7F08467C(TNULL, TNULL);
            pWorld->FindComponent<AGhostSchedule>()->Unk7F1C1548(0x37);
            return;
        }
    }

    pWorld->FindComponent<AGhostSchedule>()->Unk7F1C1548(0x38);
}

void AGhostPirate::Unk7F07C2F0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x38:
        Unk7F0BFAB4(s_strGhostRageStart.m_oString);
        break;
    case 0x39:
        Unk7F0BFAB4(s_strGhostRageLoop.m_oString);
        break;
    case 0x3A:
        Unk7F0BFAB4(s_strGhostRageEnd.m_oString);
        break;
    case 0x1E:
        Unk7F0BFAB4(s_strStunnedFlinch.m_oString);
        break;
    case 0x3B:
    case 0x1F:
        Unk7F0BFAB4(s_strStunnedLp.m_oString);
        break;
    case 0x20:
        Unk7F0BFAB4(s_strStunnedAwaken.m_oString);
        break;
    default:
        AGhost::Unk7F07C2F0(a_iUnk);
        break;
    }
}

void AGhostPirate::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    TINT iState = Unk7F084624();

    if (iState != 0x1F) {
        if (iState == 0x39)
            Unk7F0BFAB4(s_strGhostRageLoop.m_oString);
        else
            pChar->ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
    } else {
        Unk7F0BFAB4(s_strStunnedLp.m_oString);
    }
}

void AGhostPirate::Unk7F0DDEF0(TINT a_iUnk)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    if (a_iUnk != 0) {
        m_fUnk474 = TUnk80195B34::ms_pSingleton->m_fUnk0C;
        ((AEnemy *)this)->Unk7F0BE268(1);
        return;
    }
    m_fUnk474 = 0.0f;
    ((AEnemy *)this)->Unk7F0BE268(0);
}

void AGhostPirate::Unk7F0BEED0()
{
    AEnemy::Unk7F0BEED0();

    TINT iState = (TINT)Unk7F0803B8();
    TINT iUnk = 3;

    if (iState != 0)
        iUnk = 0;
    Unk7F0D7B20(iUnk);
}

TINT AGhostPirate::Unk7F08470C()
{
    TINT iResult = 0;

    if (Unk7F084624() != 0x39) {
        TBOOL bUnk = TFALSE;
        if (Unk7F0803B8() == 0 && AEnemy::Unk7F08470C() != 0)
            bUnk = TTRUE;
        if (bUnk != 0)
            iResult = 1;
    }
    return iResult;
}

// Inline in the original: emitted after the static initialiser.
inline TINT AGhostPirate::Unk145() { return 0xA; }
inline TINT AGhostPirate::Unk7F080484() { return 0; }
inline void AGhostPirate::Unk7F0804C4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    pChar->m_fUnk178 = TUnk80195B34::ms_pSingleton->m_fUnk4;
}
