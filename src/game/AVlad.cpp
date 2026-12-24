// Unit 0x7F0EE484-0x7F0F16A4 (was game/Unk7F0EE484.cpp): AVlad
// (include/game/AVlad.h), the vampire boss.
#include <new>
// The original's .rodata has this header's "[ERROR] ..." string and two ""
// strings between "bad_alloc" and this unit's own strings.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2SList.h"
#include "toshi/TStringManager.h"
#include "game/AVlad.h"
#include "game/AVladBehaviour.h"
#include "game/AVladSchedule.h"
#include "game/AShieldVlad.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/TUnk7F074AB4.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACamera.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195D14.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk80195718.h"
#include "game/AEntityParams.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAIBehaviour.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1F6A24.h"
#include "game/TUnk7F0EE51CStrings.h"
#include "game/TUnk80197CFC.h"
#include "game/AProjectileVlad.h"

extern TQuaternion g_oIdentityQuat __asm__("lbl_8012EEC0");

// The three pooled strings built in this unit's static initialiser.
static TPString8Static s_strVladCapeLp("cape_lp");

static TPString8Static s_strVladFastMissileFire("FastMissileFire");

static TPString8Static s_strVladFastMissileStopFiring("FastMissileStopFiring");

extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");

// Helpers whose units are still the original's code. Their names are the
// addresses of the functions (no Toshi decomp names them).

// The damage of a hit of type a_iType (from the tuning values at
// lbl_8019599C).
TINT Unk7F0768D4(TINT a_iType) __asm__("fn_7F0768D4");

// Whether a hit type is one of the attacks (1 to 0x38).
TBOOL Unk7F0776EC(TINT a_iType) __asm__("fn_7F0776EC");

TDEFINE_CLASS(AVlad, AEnemyBoss, 0x10000, 16);

// Adds the reference while the model is used, as TRef does.
static inline TRef<AModelInstance> GetModel(ANTCharEntity *a_pChar)
{
    return a_pChar->m_pAnimD0->GetModelRef();
}

AVlad::AVlad()
    : AEnemyBoss(TUnk7F0EE51CStrings::ms_strVlad)
    , m_iUnk414(0)
    , m_iUnk418(0)
    , m_iUnk41C(-1)
    , m_iUnk420(-1)
    , m_iUnk424(-1)
    , m_iUnk428(1)
    , m_iUnk42C(0)
    , m_iUnk430(0)
    , m_fUnk434(0.0f)
    , m_fUnk438(-1.0f)
    , m_fUnk43C(0.0f)
    , m_oVec480(&lbl_80197624, 4, 4)
    , m_oUnk49C(&TUnk7F0EE51CStrings::ms_strVladFistFire, &TUnk7F0EE51CStrings::ms_strVladFistChargeup)
    , m_oUnk4B0(static_cast<ANTCharEntity *>(this))
{
    // The first steps go through a pointer to the ANTCharEntity base; the
    // later ones convert this again (the original computes this + 0x10 a
    // second time after the model call).
    {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        pChar->ANTWorldEntityAnimated::SetVisible(1);
        pChar->CreateBaseComponents();
        pChar->CreateAIComponents();
        pChar->ResetComponents();
        pChar->SetPlayerControlled(0);
        pChar->ANTCharEntity::SetHalfSize(TVector4(0.5f, 1.2f, 0.5f, 1.0f));

        TINT iHealth = *g_pUnk80195B1C->m_piUnk0;
        pChar->m_iUnk17C = iHealth;
        m_iUnk180 = iHealth;
        m_pShield410 = new AShieldVlad((TINT)pChar, 2.0f);
        m_iUnk498 = 0;
        pChar->m_oUnk84.Set(2, TFALSE);
        GetModel(pChar)->Unk7F05D870();
    }
    ANTCharEntity::Unk7F07F678(0);
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(static_cast<ANTCharEntity *>(this), 1.5f);
    m_iUnk420 = GetModel(this)->Unk7F05C1C0(TString8("c_r_hand"));
    m_iUnk424 = GetModel(this)->Unk7F05C1C0(TString8("c_l_hand"));
    m_pUnk4AC = new TUnk7F1E5D34(this, -1.2f);
    Unk7F0C3B14((TUnk7F01C4FC *)new TUnk7F01F00C(static_cast<ANTCharEntity *>(this)));
    Unk7F0EEAF0();
    if (TUnk80195AE0::ms_pSingleton->Unk7F0C4794(0xF) <= 3)
        TUnk80195AE0::ms_pSingleton->Unk7F0C404C(0xF, 4);
    Unk7F0C37D0();
    Unk7F0C3BF4(0x265);
    Unk7F0C3C08(TUnk80195718::ms_pSingleton->m_pUnk14->m_iUnk00, TUnk80195718::ms_pSingleton->m_pUnk14->m_fUnk04,
                TUnk80195718::ms_pSingleton->m_pUnk14->m_fUnk08);
}

