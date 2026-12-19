// Unit 0x7F0FEC20-0x7F102344: AFleabotBoss (include/game/AFleabotBoss.h).

#include <new>
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
// These headers supply strings in the original's .rodata that no function
// here uses.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/AApplication.h"
#include "game/AModelInstance.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAISchedule.h"
#include "game/AAISteer.h"
#include "game/AEnemySchedule.h"
#include "game/AFleabotBoss.h"
#include "game/AFleabotBossBehaviour.h"
#include "game/AFleabotBossSchedule.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk7F1E5D34.h"
#include "game/TUnk7F01B398.h"
#include "game/TUnk80195AE0.h"
#include "game/AProjectileFleabotBossBomb.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195D14.h"
#include "game/APlayerEntity.h"
#include "game/APlayerSchedule.h"
#include "game/TUnk80195960.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/ARandom.h"
#include "toshi/TRandom.h"

// Pooled strings held in other units.


extern TPString8 lbl_80196BE0 __asm__("lbl_80196BE0");
extern const TFLOAT g_fPi __asm__("lbl_801984C8");
extern TPString8 lbl_80196FD0 __asm__("lbl_80196FD0");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern TPString8 lbl_80196FE0 __asm__("lbl_80196FE0");
extern TPString8 lbl_80196FE4 __asm__("lbl_80196FE4");
extern TPString8 lbl_80196FEC __asm__("lbl_80196FEC");
extern const TPString8 lbl_801970A0 __asm__("lbl_801970A0");
extern const TPString8 lbl_801970A8 __asm__("lbl_801970A8");
extern TPString8 lbl_801970CC __asm__("lbl_801970CC");
extern TPString8 lbl_801970D8 __asm__("lbl_801970D8");
extern TPString8 lbl_801970E4 __asm__("lbl_801970E4");
extern TPString8 lbl_801970EC __asm__("lbl_801970EC");
extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");
extern TPString8 lbl_801971F8 __asm__("lbl_801971F8");
extern TPString8 lbl_80197220 __asm__("lbl_80197220");
extern TPString8 lbl_80197260 __asm__("lbl_80197260");
extern TPString8 lbl_80197264 __asm__("lbl_80197264");
extern TPString8 lbl_80197268 __asm__("lbl_80197268");
extern TPString8 lbl_80197278 __asm__("lbl_80197278");
extern TPString8 lbl_8019728C __asm__("lbl_8019728C");
extern TPString8 lbl_80197290 __asm__("lbl_80197290");
extern TPString8 lbl_80196FCC __asm__("lbl_80196FCC");

extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");

static TPString8Static s_strFleaBotBoss = "FleaBotBoss";

TClass *AFleabotBoss::GetClass() const { return &ms_oClass; }
TObject *AFleabotBoss::CreateTObject() { return new AFleabotBoss(); }
TObject *AFleabotBoss::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFleabotBoss(); }

TClass AFleabotBoss::ms_oClass("AFleabotBoss", &AEnemyBoss::ms_oClass,
                               AFleabotBoss::CreateTObject, AFleabotBoss::CreateTObjectInPlace,
                               AFleabotBoss::InitialiseClass, AFleabotBoss::DeinitialiseClass,
                               0x10000, sizeof(AFleabotBoss), 16);

void AFleabotBoss::InitialiseClass() {}
void AFleabotBoss::DeinitialiseClass() {}

