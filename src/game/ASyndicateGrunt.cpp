// Unit 0x7F0C877C-0x7F0CB0C8: ASyndicateGrunt, the base of the syndicate
// grunts and troopers, plus the enum/class lookup helpers at its start.
#include <new>
#include "game/AProjectileGruntBomb.h"
#include "toshi/TRenderName.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRandom.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMemory.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAIPathFinder.h"
#include "game/ARandom.h"
#include "game/AGndMotorComponent.h"
#include "game/AModelInstance.h"
#include "game/ATimmyWeapon.h"
#include "game/ANTWorldEntity.h"
#include "game/AIceCube.h"
#include "game/TUnk7F074AB4.h"
#include "game/ANamedAnimationSet.h"
#include "game/APropBreakable.h"
#include "game/ASyndicateGrunt.h"
#include "game/AWalker.h"
#include "game/ASyndicateGruntMelee.h"
#include "game/ASyndicateGruntBomber.h"
#include "game/ASyndicateGruntW.h"
#include "game/ASyndicateGruntUWMelee.h"
#include "game/ASyndicateGruntUWBomber.h"
#include "game/ADoomsdayTrooper.h"
#include "game/ADoomsdayTrooperUW.h"
#include "game/ADoomsdayTrooperShielded.h"
#include "game/ADoomsdayTrooperShieldedUW.h"
#include "game/AGhostPirate.h"
#include "game/AGiantClam.h"
#include "game/APhaseSoldier.h"
#include "game/AGoddardISD.h"
#include "game/AGhostGuard.h"
#include "game/AGhostGeneric.h"
#include "game/AGhostRat.h"
#include "game/AVlad.h"
#include "game/AMiniFleabot.h"
#include "game/AFleabotBoss.h"
#include "game/APlankton.h"
#include "game/ACrocker.h"
#include "game/ACalamitous.h"
#include "game/ASyndicateGruntBehaviour.h"
#include "game/ASyndicateGruntSchedule.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/TUnk80195B7C.h"
#include "game/TUnk801958E8.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F0C8CD0.h"
#include "game/AProjectile.h"
#include "game/AWalkerBehaviour.h"
#include "game/APopperBehaviour.h"
#include "game/AJackFenton.h"
#include "game/AJackFentonBehaviour.h"
#include "game/TUnk7F1E5D34.h"

extern TUINT32 lbl_801973B0 __asm__("lbl_801973B0");
extern TVector4 lbl_80127F20 __asm__("lbl_80127F20");
extern void *lbl_80195AEC __asm__("lbl_80195AEC");
extern const char lbl_8005E3E8[] __asm__("lbl_8005E3E8");
extern TFLOAT lbl_8005EBA8 __asm__("lbl_8005EBA8");
static const TFLOAT s_aASyndicateGrunt490[3] = { 0.0f, 0.0f, 0.0f };

// The pooled names built by this unit's static initialiser, in their order.
static TPString8Static s_strGruntg = "gruntg";
static TPString8Static s_strGruntw = "gruntw";
static TPString8Static s_strRecoil = "recoil";
static TPString8Static s_strShock = "shock";
static TPString8Static s_strSpark = "spark";
static TPString8Static s_strDeath = "death";
static TPString8Static s_strIdleLp = "idle_lp";
static TPString8Static s_strRunLp = "run_lp";
static TPString8Static s_strWalkLp = "walk_lp";
static TPString8Static s_strIdle2 = "idle2";
static TPString8Static s_strGruntBomb = "GruntBomb";
static TPString8Static s_strBombRelease = "BombRelease";
static TPString8Static s_strGruntShock = "GruntShock";
static TPString8Static s_strImpactStart = "ImpactStart";
static TPString8Static s_strImpactEnd = "ImpactEnd";
static TPString8Static s_strRestart = "restart";
static TPString8Static s_strKnockBack = "knockBack";
static TPString8Static s_strKnockDown = "knockDown";
static TPString8Static s_strStunned = "stunned";
static TPString8Static s_strAwaken = "awaken";
static TPString8Static s_strSoundImpact = "SoundImpact";