AVlad::~AVlad()
{
    if (m_pShield410->Unk7F1ED4DC() != 0)
        m_pShield410->Unk7F1ECBF8();
    if (m_pShield410)
        delete m_pShield410;
    if (m_pUnk4AC)
        delete m_pUnk4AC;
}

void AVlad::Unk7F0EEAF0()
{
    TString8 oName;
    for (TINT i = 0; i < 4; i++) {
        oName.Format("Vlad_0%d", i);
        ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(TPString8::Create(TUnk80196050::GetTPString8Pool(), oName));
        m_apUnk460[i] = pEntity;
    }
    m_apSummonPoints[0] = ANTWorldEntity::FindEntity(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Summon_00"));
    m_apSummonPoints[1] = ANTWorldEntity::FindEntity(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Summon_01"));
    m_apSummonPoints[2] = ANTWorldEntity::FindEntity(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Summon_03"));
    m_apSummonPoints[3] = ANTWorldEntity::FindEntity(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Summon_04"));
}

void AVlad::Tick(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    TUnk7F074AC0 *pComponents = &m_oComponents;
    if (pComponents->m_pUnk14->m_iUnk10 != 0) {
        pChar->ANTCharEntity::Tick(a_fDeltaTime);
        return;
    }

    T2DynamicVector<ANTCharEntity *> *pNearby = &m_oVec480;
    TUnk7F1E939C *pFists = &m_oUnk4B0;
    void *pTarget = static_cast<AAIBehaviour *>((void *)pComponents->m_pBehaviour)->GetSelectedEnemy();
    if (IsDead() != 0 && GetState() != 0x83) {
        Unk7F084690();
        if (m_pUnk4AC->m_iUnk18 != 0)
            m_pUnk4AC->Unk7F1E6144();
        FindComponent<AVladSchedule>()->StartSchedule(0x10);
    }
    if (pTarget && m_iUnk418 == 0)
        Unk7F0BFDC4();

    if (m_fUnk434 > 0.0f)
        m_fUnk434 -= a_fDeltaTime;
    if (m_fUnk438 > 0.0f)
        m_fUnk438 -= a_fDeltaTime;
    if (!Unk7F0C0840() && m_iUnk42C > 0 && m_iUnk42C < g_pUnk80195B1C->m_pUnkC->m_iUnkCC &&
        m_fUnk438 < 0.0f) {
        m_iUnk42C--;
        m_fUnk438 = g_pUnk80195B1C->m_pUnkC->m_fUnkD0;
    }

    m_pUnk4AC->Unk7F1E621C(a_fDeltaTime);
    m_pShield410->Tick(a_fDeltaTime);
    Unk7F0EF8E8(a_fDeltaTime);
    Unk7F0EF1FC();
    AEnemyBoss::Tick(a_fDeltaTime);

    if (m_iUnk498 == 6) {
        TVector4 vPosition = m_vUnk450;
        TFLOAT fDrop;
        if (m_fUnk43C > 0.0f) {
            m_fUnk43C -= a_fDeltaTime;
            fDrop = (1.5f - m_fUnk43C) * 2.0f * 0.6666667f;
        } else {
            fDrop = 2.0f;
        }
        vPosition.y -= fDrop;
        SetPosition(vPosition);
    } else if (m_iUnk498 == 7) {
        TVector4 vPosition = m_vUnk450;
        TFLOAT fDrop;
        if (m_fUnk43C > 0.0f) {
            m_fUnk43C -= a_fDeltaTime;
            fDrop = m_fUnk43C * 2.0f * 0.6666667f;
        } else {
            fDrop = 0.0f;
        }
        vPosition.y -= fDrop;
        SetPosition(vPosition);
    }

    // The nearby players: start again when one has gone, then add the
    // missing ones.
    for (TINT i = 0; i < pNearby->Size(); i++) {
        if (static_cast<ANTCharEntity *>(pNearby->At(i))->IsPlayerControlled() == 0) {
            pNearby->Clear();
            break;
        }
    }
    if (pNearby->Size() < (TINT)TUnk80195D14::ms_pSingleton->Unk7F1C6A0C()) {
        for (TINT i = 0; i < 4; i++) {
            if (TUnk80195D14::ms_pSingleton->Unk7F1C6AEC(i) &&
                TUnk80195D14::ms_pSingleton->Unk7F1C6AEC(i)->IsPlayerControlled()) {
                ANTCharEntity *pPlayer = TUnk80195D14::ms_pSingleton->Unk7F1C6AEC(i);
                pNearby->PushBack(pPlayer);
            }
        }
    }
    pFists->Unk7F1E9F34(a_fDeltaTime);
}

void AVlad::Unk7F0EF1FC()
{
    if (GetState() == 0x83 && m_pShield410->Unk7F1ED4DC() != 0) {
        m_pShield410->Unk7F1ECBF8();
    } else if (m_iUnk498 == 0) {
        m_vUnk450 = m_vTranslation;
        Unk7F0EF4A4(2);
        if (m_pShield410->Unk7F1ED4DC() == 0)
            m_pShield410->Unk7F1ECAC4();
    } else if (m_iUnk414 != 1 && m_fUnk434 < 0.0f) {
        switch (m_iUnk498) {
        case 2:
        case 8:
            Unk7F0EF4A4(3);
            break;
        case 4:
            if ((TFLOAT)m_iUnk180 > (TFLOAT)m_iUnk17C * 0.5f)
                Unk7F0EF4A4(1);
            else
                Unk7F0EF4A4(5);
            break;
        case 6:
            Unk7F0EF4A4(7);
            FindComponent<AVladSchedule>()->StartSchedule(0x50);
            break;
        }
    }
}

void AVlad::Unk7F0EF4A4(TINT a_iState)
{
    if (a_iState == 2)
        SetHalfSize(TVector4(1.2f, 1.2f, 1.2f, 1.0f));
    else
        SetHalfSize(TVector4(0.5f, 1.2f, 0.5f, 1.0f));

    switch (a_iState) {
    case 2: {
        TUnk7F0F5E48Object *pValues = g_pUnk80195B1C->m_pUnkC;
        m_fUnk434 = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pValues->m_fUnkB0, pValues->m_fUnkB4);
        if (m_pShield410->Unk7F1ED4DC() == 0)
            m_pShield410->Unk7F1ECAC4();
        if (m_iUnk42C >= g_pUnk80195B1C->m_pUnkC->m_iUnkCC)
            m_iUnk42C = 0;
        break;
    }
    case 4: {
        TUnk7F0F5E48Object *pValues = g_pUnk80195B1C->m_pUnkC;
        m_fUnk434 = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pValues->m_fUnkB8, pValues->m_fUnkBC);
        break;
    }
    case 6: {
        TUnk7F0F5E48Object *pValues = g_pUnk80195B1C->m_pUnkC;
        m_fUnk434 = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pValues->m_fUnkC0, pValues->m_fUnkC4);
    }
    case 7:
        m_fUnk43C = 1.5f;
        break;
    case 8:
        m_fUnk434 = g_pUnk80195B1C->m_pUnkC->m_fUnkC8;
        if (m_pShield410->Unk7F1ED4DC() != 0)
            m_pShield410->Unk7F1ECBF8();
        if (m_pUnk4AC->m_iUnk18 == 0)
            m_pUnk4AC->Unk7F1E5FF8();
        break;
    case 1:
    case 3:
    case 5:
        if (m_pUnk4AC->m_iUnk18 != 0)
            m_pUnk4AC->Unk7F1E6144();
        m_iUnk414 = 1;
        break;
    }
    m_iUnk498 = a_iState;
}

TFLOAT AVlad::Unk7F0C3D00()
{
    TUnk7F0F5E48Object *p = g_pUnk80195B1C->m_pUnkC;
    if (m_iUnk42C < p->m_iUnkCC)
        return (TFLOAT)(p->m_iUnkCC - m_iUnk42C) / (TFLOAT)p->m_iUnkCC;
    return 0.0f;
}

void AVlad::Unk7F0EF8E8(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (GetState() == 0x4F) {
        TMatrix44 oHand;
        TVector4 vHand;
        {
            TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk420, oHand);
        }
        oHand.GetTranslation(vHand);
        m_oUnk49C.Unk7F1E5410(vHand);
    } else {
        m_oUnk49C.Unk7F1E53A8();
    }
}