AFleabotBoss::AFleabotBoss()
    : AEnemyBoss(lbl_80196FD0), m_iUnk418(0), m_iUnk41C(0), m_iUnk428(0), m_iUnk42C(0),
      m_iUnk430(0), m_fUnk434(0.0f), m_fUnk438(0.0f), m_fUnk43C(0.0f), m_fUnk440(-1.0f),
      m_fUnk444(-1.0f), m_fUnk448(-1.0f), m_fUnk44C(-1.0f)
{
    ANTWorldEntityAnimated::Unk7F08461C(1);
    Unk7F079494();
    Unk7F079564();
    Unk7F082720();
    Unk7F07A5C4(0);
    ANTCharEntity::Unk7F082B04(TVector4(0.6f, 1.2f, 0.6f, 1.0f));
    {
        ANTCharEntity *pChar = this;
        pChar->m_fUnk158 = 2.0f;
        pChar->m_fUnk15C = 2.0f;
        pChar->m_iUnk17C = g_pUnk80195B1C->m_piUnk0[3];
        m_iUnk180 = pChar->m_iUnk17C;
    }
    FindComponent<AMotorComponent>()->Unk13(0.6f);
    ANTCharEntity *pChar = this;
    m_oUnk84.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iUnk420 = oModel->Unk7F05C1C0(TString8("c_r_foot", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iUnk424 = oModel->Unk7F05C1C0(TString8("ch_main_locator", TNULL));
    }
    m_oUnk530.Unk7F1E8F20(g_pUnk80195B1C->m_pUnkC->m_fUnk54, 0.0f, TVector4::VEC_ZERO);
    m_oUnk530.Unk7F1E9388(1.0f);
    m_pUnk3B4 = new TUnk7F1E5D34(pChar, -0.4f);
    m_pUnk510 = TNULL;
    Unk7F100590(0);
    m_iUnk414 = 0;

    m_oUnk5A0 = lbl_801958A0->Unk7F05F25C(TString8("fx_fleabossbodychargeup", TNULL));
    m_oUnk5A0->Unk7F05C808();
    m_oUnk5A0->Unk7F05C010(0);
    m_oUnk5A0->Unk7F05CEC8(0, 0);
    m_iUnk5A8 = m_oUnk5A0->Unk7F05C1C0(TString8("dummy01", TNULL));
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iUnk5AC = oModel->Unk7F05C1C0(TString8("ch_origin", TNULL));
    }
    m_oUnk5A4 = lbl_801958A0->Unk7F05F25C(TString8("fx_fleabossgenimpact", TNULL));
    m_oUnk5A4->Unk7F05C808();
    m_oUnk5A4->Unk7F05C010(0);

    Unk7F0C3B14((TUnk7F01C4FC *)new TUnk7F01B398(pChar));
    Unk7F0FF608();
    Unk7F0BCCC0(0);
}