TDEFINE_CLASS(ASyndicateGrunt, AEnemy, 0x10000, 16);

// Other units' functions called here. Every callee keeps its address name.
void Unk7F05C25C(TRef<AModelInstance> *a_pRef, TINT a_iBone, TMatrix44 &a_rMatrix) __asm__("fn_7F05C25C");
void Unk7F079918(ANTWorldEntity *, TINT) __asm__("fn_7F079918");
void Unk7F0BDF20(ASyndicateGrunt *, TINT) __asm__("fn_7F0BDF20");
void Unk7F0BFAB4(ASyndicateGrunt *, const TPString8 &) __asm__("fn_7F0BFAB4");
TObject *Unk7F063110(TUnk801958E8 *, TVector4 *, const TVector4 *, const TVector4 *, const TFLOAT &,
    void *, void *, void *, void *, TFLOAT, TINT, TINT, TINT, TINT) __asm__("fn_7F063110");
TUnk7F16D7CC *Unk7F16D5C4(TUnk80195C20 *, TINT, const TVector4 &, const TVector4 &) __asm__("fn_7F16D5C4");
void Unk7F083FF4(void *a_pAnim, TFLOAT a_fTime) __asm__("fn_7F084F8C");
// AEnemy::Unk7F0BCCC0 reads the argument in r4, but its shared declaration
// has none (AEnemyBoss overrides it without one). A separate declaration of
// the same address is used for this call.
// AEnemyBehaviour slot 153 and AAIBehaviour slot 27 read an argument that
// their shared declarations lack; the address-named declarations are for the
// calls made through the objects' own code.

TINT Unk7F0C877C(const TClass *a_pClass)
{
    if (a_pClass->operator==(ASyndicateGrunt::ms_oClass)) return 0;
    if (a_pClass->operator==(ASyndicateGruntMelee::ms_oClass)) return 1;
    if (a_pClass->operator==(ASyndicateGruntBomber::ms_oClass)) return 2;
    if (a_pClass->operator==(ASyndicateGruntW::ms_oClass)) return 3;
    if (a_pClass->operator==(ASyndicateGruntUWMelee::ms_oClass)) return 4;
    if (a_pClass->operator==(ASyndicateGruntUWBomber::ms_oClass)) return 5;
    if (a_pClass->operator==(ADoomsdayTrooper::ms_oClass)) return 6;
    if (a_pClass->operator==(ADoomsdayTrooperUW::ms_oClass)) return 7;
    if (a_pClass->operator==(ADoomsdayTrooperShielded::ms_oClass)) return 8;
    if (a_pClass->operator==(ADoomsdayTrooperShieldedUW::ms_oClass)) return 9;
    if (a_pClass->operator==(AGhostPirate::ms_oClass)) return 10;
    if (a_pClass->operator==(AGiantClam::ms_oClass)) return 11;
    if (a_pClass->operator==(AJellyFishHarvester::ms_oClass)) return 12;
    if (a_pClass->operator==(APhaseSoldier::ms_oClass)) return 13;
    if (a_pClass->operator==(AGoddardISD::ms_oClass)) return 14;
    if (a_pClass->operator==(AGhostGuard::ms_oClass)) return 15;
    if (a_pClass->operator==(AGhostGeneric::ms_oClass)) return 16;
    if (a_pClass->operator==(AVlad::ms_oClass)) return 17;
    if (a_pClass->operator==(AWalker::ms_oClass)) return 18;
    if (a_pClass->operator==(AGhostRat::ms_oClass)) return 19;
    if (a_pClass->operator==(AJackFenton::ms_oClass)) return 20;
    if (a_pClass->operator==(AMiniFleabot::ms_oClass)) return 21;
    if (a_pClass->operator==(AFleabotBoss::ms_oClass)) return 22;
    if (a_pClass->operator==(APopper::ms_oClass)) return 23;
    if (a_pClass->operator==(APlankton::ms_oClass)) return 25;
    if (a_pClass->operator==(ACrocker::ms_oClass)) return 24;
    if (a_pClass->operator==(ACalamitous::ms_oClass)) return 26;
    return -1;
}