void AVlad::Unk7F0EFA14()
{
    if (GetState() != 0x4F && m_oComponents.m_pUnk14->m_iUnk10 == 0)
        return;

    TVector4 vHand;
    TVector4 vDirection;
    TVector4 vTarget;
    TMatrix44 oHand;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    pChar->m_pAnimD0->GetModelRef()->Unk7F05C25C(m_iUnk420, oHand);
    vHand = oHand.GetTranslation();
    if (m_iUnk428 > 5)
        m_iUnk428 = 1;
    // The five shots of a volley spread from 35 degrees left to 35 right.
    TFLOAT fAngle = (TFLOAT)(5 - m_iUnk428) * 17.5f - 35.0f;
    fAngle *= 0.017453294f;

    if (m_iUnk428 == 1) {
        // The first shot picks the point the volley aims at.
        if (static_cast<AAIBehaviour *>(m_pUnk170)->GetSelectedEnemy() &&
            static_cast<ANTWorldEntity *>(static_cast<AAIBehaviour *>(m_pUnk170)->GetSelectedEnemy())
                ->IsA(&ANTCharEntity::ms_oClass)) {
            ANTWorldEntity *pTarget =
                static_cast<ANTWorldEntity *>(static_cast<AAIBehaviour *>(m_pUnk170)->GetSelectedEnemy());
            pTarget->GetPosition(vTarget);
            vTarget.y -= pTarget->GetHalfSize()->y;
            m_vUnk440 = vTarget;
            TVector4 vToTarget = vTarget - GetTranslation();
            vToTarget.NormaliseXZ();
            TFLOAT fTurn = vToTarget.GetAngleBetweenVector(GetFacing());
            if (fTurn > g_fHalfPi * 0.8f)
                m_vUnk440 = GetTranslation() + GetFacing() * 5.0f;
        } else {
            m_vUnk440 = GetTranslation() + GetFacing() * 5.0f;
        }
        if (TVector4::DistanceXZ(m_vUnk440, GetTranslation()) < 2.0f) {
            TVector4 vAway = m_vUnk440 - GetTranslation();
            vAway.y = 0.0f;
            m_vUnk440 = GetTranslation() + vAway * 2.0f;
            m_vUnk440.y = GetTranslation().y;
        }
        m_iUnk418 = 1;
    } else if (m_iUnk428 == 5) {
        m_iUnk418 = 0;
    }

    vDirection = m_vUnk440 - vHand;
    vDirection.RotateY(fAngle);
    vDirection.Normalise();
    vDirection.Multiply(g_pUnk80195B1C->m_pUnk10->m_fUnk8);
    AProjectileVlad *pProjectile =
        (AProjectileVlad *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x13, vHand, vDirection);
    if (pProjectile)
        pProjectile->Unk7F174A54((AActor *)static_cast<ANTCharEntity *>(this));
    m_iUnk428++;
}

