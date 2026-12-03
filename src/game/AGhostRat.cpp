// Unit 0x7F0F73B0-0x7F0F81E8: AGhostRat (include/game/AGhostRat.h), an enemy
// that chases a character until its timer runs out. It owns a behaviour and
// a schedule, and asks its motor to play turn animations when the character
// is outside a narrow forward cone.

#include <new>
// Nothing here uses these, but the original's .rodata has TRenderName.h's
// "[ERROR]" message and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes a header that brings them in.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TMath.h"
#include "game/AGhostRat.h"
#include "game/AMotorComponent.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F069E78.h"
#include "game/AGhostRatBehaviour.h"
#include "game/AGhostRatSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195B40.h"
#include "game/TUnk80195D40.h"

// The pooled strings are this unit's TPString8Statics at 0x801292A8,
// 0x801292B4, 0x801292C0, 0x801292CC, 0x801292D8, 0x801292E4 and
// 0x801292F0.
static TPString8Static s_strAGhostRatName = "ghostrat";
static TPString8Static s_strAGhostRatIdle = "idle_lp";
static TPString8Static s_strAGhostRatWalk = "walk_lp";
static TPString8Static s_strAGhostRatRun = "run_lp";
static TPString8Static s_strAGhostRatDeath = "death";
static TPString8Static s_strAGhostRatTurnLeft = "turn_left";
static TPString8Static s_strAGhostRatTurnRight = "turn_right";

TDEFINE_CLASS(AGhostRat, AEnemy, 0x10000, 16);

// Sets a component slot on the character: the list at 0xAC holds the motor,
// behaviour, move probe and navigator in that order.

// The character-state tests in game/ANTCharEntity.cpp.
TBOOL Unk7F0776EC(TINT a_iUnk) __asm__("fn_7F0776EC");
TBOOL Unk7F077714(TINT a_iUnk) __asm__("fn_7F077714");

// Collision group masks (the world state holds the other one).
extern const TINT lbl_80197CFC;

AGhostRat::AGhostRat()
    : AEnemy(s_strAGhostRatName.m_oString), m_pUnk400(TNULL)
{
    TVector4 oColour;
    TVector4 *pColour = &oColour;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);

    pChar->Unk7F079494();
    pChar->Unk7F079564();
    pChar->Unk7F082720();
    pChar->ANTWorldEntityAnimated::Unk7F08461C(1);
    pChar->Unk7F07A5C4(0);

    pColour->Set(0.35f, 0.25f, 0.35f, 1.0f);
    pChar->Unk7F082B04(*pColour);

    pChar->m_iUnk164 |= 2;

    T2GenericSList::Node *pNode = m_oRoot.Next();
    T2GenericSList::Node *pEnd = &m_oRoot;
    AAIPathFinder *pPathFinder = TNULL;
    while (pNode != pEnd) {
        pPathFinder = static_cast<AAIPathFinder *>(static_cast<ANTEntityComponent *>(pNode));
        if (pPathFinder->GetClass()->IsA(&AAIPathFinder::ms_oClass))
            break;
        pNode = pNode->Next();
    }
    pPathFinder->m_iUnk1C = 4;

    pChar->m_fUnk158 = g_pUnk80195B40->m_fUnk4;
    pChar->m_fUnk15C = g_pUnk80195B40->m_fUnk8;

    TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelInstance());
    oModel->Unk7F05D870();

    TUnk80195D40::ms_pSingleton->Unk7F1D947C(pChar, 0.85f);
    pChar->m_iUnk17C = g_pUnk80195B40->m_iUnk0;
    pChar->m_iUnk180 = g_pUnk80195B40->m_iUnk0;
}

AGhostRat::~AGhostRat()
{
}

void AGhostRat::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TVector4 oDirection;
    TVector4 oTarget;
    TVector4 *pDir = &oDirection;
    AGhostRat *pThis = this;

    if (pThis->Unk7F084688() != 0 && pThis->Unk7F084624() != 0x83) {
        pThis->Unk7F084690();
        AGhostRatSchedule *pSchedule = static_cast<ANTWorldEntity *>(pThis)->FindComponent<AGhostRatSchedule>();
        pSchedule->Unk7F1C1548(0x5E);
    }

    if (!(m_fUnk420 <= 0.0f))
        m_fUnk420 -= a_fDeltaTime;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pThis);
    AMotorComponent *pMotor = pChar->m_oComponents.m_pMotor;
    *pDir = pMotor->Unk24();
    pDir->NormaliseXZ();

    if (Unk7F084624() == 1) {
        oTarget = pThis->Unk7F083F24().GetTranslation();
        TFLOAT fAngle = TMath::AngleBetweenXZ(oTarget, *pDir);
        if (!(fAngle <= 0.05f))
            Unk7F0BFAB4(s_strAGhostRatTurnRight.m_oString);
        else if (!(fAngle >= -0.05f))
            Unk7F0BFAB4(s_strAGhostRatTurnLeft.m_oString);
        else {
            pChar->m_pAnimD0->Unk7F020DF4(s_strAGhostRatTurnRight.m_oString);
            pChar->m_pAnimD0->Unk7F020DF4(s_strAGhostRatTurnLeft.m_oString);
        }
    }

    pThis->AEnemy::Unk7F082B5C(a_fDeltaTime);
}