TClass *Unk7F0C8A98(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0: return &ASyndicateGrunt::ms_oClass;
    case 1: return &ASyndicateGruntMelee::ms_oClass;
    case 2: return &ASyndicateGruntBomber::ms_oClass;
    case 3: return &ASyndicateGruntW::ms_oClass;
    case 4: return &ASyndicateGruntUWMelee::ms_oClass;
    case 5: return &ASyndicateGruntUWBomber::ms_oClass;
    case 6: return &ADoomsdayTrooper::ms_oClass;
    case 7: return &ADoomsdayTrooperUW::ms_oClass;
    case 8: return &ADoomsdayTrooperShielded::ms_oClass;
    case 9: return &ADoomsdayTrooperShieldedUW::ms_oClass;
    case 10: return &AGhostPirate::ms_oClass;
    case 15: return &AGhostGuard::ms_oClass;
    case 16: return &AGhostGeneric::ms_oClass;
    case 11: return &AGiantClam::ms_oClass;
    case 12: return &AJellyFishHarvester::ms_oClass;
    case 13: return &APhaseSoldier::ms_oClass;
    case 14: return &AGoddardISD::ms_oClass;
    case 17: return &AVlad::ms_oClass;
    case 18: return &AWalker::ms_oClass;
    case 19: return &AGhostRat::ms_oClass;
    case 20: return &AJackFenton::ms_oClass;
    case 21: return &AMiniFleabot::ms_oClass;
    case 22: return &AFleabotBoss::ms_oClass;
    case 23: return &APopper::ms_oClass;
    case 24: return &ACrocker::ms_oClass;
    case 25: return &APlankton::ms_oClass;
    case 26: return &ACalamitous::ms_oClass;
    default: return TNULL;
    }
}



// The breakable-toy spawner at the start of the unit.
TUnk7F0C8CD0::TUnk7F0C8CD0(ANTEntityManager *a_pManager)
{
    TUnk7F0C8CD0 *a_pThis = this;
    TVector4 vColour(0.43f, 0.43f, 0.43f, 1.0f);
    a_pThis->m_pUnk5C = (void *)lbl_8005E3E8;
    lbl_80195AEC = a_pThis;
    for (TINT i = 0; i < 10; ++i) {
        const TCHAR *szName = "buildingblocks";
        switch (i % 5) {
        case 1: szName = "toy_ball"; break;
        case 2: szName = "toy_yacht"; break;
        case 3: szName = "toybucketspade"; break;
        case 4: szName = "toyspinningtop"; break;
        }
        void *pProp = a_pManager->Unk7F080774(&APropBreakable::ms_oClass);
        a_pThis->m_apProps[i] = pProp;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        ((APropBreakable *)pProp)->Unk92(oMatrix, vColour, (TINT)szName, 1, 0, 0);
        ((APropBreakable *)pProp)->Unk7F08461C(0);
        ANTWorldEntity *pPropEntity = &static_cast<ANTWorldEntity &>(*static_cast<TObject *>(pProp));
        pPropEntity->Unk7F0823C4(TFALSE);
        pPropEntity->m_pUnk38->m_iUnk00 = 0;
        pPropEntity->m_iUnk3C = 0;
        a_pThis->m_aiFlags[i] = 1;
    }
    a_pThis->m_iUnk58 = ARandom::ms_pSingleton->m_oRandom.GetInt(9);
}

void Unk7F0C8EFC(TUnk7F0C8CD0 *a_pThis, TINT a_iFlag)
{
    a_pThis->m_pUnk5C = (void *)lbl_8005E3E8;
    TINT iFlag = a_iFlag & 1;
    lbl_80195AEC = TNULL;
    if (iFlag)
        TFree(a_pThis);
}