AVladBehaviour *AVlad::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AVladBehaviour *pBehaviour = (AVladBehaviour *)AVladBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AVlad::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AVladSchedule *pSchedule = (AVladSchedule *)AVladSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AVlad::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (GetState() == 0x83)
        return;

    if (m_iUnk498 == 2) {
        m_pShield410->HandleMessage(a_pUnk, a_iUnk, a_pOut);
        if (a_iUnk >= 0x1D && a_iUnk <= 0x1F && m_iUnk42C < g_pUnk80195B1C->m_pUnkC->m_iUnkCC) {
            m_iUnk42C += Unk7F0768D4(a_iUnk);
            if (m_iUnk42C >= g_pUnk80195B1C->m_pUnkC->m_iUnkCC) {
                Unk7F0EF4A4(8);
                return;
            }
        }
    } else if (m_iUnk498 != 4 && m_iUnk498 != 8) {
        return;
    }

    if (Unk7F0776EC(a_iUnk) && a_iUnk != 4 && a_iUnk != 5 && m_pShield410->Unk7F1ED4DC() == 0) {
        if (Unk7F0803B8()) {
            m_iUnk414 = 1;
            if (m_iUnk498 != 1)
                Unk7F0EF4A4(1);
        }
        if (m_iUnk498 == 4) {
            m_iUnk414 = 1;
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
            Unk7F07F678(1);
            pChar->m_pUnk20->m_iUnk38 = 0x10;
            pChar->m_iUnk24 = 0x50;
            Unk7F07F5BC(1);
            FindComponent<AVladSchedule>()->StartSchedule(4);
        } else {
            AEnemyBoss::HandleMessage(a_pUnk, a_iUnk, a_pOut);
        }
    }
}