AFleabotBoss::~AFleabotBoss()
{
    if (m_pUnk3B4 != TNULL)
        delete m_pUnk3B4;

    if (m_oUnk5A0) {
        AModelInstance *pModel = m_oUnk5A0.Get();
        m_oUnk5A0 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_oUnk5A4) {
        AModelInstance *pModel = m_oUnk5A4.Get();
        m_oUnk5A4 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void AFleabotBoss::Unk7F0FF608()
{
    TString8 oName((T2Allocator *)TNULL);
    for (TINT i = 0; i <= 4; i++) {
        oName.Format("waypoint0%d", i + 1);
        TPString8 oPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL);
        m_apWaypoints[i] = ANTWorldEntity::Unk7F0835F0(oPooled);
    }
    TPString8 oPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), "recharge", (TBOOL *)TNULL);
    m_apUnk528[0] = ANTWorldEntity::Unk7F0835F0(oPooled);
}
TVector4 AFleabotBoss::Unk7F0FF730()
{
    if (GetUnk410() == 3 || GetUnk410() == 4) {
        return m_apUnk528[0]->m_vTranslation;
    }
    if (GetUnk410() == 1) {
        return m_apWaypoints[0]->m_vTranslation;
    }
    if (GetUnk410() == 5) {
        return m_apWaypoints[1]->m_vTranslation;
    }
    if (GetUnk410() == 2) {
        TFLOAT fBest = 0.0f;
        TVector4 vBest = static_cast<ANTWorldEntity *>(this)->m_vTranslation;
        for (TINT i = 0; i <= 4; i++) {
            TVector4 v = m_apWaypoints[i]->m_vTranslation;
            TFLOAT f = Unk7F0C3818(v, 8.0f);
            if (!(f <= fBest)) {
                fBest = f;
                vBest = m_apWaypoints[i]->m_vTranslation;
            }
        }
        return vBest;
    }
    return m_apWaypoints[m_iUnk430]->m_vTranslation;
}
TVector4 AFleabotBoss::Unk7F0FF8CC()
{
    // The direction the boss should face, flat on the ground: towards the
    // behaviour's target, towards the prop trigger, or straight ahead.
    TVector4 vDirection;
    if (GetUnk410() == 1 || GetUnk410() == 2 || GetUnk410() == 6 || GetUnk410() == 5) {
        TUnk7F074AC0 &rComponents = m_oComponents;
        ANTCharEntity *pChar = this;
        if (rComponents.GetBehaviour()->Unk7F1B9338() != TNULL) {
            rComponents.GetBehaviour()->Unk7F1B7F84(&vDirection);
            vDirection -= GetTranslation();
            vDirection.NormaliseXZ();
            return vDirection;
        }
        return pChar->Unk7F084050();
    }
    if (GetUnk410() == 3 || GetUnk410() == 4) {
        TString8 oName((T2Allocator *)TNULL);
        // FRAMEGAP: the original's frame has a 16-byte slot here (0x28)
        // that no instruction touches. An unused local here matches but is
        // not written (no padding locals); see docs/prodg_notes.md "Frame
        // gaps".
        oName.Format("FleabBossPropTrigger");
        ANTWorldEntity *pTrigger = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        vDirection = pTrigger->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        return vDirection;
    }
    return Unk7F084050();
}
void AFleabotBoss::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_oUnk530.HasParticle())
        m_oUnk530.Unk7F1E907C(m_vTranslation, a_fDeltaTime);

    if (Unk7F084688() && Unk7F084624() != 0x83) {
        Unk7F084690();
        if (m_pUnk3B4->m_iUnk18 != 0)
            m_pUnk3B4->Unk7F1E6144();
        FindComponent<AFleabotBossSchedule>()->Unk7F1C1548(0x10);
    }

    if (m_iUnk41C == 1) {
        TMatrix44 oTransform;
        m_oUnk5A0->Unk7F05C25C(m_iUnk5A8, oTransform);
        m_oUnk5A4->Unk7F05BBDC(oTransform);
    }

    for (TINT i = 0; i < 2; i++)
        m_aLegs[i].Unk7F1E47F4(a_fDeltaTime);
    TUnk7F1E3E68::Unk7F1E4E6C(a_fDeltaTime);

    if (m_pUnk510 != TNULL) {
        // A bomb is held: drop it after 2.2 seconds or once the target is
        // more than 45 degrees off the boss's facing.
        m_fUnk438 += a_fDeltaTime;
        if (!(m_fUnk438 <= 2.2f))
            Unk7F101F50();
        TUnk7F074AC0 &rComponents = m_oComponents;
        if (rComponents.GetBehaviour()->Unk7F1B9338() != TNULL) {
            TVector4 vTarget;
            TVector4 vForward;
            rComponents.GetBehaviour()->Unk7F1B7F84(&vTarget);
            vTarget -= GetTranslation();
            vTarget.NormaliseXZ();
            vForward = Unk7F084050();
            vForward.NormaliseXZ();
            if (!(vForward.GetAngleBetweenVector(vTarget) <= g_fPi * 0.25f)) {
                Unk7F101F50();
                FindComponent<AFleabotBossSchedule>()->Unk7F1C1548(0x66);
            }
        }
    }

    if (m_iUnk410 == 4) {
        if (!(m_fUnk448 <= 0.0f))
            m_fUnk448 -= a_fDeltaTime;
        if (m_iUnk41C != 0 && !(m_fUnk434 <= 0.0f))
            m_fUnk434 -= a_fDeltaTime;
    } else if (!(m_fUnk434 <= 0.0f)) {
        m_fUnk434 -= a_fDeltaTime;
    }

    if (Unk7F084624() == 0x61) {
        // Jumping up: once above the tuning height, come down.
        if (!(m_vTranslation.y >= -g_pUnk80195B1C->m_pUnkC->m_fUnk54)) {
            Unk7F084810(0x62, -1.0f);
            m_fUnk444 = g_pUnk80195B1C->m_pUnkC->m_fUnk50;
        }
    } else if (Unk7F084624() == 0x62) {
        if (!(m_fUnk444 >= 0.0f)) {
            TVector4 vPosition = m_vTranslation;
            vPosition.y = -g_pUnk80195B1C->m_pUnkC->m_fUnk54;
            Unk7F084118(vPosition);
        } else if (m_oComponents.GetMotor()->Unk15() || m_oComponents.GetMotor()->m_iUnk80 == 2) {
            // Landed: stomp.
            m_iUnk428 = 0;
            Unk7F084810(0x63, -1.0f);
            if (GetUnk410() != 4 && GetUnk410() != 3 && m_iUnk414 == 0) {
                ANTCharEntity *pChar = this;
                for (TINT i = 0; i <= 1; i++) {
                    TUnk7F1E3E68 *pLeg = &m_aLegs[i];
                    if (!pLeg->Unk7F1E4E2C()) {
                        pLeg->Unk7F1E3FBC(m_vTranslation, pChar->m_pUnk20, 0, pChar);
                        break;
                    }
                }
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FE0, m_vTranslation, TVector4::VEC_NEGY, 1);
                TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.08f, 0.5f);
            }
        }
    }

    if (!(m_fUnk440 <= 0.0f))
        m_fUnk440 -= a_fDeltaTime;
    if (!(m_fUnk444 <= 0.0f))
        m_fUnk444 -= a_fDeltaTime;

    if (m_iUnk428 >= g_pUnk80195B1C->m_pUnkC->m_iUnk78 &&
        FindComponent<AFleabotBossSchedule>()->Unk7F1C168C(0x68)) {
        FindComponent<AFleabotBossSchedule>()->Unk7F1C1548(0x68);
        return;
    }
    Unk7F10036C(a_fDeltaTime);
    Unk7F100744(a_fDeltaTime);
    AEnemyBoss::Unk7F082B5C(a_fDeltaTime);
}
void AFleabotBoss::Unk7F10036C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk410 == 2 && ((ANTCharEntity *)this)->m_iUnk180 < ((ANTCharEntity *)this)->m_iUnk17C) {
        if (m_fUnk434 < 0.0f ||
            !((TFLOAT)m_iUnk42C <= ((ANTCharEntity *)this)->m_iUnk17C * g_pUnk80195B1C->m_pUnkC->m_fUnk6C)) {
            Unk7F100590(3);
        }
    } else if (m_iUnk410 == 4) {
        if (m_fUnk434 < 0.0f || ((ANTCharEntity *)this)->m_iUnk180 >= ((ANTCharEntity *)this)->m_iUnk17C) {
            if (!((TFLOAT)((ANTCharEntity *)this)->m_iUnk180 >= ((ANTCharEntity *)this)->m_iUnk17C * g_pUnk80195B1C->m_pUnkC->m_fUnk68)) {
                Unk7F100590(6);
            } else {
                Unk7F100590(1);
            }
        } else if (!(m_fUnk448 >= 0.0f) && m_iUnk41C != 0) {
            ((ANTCharEntity *)this)->Unk7F07DA44(1);
            TUnk7F0F5E48Object *pTuning = g_pUnk80195B1C->m_pUnkC;
            m_fUnk448 = pTuning->m_fUnk70 / (pTuning->m_fUnk74 * (TFLOAT)((ANTCharEntity *)this)->m_iUnk17C);
        }
    } else if (m_iUnk410 == 6 && m_iUnk430 > 4) {
        m_iUnk430 = 0;
        Unk7F100590(2);
    }
}
void AFleabotBoss::Unk7F100590(TINT a_iState)
{
    if (m_iUnk410 == a_iState)
        return;
    m_iUnk410 = a_iState;
    switch (a_iState) {
    case 2: {
        TUnk7F0F5E48Object *pTuning = g_pUnk80195B1C->m_pUnkC;
        if (!((TFLOAT)((ANTCharEntity *)this)->m_iUnk180 >= ((ANTCharEntity *)this)->m_iUnk17C * pTuning->m_fUnk68))
            m_fUnk434 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(pTuning->m_fUnk60, pTuning->m_fUnk64);
        else
            m_fUnk434 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(pTuning->m_fUnk58, pTuning->m_fUnk5C);
        m_iUnk42C = 0;
        break;
    }
    case 4:
        m_fUnk434 = g_pUnk80195B1C->m_pUnkC->m_fUnk70;
        m_iUnk41C = 0;
        break;
    case 6:
        m_iUnk430 = 0;
        m_iUnk42C = 0;
        break;
    }
}
void AFleabotBoss::Unk7F100744(TFLOAT a_fDeltaTime)
{
    // Shakes the camera in phases (m_iUnk414, 1 to 7) while m_fUnk440 is
    // positive. Each phase waits for the tuning's start time (0x8C), then
    // swings the angle over the tuning's duration (0x88) and moves on.
    if (!(m_fUnk440 <= 0.0f)) {
        TUnk7F0F5E48Object *pTuning = g_pUnk80195B1C->m_pUnkC;
        TFLOAT fTime = (m_fUnk44C - pTuning->m_fUnk8C) / pTuning->m_fUnk88;
        TFLOAT fAngle;
        switch (m_iUnk414) {
        case 1:
            fAngle = 0.0f;
            if (!(m_fUnk44C < pTuning->m_fUnk84)) {
                m_fUnk44C = 0.0f;
                m_iUnk414 = 2;
            }
            break;
        case 2:
            if (!(m_fUnk44C >= pTuning->m_fUnk8C)) {
                fAngle = 0.0f;
            } else {
                fAngle = fTime * pTuning->m_fUnk98;
                if (!(fTime <= 1.0f)) {
                    m_fUnk44C = 0.0f;
                    m_iUnk414 = 3;
                }
            }
            break;
        case 3:
            if (!(m_fUnk44C >= pTuning->m_fUnk8C)) {
                fAngle = pTuning->m_fUnk98;
            } else {
                fAngle = fTime * -pTuning->m_fUnk98 + pTuning->m_fUnk98;
                if (!(fTime <= 2.0f)) {
                    m_fUnk44C = 0.0f;
                    m_iUnk414 = 4;
                }
            }
            break;
        case 4:
            if (!(m_fUnk44C >= pTuning->m_fUnk8C)) {
                fAngle = -pTuning->m_fUnk98;
            } else {
                fAngle = fTime * (pTuning->m_fUnk9C + pTuning->m_fUnk98) * 0.5f - pTuning->m_fUnk98;
                if (!(fTime <= 2.0f)) {
                    m_fUnk44C = 0.0f;
                    m_iUnk414 = 5;
                }
            }
            break;
        case 5:
            if (!(m_fUnk44C >= pTuning->m_fUnk8C)) {
                fAngle = pTuning->m_fUnk9C;
            } else {
                fAngle = fTime * -pTuning->m_fUnk9C + pTuning->m_fUnk9C;
                if (!(fTime <= 2.0f)) {
                    m_iUnk414 = 6;
                    m_fUnk44C = 0.0f;
                    if (m_iUnk410 == 4) {
                        Unk7F100590(5);
                        m_oUnk5A0->Unk7F05C010(0);
                        m_oUnk5A4->Unk7F05C010(0);
                        m_iUnk41C = 0;
                    }
                    FindComponent<AFleabotBossSchedule>()->Unk7F1C1548(0x68);
                }
            }
            break;
        case 6:
            if (!(m_fUnk44C >= pTuning->m_fUnk8C)) {
                fAngle = -pTuning->m_fUnk9C;
            } else {
                fAngle = fTime * (pTuning->m_fUnkA0 + pTuning->m_fUnk9C) * 0.5f - pTuning->m_fUnk9C;
                if (!(fTime <= 2.0f)) {
                    m_fUnk44C = 0.0f;
                    m_iUnk414 = 7;
                }
            }
            break;
        case 7:
            if (!(m_fUnk44C >= pTuning->m_fUnk8C)) {
                fAngle = pTuning->m_fUnkA0;
            } else {
                fAngle = fTime * -pTuning->m_fUnkA0 + pTuning->m_fUnkA0;
                if (!(fTime <= 1.0f)) {
                    m_iUnk414 = 0;
                    m_fUnk44C = 0.0f;
                    for (TINT i = 0; i <= 3; i++) {
                        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
                        if (pPlayer->Unk7F080388())
                            pPlayer->Unk7F084810(0xB, -1.0f);
                        else
                            pPlayer->FindComponent<APlayerSchedule>()->Unk7F1C1548(6);
                    }
                }
            }
            break;
        default:
            fAngle = 0.0f;
            break;
        }
        TMatrix44 oShake = TMatrix44::IDENTITY;
        oShake.Unk7F293218(-TMath::Abs(fAngle) * g_pUnk80195B1C->m_pUnkC->m_fUnk94);
        oShake.Unk7F2932B8(fAngle * g_pUnk80195B1C->m_pUnkC->m_fUnk90);
        oShake.Unk7F293358(fAngle);
        TUnk80195960::ms_pSingleton->m_pUnk164->Unk7F01F8B4(oShake);
        m_fUnk44C += a_fDeltaTime;
    } else {
        m_iUnk414 = 0;
    }
}
void *AFleabotBoss::Unk7F079730()
{
    ANTWorldEntity *pOwner = static_cast<AEnemy *>(this);
    AFleabotBossBehaviour *pBehaviour =
        (AFleabotBossBehaviour *)AFleabotBossBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(pOwner);
    pBehaviour->m_pUnk0C = pOwner;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pOwner->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}