TINT Unk7F0C8F38(TUnk7F0C8CD0 *a_pThis)
{
    if (a_pThis->m_iUnk58 > 8)
        a_pThis->m_iUnk58 = 0;
    else
        ++a_pThis->m_iUnk58;
    TINT i = a_pThis->m_iUnk58;
    if (a_pThis->m_aiFlags[i] == 1) {
        void **pProps = a_pThis->m_apProps;
        a_pThis->m_aiFlags[i] = 0;
        return (TINT)pProps[a_pThis->m_iUnk58];
    }
    return 0;
}

void Unk7F0C8F8C(TUnk7F0C8CD0 *a_pThis, void *a_pProp)
{
    ((APropBreakable *)a_pProp)->Unk91();
    for (TINT i = 0; i < 10; ++i) {
        if (a_pProp == a_pThis->m_apProps[i]) {
            a_pThis->m_aiFlags[i] = 1;
            return;
        }
    }
}

ASyndicateGrunt::ASyndicateGrunt(TINT a_iUnk0, TINT a_iUnk4)
    : AEnemy(a_iUnk0 == 0 ? s_strGruntg.m_oString : s_strGruntw.m_oString),
      m_iUnk400(a_iUnk4), m_iBone404(0), m_iUnk408(0), m_iUnk40C(0),
      m_fUnk410(0.0f), m_fUnk414(0.0f), m_iUnk418(0), m_fUnk41C(0.0f),
      m_pUnk420(TNULL), m_iUnk424(0)
{
    m_iUnk428 = 0;
    ANTWorldEntityAnimated *pEntity = static_cast<ANTWorldEntityAnimated *>(static_cast<ANTCharEntity *>(this));
    pEntity->Unk7F08461C(1);
    ((ANTCharEntity *)pEntity)->Unk7F079494();
    ((ANTCharEntity *)pEntity)->Unk7F079564();
    pEntity->Unk7F082720();
    ((ANTCharEntity *)pEntity)->Unk7F07A5C4(0);
    TVector4 vColour(0.45f, 0.2f, 0.2f, 1.0f);
    Unk7F082B04(vColour);

    AAIPathFinder *pPathFinder = ((ANTWorldEntity *)pEntity)->FindComponent<AAIPathFinder>();
    pPathFinder->m_iUnk10 = 4;

    ((ANTCharEntity *)pEntity)->m_fUnk158 = g_pUnk80195B7C->m_pUnk10->m_fUnk0;
    ((ANTCharEntity *)pEntity)->m_fUnk15C = g_pUnk80195B7C->m_pUnk10->m_fUnk4;
    ((ANTCharEntity *)pEntity)->m_iUnk17C = g_pUnk80195B7C->m_pUnk0->m_iUnk0;
    ((ANTCharEntity *)pEntity)->m_iUnk180 = g_pUnk80195B7C->m_pUnk0->m_iUnk0;

    AGndMotorComponent *pMotor = ((ANTWorldEntity *)pEntity)->FindComponent<AGndMotorComponent>();
    pMotor->Unk19(1.0f);

    TRef<AModelInstance> oModel(pEntity->m_pAnimD0->GetModelInstance());
    TString8 oName("ch_r_locator", TNULL);
    m_iBone404 = oModel->Unk7F05C1C0(oName);
    oModel->Unk7F05D9BC(m_iUnk400, 0.0f);
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(pEntity, -0.4f);
    m_pUnk3B4 = new TUnk7F1E5D34(pEntity, -0.6f);
}

ASyndicateGrunt::~ASyndicateGrunt()
{
    if (m_pUnk3B4 != TNULL)
        m_pUnk3B4->Unk7F1E5FC0(3);
}