ANTCharEntity *AVlad::Unk7F0F04B0()
{
    if (m_iUnk430 >= m_oVec480.Size())
        m_iUnk430 = 0;
    ANTCharEntity *pTarget = static_cast<ANTCharEntity *>(m_oVec480.At(m_iUnk430));
    if (pTarget == TNULL)
        pTarget = static_cast<ANTCharEntity *>(static_cast<AAIBehaviour *>(m_pUnk170)->GetSelectedEnemy());
    return pTarget;
}

void AVlad::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == TUnk7F0EE51CStrings::ms_strVladCluster) {
        m_iUnk414 = 1;
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        Unk7F07F678(1);
        pChar->m_pUnk20->m_iUnk38 = 0x10;
        pChar->m_iUnk24 = 0x50;
        Unk7F07F5BC(1);
    } else {
        AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

void AVlad::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() != pClass)
        return;

    if (pFrame->m_strName == TUnk7F0EE51CStrings::ms_strBreakpoint) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        if (GetState() == 0x52) {
            m_iUnk414 = 0;
            if (m_iUnk498 == 5) {
                Unk7F0EF4A4(6);
                return;
            }
            Unk7F07F678(0);
            Unk7F07F5BC(0);
            pChar->m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
            pChar->m_iUnk24 = TUnk80197CFC::ms_iFlags | 0xA;
            if (m_iUnk498 == 1)
                Unk7F0EF4A4(2);
            else if (m_iUnk498 == 3)
                Unk7F0EF4A4(4);
        } else if (GetState() == 0x51) {
            if (m_pShield410->Unk7F1ED4DC() != 0)
                m_pShield410->Unk7F1ECBF8();
        } else if (GetState() == 0x4E) {
            Unk7F0F0EF8();
        } else if (GetState() == 0x53) {
            Unk7F07F678(0);
            Unk7F07F5BC(0);
            pChar->m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
            pChar->m_iUnk24 = TUnk80197CFC::ms_iFlags | 0xA;
            TVector4 vDestination = m_vUnk450;
            if (Unk7F0C3818(vDestination, 8.0f) > 0.2f)
                Unk7F0EF4A4(2);
            else
                Unk7F0EF4A4(3);
        }
    } else if (pFrame->m_strName == TUnk7F0EE51CStrings::ms_strMode) {
        if (GetState() == 0x52) {
            SetVisible(1);
            Unk7F07F678(1);
        } else if (GetState() == 0x51) {
            SetVisible(0);
            Unk7F07F678(0);
        }
    } else if (pFrame->m_strName == TUnk7F0EE51CStrings::ms_strShoot) {
        Unk7F0EFA14();
    } else if (pFrame->m_strName == s_strVladFastMissileFire.m_oString) {
        m_oUnk4B0.Unk7F1E9C44();
    } else if (pFrame->m_strName == s_strVladFastMissileStopFiring.m_oString) {
        m_oUnk4B0.Unk7F1E9EE8();
    }
}