AGhostRatBehaviour *AGhostRat::Unk7F079730()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AGhostRatBehaviour *pBehaviour = (AGhostRatBehaviour *)AGhostRatBehaviour::ms_oClass.CreateObject();

    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oRoot);
    // The six component pointers start at m_pMotor (TUnk7F074AB4.h).
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AGhostRat::Unk7F0797A4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AGhostRatSchedule *pSchedule = (AGhostRatSchedule *)AGhostRatSchedule::ms_oClass.CreateObject();

    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oRoot);
    // The six component pointers start at m_pMotor (TUnk7F074AB4.h).
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AGhostRat::Unk7F0BCCC0(TINT a_iUnk)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);

    AEnemy::Unk7F0BCCC0(a_iUnk);
    Unk7F0C07D8();

    T2GenericSList::Node *pNode = m_oRoot.Next();
    T2GenericSList::Node *pEnd = &m_oRoot;
    AGhostRatSchedule *pSchedule = TNULL;
    while (pNode != pEnd) {
        pSchedule = static_cast<AGhostRatSchedule *>(static_cast<ANTEntityComponent *>(pNode));
        if (pSchedule->GetClass()->IsA(&AGhostRatSchedule::ms_oClass))
            break;
        pNode = pNode->Next();
    }
    pSchedule->Unk7F1C1548(0x5C);
}

void AGhostRat::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    (void)a_pUnk;
    (void)a_pOut;

    if (Unk7F0776EC((TINT)a_iUnk) || Unk7F077714((TINT)a_iUnk)) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        if (pChar->m_iUnk2B4 == 0 && Unk7F0BE018(-1) == TFALSE) {
            Unk7F084690();
            AGhostRatSchedule *pSchedule = ((ANTWorldEntity *)pChar)->FindComponent<AGhostRatSchedule>();
            pSchedule->Unk7F1C1548(0x5E);
        }
    }
}

void AGhostRat::Unk7F084690()
{
    m_iUnk3D8 = 0;
    m_iUnk3DC = 0;
    Unk7F07F678(0);
    Unk7F07F5BC(0);
    AEnemy::Unk7F084690();
}

void AGhostRat::Unk7F07F5BC(TINT a_iUnk)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);

    ANTCharEntity::Unk7F07F5BC(a_iUnk);
    Unk7F07F678(a_iUnk);

    if (a_iUnk != 0) {
        pChar->m_pUnk20->m_iUnk38 = 0;
        pChar->m_iUnk24 = 0x40;
        return;
    }

    TBOOL bHasSoundManager = ASoundManager::ms_pSingleton != TNULL ? TTRUE : TFALSE;
    if (bHasSoundManager == 1)
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x3B, m_vTranslation.AsVector3(), -1.0f);

    pChar->m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
    pChar->m_iUnk24 = lbl_80197CFC | 8;
}

void AGhostRat::Unk7F07C2F0(TINT a_iUnk)
{
    AEnemy::Unk7F07C2F0(a_iUnk);
}

TBOOL AGhostRat::Unk7F0F7E94()
{
    TBOOL bResult = TFALSE;
    if (!(m_fUnk420 > 0.0f)) {
        if (m_pUnk400 != TNULL) {
            TFLOAT fDistance = TVector4::DistanceXZ(m_vTranslation, m_pUnk400->m_vTranslation);
            bResult = fDistance <= g_pUnk80195B40->m_fUnk18 * g_pUnk80195B40->m_fUnk18;
        }
    }
    return bResult;
}

void AGhostRat::Unk7F0F7F00()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    TINT iZero = 0;

    Unk7F07F5BC(iZero);
    pChar->m_iUnk164 = Unk7F0803CC() & ~4;
    Unk7F0C07D8();

    m_pUnk400->m_iUnk1AC -= (m_pUnk400->m_iUnk1AC > 0 ? 1 : 0);
}

void AGhostRat::Unk7F0F7FA0()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);

    m_fUnk420 = g_pUnk80195B40->m_fUnkC;
    pChar->m_iUnk164 = Unk7F0803CC() & ~4;
}

// Inline virtual functions are written after the static initialiser.
inline TINT AGhostRat::Unk145() { return 0x13; }