void *ASyndicateGrunt::Unk7F079730()
{
    ASyndicateGruntBehaviour *pBehaviour = (ASyndicateGruntBehaviour *)
        ASyndicateGruntBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(static_cast<ANTWorldEntity *>(this));
    pBehaviour->m_pUnk0C = static_cast<ANTWorldEntity *>(this);
    pBehaviour->GetListNode()->InsertAfter(&static_cast<ANTWorldEntity *>(this)->m_oRoot);
    ((TUnk7F074AC0 *)&(static_cast<ANTWorldEntity *>(this)->m_oComponents.m_pMotor))->Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ASyndicateGrunt::Unk7F0797A4()
{
    ASyndicateGruntSchedule *pSchedule = (ASyndicateGruntSchedule *)
        ASyndicateGruntSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(static_cast<ANTWorldEntity *>(this));
    pSchedule->m_pUnk0C = static_cast<ANTWorldEntity *>(this);
    pSchedule->GetListNode()->InsertAfter(&static_cast<ANTWorldEntity *>(this)->m_oRoot);
    ((TUnk7F074AC0 *)&(static_cast<ANTWorldEntity *>(this)->m_oComponents.m_pMotor))->Unk7F074AB4(pSchedule);
}

void ASyndicateGrunt::Unk7F0BCCC0()
{
    m_iUnk418 ^= 1;
    AEnemy::Unk7F0BCCC0();
}

void ASyndicateGrunt::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AEnemy::Unk7F082B5C(a_fDeltaTime);
    m_fUnk410 += a_fDeltaTime;
    if (m_pUnk420 != 0) {
        m_fUnk41C += a_fDeltaTime;
        if (!(m_fUnk41C <= 2.2f))
            Unk7F0C9E34();
    }
    TINT eState = Unk7F084624();
    switch (eState) {
    case 0x21:
    case 0x22:
        m_fUnk410 = 0.0f;
        if (m_iUnk408 != 0)
            Unk7F0C9760();
        break;
    }
    m_pUnk3B4->Unk7F1E621C(a_fDeltaTime);
}

void ASyndicateGrunt::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    Unk7F0C9E34();
    AEnemy::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

void ASyndicateGrunt::Unk7F084690()
{
    Unk7F0BE268(0);
    m_iUnk40C = 0;
    Unk7F0C9E34();
    AEnemy::Unk7F084690();
}

void ASyndicateGrunt::Unk7F0804C4()
{
    TFLOAT *pf = &static_cast<ANTCharEntity *>(this)->m_fUnk178;
    switch (m_iUnk400) {
    case 0: *pf = g_pUnk80195B7C->m_pUnk10->m_fUnkC; return;
    case 2: *pf = g_pUnk80195B7C->m_pUnk10->m_fUnk10; return;
    case 1: *pf = g_pUnk80195B7C->m_pUnk10->m_fUnk14; return;
    }
}

void ASyndicateGrunt::Unk7F0C9E34()
{
    if (m_pUnk420 != TNULL) {
        m_fUnk41C = s_aASyndicateGrunt490[0];
        ((TUnk7F16D7CC *)m_pUnk420)->m_pUnk08->Unk06();
        m_pUnk420 = TNULL;
    }
}

void ASyndicateGrunt::Unk7F07E24C()
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    if (pEntity->m_iUnk2B4 == 1) {
        Unk7F084810(3, -1.0f);
        return;
    }
    if (Unk7F0C0840() != 0) {
        ASyndicateGruntSchedule *pSchedule = static_cast<ANTWorldEntity *>(this)->FindComponent<ASyndicateGruntSchedule>();
        if (pSchedule != TNULL)
            pSchedule->Unk7F1C1548(0x17);
        return;
    }
    ASyndicateGruntSchedule *pSchedule = static_cast<ANTWorldEntity *>(this)->FindComponent<ASyndicateGruntSchedule>();
    if (pSchedule != TNULL)
        pSchedule->Unk7F1C1548(0x17);
}