void AFleabotBoss::Unk7F0797A4()
{
    ANTWorldEntity *pOwner = static_cast<AEnemy *>(this);
    AFleabotBossSchedule *pSchedule =
        (AFleabotBossSchedule *)AFleabotBossSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(pOwner);
    pSchedule->m_pUnk0C = pOwner;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pOwner->m_oComponents.Unk7F074AB4(pSchedule);
}
void AFleabotBoss::Unk7F084650(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    if (m_iUnk410 != 4 && m_iUnk418 == 0) {
        switch (a_iState) {
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        default:
            AEnemyBoss::Unk7F084650(a_pUnk, a_iState, a_pOut);
            break;
        }
    }
}
void AFleabotBoss::Unk7F0BE1E4(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    m_iUnk428++;
    m_iUnk42C -= a_iUnk;
    AEnemy::Unk7F0BE1E4(a_iUnk, a_pAttacker, a_iKind, a_pPosition);
}
void AFleabotBoss::Unk7F100E68()
{
    // Summons mini fleabots at the waypoint best placed for them until there
    // are as many as the tuning allows.
    TINT iBest = 0;
    for (TINT iCount = ((AFleabotBossBehaviour *)m_oComponents.m_pBehaviour)->Unk67();
         iCount < g_pUnk80195B1C->m_pUnkC->m_iUnk7C; iCount++) {
        TFLOAT fBest = 0.0f;
        for (TINT i = 0; i <= 4; i++) {
            TVector4 v = m_apWaypoints[i]->m_vTranslation;
            TFLOAT f = Unk7F0C3818(v, 8.0f);
            if (!(f <= fBest)) {
                fBest = f;
                iBest = i;
            }
        }
        TUnk80195AE0::ms_pSingleton->Unk7F0C4380Default(0x15, m_apWaypoints[iBest]->m_vTranslation,
                                                        lbl_8012EEC0, TNULL);
    }
}
void AFleabotBoss::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() != pClass)
        return;

    if (pFrame->m_strName.GetPtr() == lbl_80197264.GetPtr()) {
        Unk7F0BFDC4();
    } else if (pFrame->m_strName.GetPtr() == lbl_80197260.GetPtr()) {
        // Grab: the held model follows the claw bone.
        ANTCharEntity *pChar = this;
        TMatrix44 oTransform;
        m_oUnk5A0->Unk7F05BBDC(pChar->Unk7F083F24());
        {
            TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk5AC, oTransform);
        }
        m_oUnk5A0->Unk7F05BEC0(oTransform.GetTranslation());
        m_oUnk5A0->Unk7F05C25C(m_iUnk5A8, oTransform);
        m_oUnk5A4->Unk7F05BBDC(oTransform);
        m_oUnk5A0->Unk7F05C010(1);
        m_oUnk5A4->Unk7F05C010(1);
        m_iUnk41C = 1;
    } else if (pFrame->m_strName.GetPtr() == lbl_80197268.GetPtr()) {
        m_oUnk5A0->Unk7F05C010(0);
        m_oUnk5A4->Unk7F05C010(0);
        m_iUnk41C = 0;
    } else if (pFrame->m_strName.GetPtr() == lbl_80197220.GetPtr()) {
        // Fire: a bomb at the target (the held one, or a new one) and two
        // more turned left and right of it.
        ANTCharEntity *pChar = this;
        ANTWorldEntity *pTarget = (ANTWorldEntity *)pChar->m_oComponents.GetBehaviour()->Unk7F1B9338();
        if (pTarget == TNULL) {
            Unk7F101F50();
            return;
        }
        TVector4 vVelocity;
        // FRAMEGAP: the original's frame has a 16-byte slot here (0x18), as
        // AMiniFleabot's, that no instruction touches. An unused local here
        // matches but is not written (no padding locals); see
        // docs/prodg_notes.md "Frame gaps".
        TVector4 vGun;
        TMatrix44 oTransform;
        {
            TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk424, oTransform);
        }
        oTransform.GetTranslation(vGun);
        vVelocity = (pTarget->GetTranslation() + pTarget->Unk7F082C48()) / 2.0f - vGun;
        TFLOAT fSpeed = g_pUnk80195B1C->m_pUnk8->m_afUnk10[0];
        if (!(vVelocity.Magnitude() <= g_pUnk80195B1C->m_pUnk8->m_afUnk10[0]))
            fSpeed = vVelocity.Magnitude();
        vVelocity.Normalise();
        vVelocity *= fSpeed * 1.2f;
        vVelocity.y = -5.0f;
        if (m_pUnk510 == TNULL) {
            m_pUnk510 = (AProjectileFleabotBossBomb *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x19, vGun, vVelocity);
            if (m_pUnk510 != TNULL) {
                m_fUnk438 = 0.0f;
                m_pUnk510->m_pUnk40 = this;
                m_pUnk510->SetBone(m_iUnk424);
            }
        }
        if (m_pUnk510 != TNULL) {
            m_fUnk438 = 0.0f;
            m_pUnk510->Unk7F17247C(vVelocity);
            m_pUnk510 = TNULL;
        }
        for (TINT i = 0; i <= 1; i++) {
            TVector4 vSide = vVelocity;
            TFLOAT fAngle = g_pUnk80195B1C->m_pUnkC->m_fUnk80 * 0.017453294f;
            vSide.RotateY(i == 1 ? -fAngle : fAngle);
            AProjectileFleabotBossBomb *pBomb =
                (AProjectileFleabotBossBomb *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x19, vGun, vSide);
            if (pBomb != TNULL) {
                pBomb->m_pUnk40 = this;
                pBomb->SetBone(m_iUnk424);
                pBomb->Unk7F17247C(vSide);
            }
        }
    } else if (pFrame->m_strName.GetPtr() == lbl_80196BE0.GetPtr()) {
        Unk7F100E68();
    }
}
void AFleabotBoss::Unk7F07C2F0(TINT a_iUnk)
{
    Unk7F101F50();
    switch (a_iUnk) {
    case 0x64: {
        // Turn towards the behaviour's target (or keep facing ahead): the
        // turn animation depends on the side the target is on.
        ANTCharEntity *pChar = this;
        TUnk7F074AC0 &rComponents = pChar->m_oComponents;
        TVector4 vToTarget;
        TVector4 vTarget;
        TVector4 vForward;
        TVector4 vCross;
        if (rComponents.GetBehaviour()->Unk7F1B9338() != TNULL) {
            rComponents.GetBehaviour()->Unk7F1B7F84(&vTarget);
            vToTarget = vTarget - GetTranslation();
        } else {
            vToTarget = Unk7F084050();
        }
        vToTarget.NormaliseXZ();
        vForward = Unk7F084050();
        vForward.NormaliseXZ();
        TFLOAT fAngle = vForward.GetAngleBetweenVector(vToTarget);
        vToTarget.NormaliseXZ();
        vCross.CrossProduct(vToTarget, vForward);
        if (!(vCross.y < 0.0f) && !m_pAnimD0->Unk7F020E64(lbl_80197290))
            m_pAnimD0->PlayAnimation(lbl_80197290);
        else if (!(vCross.y >= 0.0f) && !m_pAnimD0->Unk7F020E64(lbl_8019728C))
            m_pAnimD0->PlayAnimation(lbl_8019728C);
        break;
    }
    case 0x65: {
        // Throw a bomb from the gun bone at the behaviour's target.
        if (!m_pAnimD0->Unk7F020E64(lbl_80196FCC))
            m_pAnimD0->PlayAnimation(lbl_80196FCC);
        TVector4 vGun;
        TVector4 vVelocity;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk424, oMatrix);
        }
        oMatrix.GetTranslation(vGun);
        m_oComponents.GetBehaviour()->Unk7F1B7F84(&vVelocity);
        vVelocity -= GetTranslation();
        vVelocity.NormaliseXZ();
        vVelocity.y = -2.0f;
        vVelocity.Multiply(3.5f);
        m_pUnk510 = (AProjectileFleabotBossBomb *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x19, vGun, vVelocity);
        if (m_pUnk510 != TNULL) {
            m_fUnk438 = 0.0f;
            m_pUnk510->m_pUnk40 = this;
            m_pUnk510->SetBone(m_iUnk424);
        }
        break;
    }
    case 0x60:
        if (!m_pAnimD0->Unk7F020E64(lbl_801970E4))
            m_pAnimD0->PlayAnimation(lbl_801970E4);
        m_iUnk418 = 1;
        break;
    case 0x61: {
        if (!m_pAnimD0->Unk7F020E64(lbl_801970EC))
            m_pAnimD0->PlayAnimation(lbl_801970EC);
        if (m_iUnk410 != 5)
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FE4, m_vTranslation, TVector4::VEC_NEGY, 1);
        TVector4 vVelocity = TVector4::VEC_ZERO;
        vVelocity.w = 1.0f;
        vVelocity.y = -50.0f;
        m_oComponents.GetMotor()->Unk7F0BB154(vVelocity, 1.0f, -50.0f);
        break;
    }
    case 0x62: {
        if (m_iUnk410 == 1) {
            Unk7F100590(2);
        } else if (m_iUnk410 == 3) {
            Unk7F100590(4);
        } else if (m_iUnk410 == 5) {
            if (!((TFLOAT)m_iUnk180 >= (TFLOAT)m_iUnk17C * g_pUnk80195B1C->m_pUnkC->m_fUnk68))
                Unk7F100590(6);
            else
                Unk7F100590(2);
        }
        ANTCharEntity *pChar = this;
        TUnk7F074AC0 &rComponents = pChar->m_oComponents;
        TVector4 vPosition = Unk7F0FF730();
        rComponents.GetMotor()->Unk18(TVector4::VEC_ZERO);
        vPosition.y = -g_pUnk80195B1C->m_pUnkC->m_fUnk54;
        TVector4 vVelocity = TVector4::VEC_ZERO;
        vVelocity.w = 1.0f;
        vVelocity.y = 50.0f;
        Unk7F084118(vPosition);
        rComponents.GetMotor()->Unk7F0BB154(vVelocity, 0.0f, vVelocity.y);
        rComponents.GetMotor()->Unk25(Unk7F0FF8CC());
        if (!m_pAnimD0->Unk7F020E64(lbl_801970CC))
            m_pAnimD0->PlayAnimation(lbl_801970CC);
        break;
    }
    case 0x63: {
        if (!m_pAnimD0->Unk7F020E64(lbl_801970D8))
            m_pAnimD0->PlayAnimation(lbl_801970D8);
        ANTCharEntity *pChar = this;
        m_oComponents.GetMotor()->Unk18(TVector4::VEC_ZERO);
        m_iUnk3BC = -1;
        pChar->m_iUnk280 = 0;
        break;
    }
    case 0x66:
        if (!m_pAnimD0->Unk7F020E64(lbl_80196FEC))
            m_pAnimD0->PlayAnimation(lbl_80196FEC);
        break;
    case 0x4E:
        if (!m_pAnimD0->Unk7F020E64(lbl_80197278))
            m_pAnimD0->PlayAnimation(lbl_80197278);
        break;
    case 0x81:
    case 0x03:
    case 0x0B: {
        ANTCharEntity *pChar = this;
        if (!pChar->m_pAnimD0->Unk7F020E64(lbl_801971D8)) {
            pChar->m_pAnimD0->PlayAnimation(lbl_801971D8);
            Unk7F08462C(pChar->m_pAnimD0->Unk7F020F98(lbl_801971D8));
        }
        break;
    }
    default:
        AEnemy::Unk7F07C2F0(a_iUnk);
        break;
    }
}
void AFleabotBoss::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    if (Unk7F084624() == 2) {
        m_fUnk43C -= a_fDeltaTime;
        if (!(m_fUnk43C > 0.0f) && m_pAnimD0->Unk7F020E64(lbl_801970A0) == 0) {
            m_pAnimD0->PlayAnimation(lbl_801970A0);
            m_fUnk43C = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(2.0f, 6.0f);
        } else if (m_pAnimD0->Unk7F020E64(lbl_801970A0) == 0 && m_pAnimD0->Unk7F020E64(lbl_801970A8) == 0) {
            m_pAnimD0->PlayAnimation(lbl_801970A8);
        }
    }
    ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
}
void AFleabotBoss::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == lbl_801970D8) {
        m_iUnk418 = 0;
        if (m_iUnk410 == 6)
            m_iUnk430++;
        return;
    }
    if (pFrame->m_strName == lbl_801970E4) {
        Unk7F084810(0x61, -1.0f);
        return;
    }
    AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}