void AVlad::PlayStateAnimation(TINT a_iState)
{
    if (a_iState != 0x50)
        Unk7F0F12C0();

    switch (a_iState) {
    case 0x53:
        if (m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strVladShield) == 0)
            m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strVladShield);
        break;
    case 0x4E:
        if (m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strSummon) == 0)
            m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strSummon);
        break;
    case 0x4F: {
        if (m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strVladMissile) == 0)
            m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strVladMissile);
        TMatrix44 oHand;
        TVector4 vHand;
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk420, oHand);
        }
        oHand.GetTranslation(vHand);
        m_oUnk49C.Unk7F1E5320(vHand);
        break;
    }
    case 0x50: {
        if (m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strVladCluster) == 0)
            m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strVladCluster);
        m_iUnk418 = 0;
        AAnimatableObject *pAnim = m_pAnimD0;
        pAnim->SetAnimationSpeed(TUnk7F0EE51CStrings::ms_strVladCluster, Unk7F0F12F0());
        break;
    }
    case 0x52:
        Unk7F0F10B4();
        if (m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strPhaseIn) == 0)
            m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strPhaseIn);
        break;
    case 0x51: {
        if (m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strPhaseOut) == 0)
            m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strPhaseOut);
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        Unk7F07F678(1);
        pChar->m_pUnk20->m_iUnk38 = 0x10;
        pChar->m_iUnk24 = 0x50;
        Unk7F07F5BC(1);
        break;
    }
    case 3:
    case 0xB:
    case 0x81:
        if (Unk7F0C0840()) {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
            if (pChar->m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strStunnedFlinch) == 0) {
                pChar->m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strStunnedFlinch);
                SetStateTimeOut(pChar->m_pAnimD0->GetAnimationDuration(TUnk7F0EE51CStrings::ms_strStunnedFlinch));
            }
        } else {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
            if (pChar->m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strRecoil) == 0) {
                pChar->m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strRecoil);
                SetStateTimeOut(pChar->m_pAnimD0->GetAnimationDuration(TUnk7F0EE51CStrings::ms_strRecoil));
            }
        }
        break;
    default:
        AEnemy::PlayStateAnimation(a_iState);
        break;
    }

    if (a_iState >= 0x4F && a_iState <= 0x50)
        m_iUnk430 = m_iUnk430 < m_oVec480.Size() - 1 ? m_iUnk430 + 1 : 0;
}

void AVlad::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (m_pAnimD0->IsPlayingAnimation(s_strVladCapeLp.m_oString) == 0)
        m_pAnimD0->PlayAnimation(s_strVladCapeLp.m_oString);
    if (m_iUnk498 == 8 && GetState() != 3) {
        if (m_pAnimD0->IsPlayingAnimation(TUnk7F0EE51CStrings::ms_strStunnedLp) == 0)
            m_pAnimD0->PlayAnimation(TUnk7F0EE51CStrings::ms_strStunnedLp);
    } else {
        ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
    }
}

void AVlad::Unk7F084690()
{
    if (m_pShield410->Unk7F1ED4DC() != 0)
        m_pShield410->Unk7F1ECBF8();
}

void AVlad::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemyBoss::Unk7F0BCCC0(a_iUnk);
    AVladSchedule *pSchedule = static_cast<ANTWorldEntity *>(static_cast<ANTCharEntity *>(this))->FindComponent<AVladSchedule>();
    pSchedule->StartSchedule(1);
}

void AVlad::Unk7F0F0EF8()
{
    TINT iBest = 0;
    for (TINT i = ((AVladBehaviour *)m_oComponents.m_pBehaviour)->Unk7F0F1A54();
         i < 4; i++) {
        // The summon point farthest from the players.
        TFLOAT fMax = 0.0f;
        for (TINT j = 0; j < 4; j++) {
            TVector4 vPoint = m_apSummonPoints[j]->m_vTranslation;
            TFLOAT fDistance = Unk7F0C3818(vPoint, 8.0f);
            if (fDistance > fMax) {
                fMax = fDistance;
                iBest = j;
            }
        }
        // CONSTLOCAL: The name is a guess.
        TINT iOne = 1;
        ANTWorldEntity *pJack = ANTWorldEntity::FindEntity(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), TString8("Jack04")));
        TUnk7F0C4380 *pSummoned = TUnk80195AE0::ms_pSingleton->Unk7F0C4380Default(
            0xF, m_apSummonPoints[iBest]->m_vTranslation, g_oIdentityQuat, pJack, iOne);
        pSummoned->m_oComponents.m_pUnk14->Unk7F1B8318();
    }
    Unk7F0C3BC8(0x266, TUnk80195718::ms_pSingleton->m_pUnk14->m_iUnk0C);
}