void ASyndicateGrunt::Unk7F07C2F0(TINT a_iState)
{
    ANTWorldEntityAnimated *pEntity = static_cast<ANTWorldEntityAnimated *>(static_cast<ANTCharEntity *>(this));
    switch (a_iState) {
    case 0x21:
        if (pEntity->m_pAnimD0->Unk7F020E64(s_strRecoil.m_oString) == TNULL) {
            if (((ANTCharEntity *)pEntity)->m_iUnk2B4 == 1) {
                m_oComponents.m_pMotor->Unk7F0B94C8();
                m_oComponents.m_pMotor->Unk7F0BABF8(1);
            }
            pEntity->m_pAnimD0->PlayAnimation(s_strRecoil.m_oString);
            ANamedAnimationSet *pSet = pEntity->m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
            TUnk7F022F6C *pAnim = pSet->Unk7F023ECC(s_strRecoil.m_oString);
            ::Unk7F083FF4(pAnim, pAnim->m_fUnk28);
        }
        return;
    case 0x22:
        if (pEntity->m_pAnimD0->Unk7F020E64(s_strShock.m_oString) == TNULL) {
            if (((ANTCharEntity *)pEntity)->m_iUnk2C4 == 1) {
                m_oComponents.m_pMotor->Unk7F0B94C8();
                m_oComponents.m_pMotor->Unk7F0BABF8(1);
            }
            pEntity->m_pAnimD0->PlayAnimation(s_strShock.m_oString);
        }
        return;
    case 0x83: Unk7F0BFAB4(s_strGruntShock.m_oString); return;
    case 0x1F: Unk7F0BFAB4(s_strGruntBomb.m_oString); return;
    case 0x20: Unk7F0BFAB4(s_strBombRelease.m_oString); return;
    case 0x1E: Unk7F0BFAB4(s_strImpactStart.m_oString); return;
    case 0x1B: Unk7F0BFAB4(s_strImpactEnd.m_oString); return;
    default: AEnemy::Unk7F07C2F0(a_iState); return;
    }
}

void ASyndicateGrunt::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated *pEntity = static_cast<ANTWorldEntityAnimated *>(static_cast<ANTCharEntity *>(this));
    if (Unk7F084624() == 2) {
        m_fUnk414 -= a_fDeltaTime;
        if (m_fUnk414 <= 0.0f && pEntity->m_pAnimD0->Unk7F020E64(s_strDeath.m_oString) == TNULL) {
            pEntity->m_pAnimD0->PlayAnimation(s_strDeath.m_oString);
            m_fUnk414 = 3.0f + (7.0f - 3.0f) * (TFLOAT)(TUINT)ARandom::ms_pSingleton->m_oRandom.RandRaw() * 4.6566129E-10f * 176.0f / 2.0f;
            return;
        }
        if (pEntity->m_pAnimD0->Unk7F020E64(s_strDeath.m_oString) == TNULL
            && pEntity->m_pAnimD0->Unk7F020E64(s_strIdle2.m_oString) == TNULL)
            pEntity->m_pAnimD0->PlayAnimation(s_strIdle2.m_oString);
    } else {
        ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
    }
}

void ASyndicateGrunt::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    if (a_pBreakpoint->GetClass()->operator==(AAnimationBreakpointFrame::ms_oClass) != TTRUE)
        return;
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pBreakpoint;
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    if (pFrame->m_strName == s_strImpactStart.m_oString) {
        m_iUnk408 = 1;
        return;
    }
    if (pFrame->m_strName == s_strImpactEnd.m_oString) {
        m_iUnk408 = 0;
        return;
    }
    if (pFrame->m_strName == s_strGruntBomb.m_oString) {
        TRef<AModelInstance> oModel(pEntity->m_pAnimD0->GetModelInstance());
        TMatrix44 oBone;
        Unk7F05C25C(&oModel, m_iBone404, oBone);
        TMatrix44 oTransform = oBone;
        TVector4 vDirection = pEntity->Unk7F084050();
        vDirection.Multiply(-2.0f);
        vDirection.Multiply(3.5f);
        Unk7F0C9E34();
        m_pUnk420 = Unk7F16D5C4(TUnk80195C20::ms_pSingleton, 0, oTransform.AsBasisVector4(BASISVECTOR_RIGHT), vDirection);
        if (m_pUnk420 != TNULL) {
            m_fUnk41C = 0.0f;
            m_pUnk420->m_pUnk40 = pEntity;
            m_pUnk420->m_iUnk54 = m_iBone404;
            m_pUnk420->m_iUnk50 = 1;
        }
        return;
    }
    if (pFrame->m_strName == s_strBombRelease.m_oString) {
        if (m_pUnk420 != TNULL) {
            TVector4 vDirection = pEntity->Unk7F084050();
            vDirection.Multiply(-2.0f);
            vDirection.Multiply(3.5f);
            ((AProjectileGruntBomb *)m_pUnk420)->Unk7F186298(vDirection);
            m_pUnk420 = TNULL;
        }
        return;
    }
    if (pFrame->m_strName == s_strGruntShock.m_oString) {
        TRef<AModelInstance> oModel(pEntity->m_pAnimD0->GetModelInstance());
        TMatrix44 oBone;
        Unk7F05C25C(&oModel, m_iBone404, oBone);
        TMatrix44 oTransform = oBone;
        TINT iId = 0x3D;
        if (pEntity->m_iUnk2B4 != 0)
            iId = 0x2E;
        lbl_80195D50->Unk7F1E0B30(pEntity, iId, &oTransform.AsBasisVector4(BASISVECTOR_RIGHT), 0,
            1.0f, 16.0f, -90.0f, 0.35f);
        return;
    }
    if (pFrame->m_strName == s_strSoundImpact.m_oString) {
        Unk7F0BDF20(0x108);
    }
}