void AFleabotBoss::Unk7F101F50()
{
    if (m_pUnk510 != TNULL) {
        m_fUnk438 = 0.0f;
        m_pUnk510->Unk06();
        m_pUnk510 = TNULL;
    }
}
void AFleabotBoss::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (!(m_fUnk440 >= 0.0f)) {
        m_iUnk414 = 1;
        m_fUnk440 = 6.0f;
        m_fUnk44C = 0.0f;
    }
}

void AFleabotBoss::Unk7F084690()
{
    TUnk7F1E8F14 *pEffect = &m_oUnk530;
    TBOOL bActive = 1;
    if (pEffect->m_pParticle == 0)
        bActive = 0;
    if (bActive != 0)
        pEffect->Unk7F1E8FDC();
}

void AFleabotBoss::Unk7F0C07D8()
{
    TUnk80195AE0::ms_pSingleton->Unk7F0C4630(this);
}


void AFleabotBoss::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemyBoss::Unk7F0BCCC0(a_iUnk);
    if (a_iUnk != 0) {
        if (ANTWorldEntity::Unk7F0835F0(s_strFleaBotBoss.m_oString) == TNULL) {
            ANTWorldEntity *pEntity = this;
            ANTWorldEntity::ms_oNameMap.Insert(s_strFleaBotBoss.m_oString, pEntity);
        }
        Unk7F100590(2);
        AFleabotBossSchedule *pSchedule = ((ANTWorldEntity *)this)->FindComponent<AFleabotBossSchedule>();
        pSchedule->Unk7F1C1548(0x13);
        if (!m_oUnk530.HasParticle()) {
            AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                lbl_801971F8, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
            AParticle *pParticle = pSystem->GetEmitter(lbl_801971F8)->Unk7F233D80();
            if (pParticle != TNULL) {
                pParticle->m_fUnk5C = 5.0f;
                m_oUnk530.Unk7F1E8F50(pParticle);
            }
        }
    }
}

// The original emits these two virtual functions after the static
// initialiser, so they are defined inline here.
inline TINT AFleabotBoss::Unk145() { return 0x16; }
inline void AFleabotBoss::Unk7F07DD00(TINT /*a_iUnk*/, const TVector4 * /*a_pUnk*/)
{
    // The original calls slot 99 of the character part (AEnemyBoss's
    // Unk7F07E24C), after stepping over AEnemy's 0x10-byte first base.
    Unk7F07E24C();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AFleabotBoss_StrippedConstant()
{
    return -1.0f;
}