void AVlad::Unk7F0F10B4()
{
    switch (m_iUnk498) {
    case 1: {
        TVector4 vDestination = m_vUnk450;
        if (Unk7F0C3818(vDestination, 8.0f) > 0.2f)
            SetPosition(m_vUnk450);
        else
            m_iUnk498 = 3;
        break;
    }
    case 5:
        SetPosition(m_vUnk450);
        break;
    case 3:
    case 4: {
        // Teleports to the minion farthest from the players.
        TFLOAT fMax = 0.0f;
        TINT iBest = 0;
        for (TINT i = 0; i < 4; i++) {
            TVector4 vPosition = m_apUnk460[i]->m_vTranslation;
            TFLOAT fDistance = Unk7F0C3818(vPosition, 8.0f);
            if (fDistance > fMax) {
                fMax = fDistance;
                iBest = i;
            }
        }
        SetPosition(m_apUnk460[iBest]->m_vTranslation);
        break;
    }
    }
}

void AVlad::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    AEnemyBoss::UpdateVisibility(a_pUnk, a_iCount);
    if (m_pShield410 != TNULL) {
        if (m_pShield410->Unk7F1ED4DC() != 0)
            m_pShield410->PreRenderUpdate();
    }
    m_oUnk4B0.Unk7F1EA844();
}

void AVlad::Unk7F0F12C0()
{
    TUnk7F1E939C *pHelper = &m_oUnk4B0;
    if (pHelper->m_iUnk3C != 0)
        pHelper->Unk7F1E9EB0();
}

TFLOAT AVlad::Unk7F0F12F0()
{
    if (m_iUnk180 >= m_iUnk17C)
        return g_pUnk80195B1C->m_pUnkC->m_fUnkA8;
    TFLOAT fCurrent = (TFLOAT)m_iUnk180;
    TFLOAT fMax = (TFLOAT)m_iUnk17C;
    if (fCurrent < fMax * 0.1f)
        return g_pUnk80195B1C->m_pUnkC->m_fUnkAC;
    TFLOAT fLow = g_pUnk80195B1C->m_pUnkC->m_fUnkA8;
    TFLOAT fHigh = g_pUnk80195B1C->m_pUnkC->m_fUnkAC;
    return (fHigh - fLow) * (1.0f - (fCurrent - 0.1f) / fMax + 0.1f) + fLow;
}

TBOOL AVlad::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (a_iUnk1 != 0) {
        if (m_pShield410->Unk7F1ED4DC() != 0)
            m_pShield410->Unk7F1ECBF8();
    } else if (m_pShield410->Unk7F1ED4DC() == 0) {
        m_pShield410->Unk7F1ECAC4();
    }
    return ANTCharEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
}

void AVlad::Unk7F0BFB04(TINT a_iUnk)
{
    static_cast<ANTWorldEntity *>(this)->SetVisible(a_iUnk ^ 1);
    if (m_pShield410->Unk7F1ED4DC() != 0)
        m_pShield410->Unk7F1ECBF8();
    TUnk7F1E5D34 *pEffect = m_pUnk4AC;
    if (pEffect->m_iUnk18 != 0)
        pEffect->Unk7F1E6144();
    AEnemy::Unk7F0BFB04(a_iUnk);
}

inline TINT AVlad::Unk145() { return 0x11; }

inline TINT AVlad::Unk7F0C0840() { return (m_iUnk498 ^ 8) == 0; }

// The original's last function constants, -1.0f and 0.0f, are read by no
// code: constants of functions the linker removed (TSTRIPPED). These
// stand-ins give them.
static TSTRIPPED TFLOAT AVlad_StrippedConstant1()
{
    return -1.0f;
}

static TSTRIPPED TFLOAT AVlad_StrippedConstant2()
{
    return 0.0f;
}