void ASyndicateGrunt::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState == 0x14)
        return;
    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB
        && a_iState != 0xC && a_iState != 0xD) {
        m_oComponents.m_pMotor->Unk7F0BAC08(1);
        m_oComponents.m_pMotor->Unk7F0BAC10(1);
    }
    AEnemy::Unk7F084810(a_iState, a_fTime);
}

void ASyndicateGrunt::Unk7F07E49C()
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    if (pEntity->m_iUnk2B4 == 1) {
        Unk7F084810(0xB, -1.0f);
        return;
    }
    ASyndicateGruntSchedule *pSchedule = ((ANTWorldEntity *)pEntity)->FindComponent<ASyndicateGruntSchedule>();
    if (pSchedule != TNULL)
        pSchedule->Unk7F1C1548(0x27);
}

void ASyndicateGrunt::Unk7F07E374()
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    if (pEntity->m_iUnk2B4 == 1) {
        Unk7F084810(0x81, -1.0f);
        return;
    }
    ASyndicateGruntSchedule *pSchedule = ((ANTWorldEntity *)pEntity)->FindComponent<ASyndicateGruntSchedule>();
    if (pSchedule != TNULL)
        pSchedule->Unk7F1C1548(0x26);
}

void ASyndicateGrunt::Unk7F08048C()
{
    Unk7F0C9E34();
    Unk7F084810(0x21, -1.0f);
}

TFLOAT ASyndicateGrunt::Unk7F080490(TINT /* a_iUnk */)
{
    Unk7F0803DC(6);
    Unk7F084810(0x22, -1.0f);
}

inline TBOOL ASyndicateGrunt::Unk7F080464() { return TTRUE; }
inline TBOOL ASyndicateGrunt::Unk7F08046C() { return TTRUE; }
// The 1.0f after the class name in .rodata.
static const TFLOAT s_fUnk5EBA8[3] = { 1.0f, 1.0f, 1.0f };
inline TFLOAT ASyndicateGrunt::Unk7F080494() { return s_fUnk5EBA8[0]; }
inline TINT ASyndicateGrunt::Unk145() { return 0; }
inline TFLOAT ASyndicateGrunt::Unk7F0CB044() { return g_pUnk80195B7C->m_pUnk4->m_fUnk0; }

void ASyndicateGrunt::Unk7F0C9760()
{
    if (lbl_801973B0 == 0) {
        lbl_80127F20.Set(0.1f, 0.1f, 0.1f, 1.0f);
        lbl_801973B0 = 1;
    }
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    TRef<AModelInstance> oModel(pEntity->m_pAnimD0->GetModelInstance());
    TMatrix44 oMatrix;
    Unk7F05C25C(0, m_iBone404, oMatrix);
    TVector4 vResult;
    TFLOAT fRadius = 0.05f;
    void *pOut1, *pOut2;
    TObject *pFound = Unk7F063110(
        TUnk801958E8::ms_pSingleton, &vResult, &lbl_80127F20, &TVector4::VEC_NEGY,
        fRadius, &pOut1, &pOut2, TNULL, (void *)pEntity->m_oComponents.m_pMotor, 0.0f, 0, 0, -0x93, 0x27);
    if (pFound == TNULL || (TUINT)(((TUnk7F0649Node *)pFound)->m_iUnk0 - 1) > 1)
        return;
    ANTWorldEntity *pTarget = &static_cast<ANTWorldEntity &>(*pFound);
    AAIBehaviour *pBehaviour = TNULL;
    if (pEntity->m_iUnk2B4 == 0) {
        pBehaviour = ((ANTWorldEntity *)pEntity)->FindComponent<AAIBehaviour>();
        if (!pBehaviour->Unk7F1B833C(static_cast<ANTCharEntity *>(pTarget)))
            return;
    } else {
        // The original reads the component list at +0x28 of the pointer at
        // 0x2B8 without adjusting it.
        ANTWorldEntity *pRoot = (ANTWorldEntity *)(void *)pEntity->m_pUnk2B8;
        T2SList<ANTEntityComponent>::Iterator end(&pRoot->m_oRoot);
        for (T2SList<ANTEntityComponent>::Iterator it = pRoot->m_oRoot.Next();
             it != end; it++) {
            if (it->GetClass()->IsA(&AAIBehaviour::ms_oClass)) {
                pBehaviour = (AAIBehaviour *)((ANTEntityComponent *)it);
                break;
            }
        }
        if (!pBehaviour->Unk7F1B833C(static_cast<ANTCharEntity *>(pTarget)))
            return;
    }
    TVector4 vHit = vResult;
    if (pEntity->m_iUnk2B4 == 1)
        ((AAIBehaviour *)pTarget)->Unk7F1B889C();
    else
        ((AAIBehaviour *)pTarget)->Unk7F1B889C();
    Unk7F0BFE78();
    m_iUnk408 = 0;
}

void ASyndicateGrunt::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    void *pName = pFrame->m_strName.m_pPtr;
    if (pName == s_strRecoil.m_oString.m_pPtr) {
        if (pEntity->m_iUnk2B4 == 1) {
            m_oComponents.m_pMotor->Unk7F0BABF8(0);
            Unk7F084810(2, -1.0f);
        }
    } else if (pName == s_strShock.m_oString.m_pPtr) {
        if (pEntity->m_iUnk2B4 == 1) {
            m_oComponents.m_pMotor->Unk7F0BABF8(0);
            if (pEntity->m_pAnimD0->m_oUnk18.Unk7F024BC8() == 0) {
                m_oComponents.m_pMotor->Unk7F0BAC08(2);
            }
        }
    } else if (pName == s_strBombRelease.m_oString.m_pPtr) {
        ((AAnimatableObject *)a_pBreakpoint)->PlayAnimation(s_strGruntBomb.m_oString);
        m_oComponents.m_pMotor->Unk7F0B94C8();
    } else if (pName == s_strGruntBomb.m_oString.m_pPtr) {
        m_oComponents.m_pMotor->Unk7F0BAC08(1);
        m_oComponents.m_pMotor->Unk7F0BAC10(1);
        m_oComponents.m_pMotor->Unk7F0B94C8();
        if (Unk7F084688() == 0) {
            if (pEntity->m_iUnk2B4 != 1)
                Unk7F079918(pEntity, 1);
            else
                Unk7F084810(2, -1.0f);
        }
    } else if (pName == s_strSpark.m_oString.m_pPtr) {
        if (Unk7F084624() != 0xC && Unk7F084624() != 0xD) {
            m_oComponents.m_pMotor->Unk7F0BAC10(1);
            if (Unk7F084688() == 0) {
                if (pEntity->m_iUnk2B4 != 0)
                    Unk7F084810(2, -1.0f);
                else
                    Unk7F079918(pEntity, 1);
            }
        }
    }
    AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}
