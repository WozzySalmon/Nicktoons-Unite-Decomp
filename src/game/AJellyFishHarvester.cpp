// Unit 0x7F0E25F8-0x7F0E76A0 (was game/Unk7F0E25F8.cpp): AJellyFishHarvester
// (include/game/AJellyFishHarvester.h).
#include <new>
// These two headers emit the strings that follow "bad_alloc" in this unit's
// original .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMatrix44.h"
#include "toshi/TClass.h"
#include "game/AJellyFishHarvester.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AJellyFishHarvesterBehaviour.h"
#include "game/AJellyFishHarvesterSchedule.h"
#include "game/AAINavigator.h"
#include "game/AAISchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F068444.h"
#include "game/AMotorComponent.h"
#include "game/AAIPathFinder.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerInputComponent.h"
#include "game/APropBomb.h"
#include "game/APropInteractable.h"
#include "game/APropWaterCrater.h"
#include "game/ASoundManager.h"
#include "game/AStaticMotor.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195DB8.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk8019599C.h"
#include "game/AShield.h"

extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");

extern TPString8 lbl_801970B4 __asm__("lbl_801970B4");

extern TPString8 lbl_801970B8 __asm__("lbl_801970B8");

extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");

extern TPString8 lbl_801970BC __asm__("lbl_801970BC");

extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");

extern TPString8 lbl_8019728C __asm__("lbl_8019728C");

extern TPString8 lbl_80197290 __asm__("lbl_80197290");

extern TPString8 lbl_801972C4 __asm__("lbl_801972C4");

extern TPString8 lbl_80196F7C __asm__("lbl_80196F7C");

extern TPString8 lbl_80196F14 __asm__("lbl_80196F14");

extern TPString8 lbl_80196F18 __asm__("lbl_80196F18");

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");

extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern const TINT lbl_80197CFC __asm__("lbl_80197CFC");

extern void Unk7F05BF24(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("fn_7F05BF24");

// Builds a_pOut looking along a_pUp with a_pDir as its up (Unk7F055728.cpp).
void Unk7F05C418(TMatrix44 *a_pOut, const TVector4 *a_pUp, const TVector4 *a_pDir) __asm__("fn_7F05C418");

static const TFLOAT s_fUnk80067B08 = 60.0f;

static const TFLOAT s_fUnk80067B0C = 60.0f;

typedef char AssertBossSize[sizeof(AEnemyBoss) == 0x410 ? 1 : -1];

static TPString8Static s_strSoundImpact = "SoundImpact";


TClass AJellyFishHarvester::ms_oClass("AJellyFishHarvester", &AEnemyBoss::ms_oClass,
                                      AJellyFishHarvester::CreateTObject,
                                      AJellyFishHarvester::CreateTObjectInPlace,
                                      AJellyFishHarvester::InitialiseClass,
                                      AJellyFishHarvester::DeinitialiseClass, 0x10000,
                                      sizeof(AJellyFishHarvester), 16);

TClass *AJellyFishHarvester::GetClass() const { return &ms_oClass; }

TObject *AJellyFishHarvester::CreateTObject() { return new AJellyFishHarvester(); }

TObject *AJellyFishHarvester::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvester(); }

void AJellyFishHarvester::InitialiseClass() {}

void AJellyFishHarvester::DeinitialiseClass() {}

AJellyFishHarvester::AJellyFishHarvester()
    : AEnemyBoss(lbl_801970B4)
    , m_fUnk430(1.0f)
    , m_fUnk434(0.0f)
    , m_fUnk438(0.0f)
    , m_fUnk43C(0.0f)
    , m_fUnk440(11.0f)
    , m_fUnk444(10.0f)
    , m_fUnk448(0.0f)
    , m_vec480(&lbl_80197624, 4, 4)
    , m_pCrater(TNULL)
    , m_iUnk560(-1)
{
    Unk7F08461C(1);
    Unk7F079494();
    Unk7F079564();
    Unk7F082720();
    Unk7F07A5C4(0);
    ANTCharEntity::Unk7F082B04(TVector4(1.05f, 1.95f, 1.05f, 1.0f));
    FindComponent<AAIPathFinder>()->m_iUnk1C = 4;
    // The original stores 0x164 through its own pointer and only then, after
    // the motor lookup, takes the long-lived char-entity pointer (a copy of
    // it that GCC hoists ahead of the lookup's loop).
    {
        ANTCharEntity *pThis = this;
        pThis->m_iUnk164 = 7;
    }
    FindComponent<AMotorComponent>()->Unk13(TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C);
    ANTCharEntity *pChar = this;
    pChar->m_fUnk158 = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C;
    pChar->m_fUnk15C = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C;
    pChar->m_iUnk17C = TUnk80195B1C::ms_pUnk80195B1C->m_piUnk0[2];
    m_iUnk180 = pChar->m_iUnk17C;
    m_oUnk84.Set(2, TFALSE);
    if (m_iUnk410 != 0)
        Unk7F0E652C(0);
    m_pBottom = new AJellyFishHarvesterBottom();
    m_pBottom->m_pUnk150 = pChar;
    m_pModel550 = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("jfishharv2cannon_base", TNULL));
    m_pModel554 = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("jfishharv2cannon_barrel", TNULL));
    m_pModel558 = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("sbw_bigbubble", TNULL));
    m_iUnk414 = pChar->m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8("ch_gunlocator", TNULL));
    m_iUnk418 = m_pModel550->Unk7F05C1C0(TString8("ch_gunbaselocator", TNULL));
    m_iUnk420 = m_pModel554->Unk7F05C1C0(TString8("ch_gunbarrellocator", TNULL));
    m_iUnk424 = pChar->m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8("dummy01", TNULL));
    m_iUnk42C = m_pModel554->Unk7F05C1C0(TString8("ch_nozzle", TNULL));
    TMatrix44 oMatrix;
    m_pModel554->Unk7F05BDBC(oMatrix);
    oMatrix.RotateX(lbl_801984CC);
    m_pModel554->Unk7F05BBDC(oMatrix);
    oMatrix.RotateX(lbl_801984C8);
    m_pModel558->Unk7F05BBDC(oMatrix);
    m_vec460 = pChar->Unk7F084050();
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(pChar, 0.85f);
    m_pCrater = (APropWaterCrater *)ANTEntityManager::ms_pSingleton->Unk7F080774(&APropWaterCrater::ms_oClass);
    m_pCrater->Unk7F13C748(TVector4(m_vTranslation), TVector4(1.3f, 0.3f, 1.3f, 1.0f), "sb_creator",
                           TVector4(0.85f, 0.1f, 0.85f, 1.0f), "sb_watersprop", 3, 1, 2.0f, 0.0f, -0.375f);
    m_pCrater->Unk7F08461C(0);
    m_pBottom->Unk7F08461C(1);
    m_pModel550->Unk7F05C010(1);
    m_pModel554->Unk7F05C010(1);
    pChar->m_pAnimD0->GetModelRef()->Unk7F05D948(Unk7F0E5F74, this);
    Unk7F0C3B14(new TUnk7F01C4FC(pChar));
}

AJellyFishHarvester::~AJellyFishHarvester()
{
    Unk7F0E33C0(0);
    delete m_pBottom;
    if (m_pModel550) {
        AModelInstance *pModel = m_pModel550;
        m_pModel550 = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
    if (m_pModel554) {
        AModelInstance *pModel = m_pModel554;
        m_pModel554 = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
    if (m_pModel558) {
        AModelInstance *pModel = m_pModel558;
        m_pModel558 = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
}

void AJellyFishHarvester::Unk7F0E33C0(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iUnk560 == -1)
            m_iUnk560 = ASoundManager::ms_pSingleton->Unk7F03CE84(0x104, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iUnk560 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk560);
        m_iUnk560 = -1;
    }
}

void AJellyFishHarvester::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (static_cast<ANTCharEntity &>(*this).m_iUnkCC == 2)
        Unk7F0E33C0(0);
    else if (m_iUnk410 != 4)
        Unk7F0E33C0(1);
    if (Unk7F08466C())
        m_fUnk434 += a_fDeltaTime;
    if (m_iUnk410 == 4 || Unk7F084624() == 0x83) {
        Unk7F08461C(0);
        m_pModel554->Unk7F05C010(0);
        m_pModel550->Unk7F05C010(0);
        m_pBottom->Unk7F0E804C(0);
        m_pModel558->Unk7F05C010(0);
        return;
    }
    Unk7F0E486C(a_fDeltaTime);

    if (m_iUnk410 == 1) {
        m_fUnk430 = 0.0f;
        if (!(m_fUnk434 >= TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48)) {
            TFLOAT fScale = (TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48 - m_fUnk434) /
                            TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48;
            TVector4 vPos = m_vTranslation;
            m_pBottom->m_pAnimD0->GetModelRef()->m_vUnk20.Set(fScale, fScale, fScale, 1.0f);
            vPos.y += a_fDeltaTime / TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48 * 1.3f;
            Unk7F084118(vPos);
        } else {
            Unk7F0E652C(2);
        }
    } else if (m_iUnk410 == 3) {
        if (!(m_fUnk434 >= TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48)) {
            TFLOAT fScale = m_fUnk434 / TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48;
            TVector4 vPos = m_vTranslation;
            m_pBottom->m_pAnimD0->GetModelRef()->m_vUnk20.Set(fScale, fScale, fScale, 1.0f);
            if (!Unk7F084688()) {
                vPos.y -= a_fDeltaTime * 1.3f;
                Unk7F084118(vPos);
            }
            if (!(m_fUnk434 <= TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk40)) {
                TVector4 vDir = m_vec470;
                fScale = (m_fUnk434 - TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk40) /
                         (TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48 -
                          TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk40);
                vDir.RotateY(fScale * lbl_801984D0);
                Unk7F085164(vDir);
                m_fUnk430 = 1.0f;
            } else {
                m_fUnk430 = m_fUnk434 / TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk40;
            }
        } else {
            m_pBottom->m_pAnimD0->GetModelRef()->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
            if (!Unk7F084688())
                Unk7F0E652C(0);
        }
    } else if (m_iUnk410 == 2) {
        if (!(m_fUnk434 <= TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk44)) {
            Unk7F0E652C(3);
            Unk7F0E5554(1);
            m_vec470 = Unk7F084050();
        }
    }

    if (m_vec480.Size() > 0) {
        m_fUnk440 -= a_fDeltaTime;
        if (!(m_fUnk440 >= 0.0f) &&
            ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->m_iUnk120 != 3) {
            ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->Unk7F0E7DB8(3);
            FindComponent<AJellyFishHarvesterSchedule>()->Unk7F1C1548(0x43);
        }
    } else {
        m_fUnk440 = 11.0f;
    }

    if (m_iUnk410 == 0) {
        TFLOAT fDistSq = TVector4::DistanceSq(m_vTranslation, m_vec470);
        m_fUnk444 -= a_fDeltaTime;
        if (!(m_fUnk444 >= 0.0f)) {
            ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->Unk7F0E7DB8(3);
            FindComponent<AJellyFishHarvesterSchedule>()->Unk7F1C1548(0x43);
            m_fUnk444 = 10.0f;
        }
        if (!(fDistSq <= 0.01f)) {
            m_vec470 = m_vTranslation;
            m_fUnk444 = 10.0f;
        }
    }

    for (TINT i = 0; i < m_vec480.Size(); i++) {
        ANTCharEntity *pEntity = m_vec480.At(i);
        TVector4 vNozzle;
        TMatrix44 oMatrix;
        GetAnimatable()->GetModelRef()->Unk7F05C25C(m_iUnk424, oMatrix);
        vNozzle = oMatrix.GetTranslation();
        vNozzle.y -= 0.3f;
        m_afUnk498[i] += a_fDeltaTime;
        pEntity->m_pUnk20->m_iUnk38 = 0;
        pEntity->m_iUnk24 = 0;
        if (!(m_afUnk498[i] >= TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk34)) {
            TVector4 vPos;
            vPos = pEntity->m_vTranslation;
            pEntity->Unk7F084118(vPos + (vNozzle - vPos) * (m_afUnk498[i] / TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk34));
        } else {
            pEntity->Unk7F084118(vNozzle);
            pEntity->Unk7F08461C(0);
        }
        if (pEntity->Unk7F080388()) {
            if (pEntity->Unk7F0846BC() && pEntity->m_iUnk2B4) {
                reinterpret_cast<ANTWorldEntity *>(pEntity->m_pUnk2B8)->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
            } else if (pEntity->Unk7F0846AC()) {
                pEntity->FindComponent<APlayerInputComponent>()->SetUnk64(1);
            }
        } else {
            pEntity->FindComponent<AAISchedule>()->SetUnk10(0);
        }
        TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(pEntity, 0);
        pEntity->m_oComponents.m_pMotor->SetUnk10(0);
    }

    if (m_oUnk4B0.IsGrowing()) {
        TVector4 vSearch = GetTranslation() + Unk7F084050() * 2.0f;
        TUINT32 uiCount;
        AEntityHashResult *pResults =
            AEntityHash::ms_pSingleton->Unk7F075B94(&vSearch, &uiCount, 1.3f, TNULL, 0, 0x1F4, 0);
        for (TUINT32 j = 0; j < uiCount; j++) {
            if (pResults[j].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pResults[j].m_pEntity);
                // The original computes the TObject base (pChar + 0x18) for
                // the class tests before Unk7F0803B8 and keeps it in r30;
                // here it is computed after the branch (9 differ). A
                // `const TObject &` alias before the call matches, but the
                // review rejected it as a workaround.
                if (!pChar->Unk7F0803B8() &&
                    ((pChar->IsA(&APlayerEntity::ms_oClass) && pChar->m_iUnk2B4 == 0) ||
                     (pChar->IsA(&AEnemy::ms_oClass) && pChar->m_iUnk2B4 != 0))) {
                    TUnk7F074AB4 *pMotor = pChar->m_oComponents.m_pMotor;
                    if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->Unk15() &&
                        !Unk7F0E5EA0(pChar))
                        Unk7F0E5A24(pChar);
                }
            } else if (pResults[j].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
                pResults[j].m_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x52, &m_vTranslation);
            } else if (pResults[j].m_pEntity->IsA(&APropBomb::ms_oClass)) {
                APropBomb *pBomb = static_cast<APropBomb *>(pResults[j].m_pEntity);
                if (!pBomb->Unk7F127424())
                    pBomb->Unk7F1274CC();
            }
        }
    } else if (Unk7F084624() == 0x48) {
        if (!(m_fUnk43C <= TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk38)) {
            Unk7F0E5FD8();
            m_fUnk43C = m_fUnk438 = 0.0f;
        } else {
            m_fUnk43C += a_fDeltaTime;
        }
    }

    if (Unk7F084688() && Unk7F084624() != 0x83)
        FindComponent<AJellyFishHarvesterSchedule>()->Unk7F1C1548(0x10);
    if (!Unk7F084688()) {
        TMatrix44 oMatrix;
        TVector4 vPos;
        TVector4 vDir;
        vDir = Unk7F084050();
        vDir.w = 1.0f;
        GetAnimatable()->GetModelRef()->Unk7F05C25C(m_iUnk424, oMatrix);
        oMatrix.GetTranslation(vPos);
        m_oUnk4B0.Unk7F1E5BF8(a_fDeltaTime, &vPos, &vDir, GetTranslation() + Unk7F084050() * 2.0f);
    }
    if (m_iUnk560 != -1)
        ASoundManager::ms_pSingleton->Unk7F03D92C(m_iUnk560, m_vTranslation, 0.0f);
    AEnemyBoss::Unk7F082B5C(a_fDeltaTime);
}

void AJellyFishHarvester::Unk7F0E486C(TFLOAT a_fDeltaTime)
{
    TFLOAT fPeriod = Unk7F0C0840() != 0 ? TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk24
                                        : TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk20;
    m_pModel558->Unk7F05C010(1);
    if (m_oComponents.m_pBehaviour->Unk7F1B9338() != 0 && !(m_fUnk438 < 0.0f)) {
        TUnk80195B1C *pConfig = TUnk80195B1C::ms_pUnk80195B1C;
        TFLOAT fScale;
        if (!(m_fUnk438 >= fPeriod - pConfig->m_pUnkC->m_fUnk28)) {
            m_fUnk438 += a_fDeltaTime;
            fScale = m_fUnk438 / (fPeriod - pConfig->m_pUnkC->m_fUnk28);
        } else {
            fScale = 1.0f - (m_fUnk438 - fPeriod + pConfig->m_pUnkC->m_fUnk28) / pConfig->m_pUnkC->m_fUnk28;
            m_fUnk438 += a_fDeltaTime;
            if (!(fScale >= 0.0f))
                fScale = 0.0f;
            if (!(m_fUnk438 <= fPeriod)) {
                Unk7F0E5774();
                m_fUnk438 = 0.0f;
            }
        }
        m_fUnk448 = fScale * 0.19f + 0.01f;
        SetModelUnk20(m_pModel558, m_fUnk448);
    } else {
        m_fUnk448 = 0.001f;
        m_fUnk438 = 0.0f;
        SetModelUnk20(m_pModel558, 0.001f);
    }
}

TBOOL AJellyFishHarvester::Unk7F0E4A24()
{
    if (m_vec480.Size() > 0)
        return m_afUnk498[0] > TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk3C
            || m_fUnk440 < 0.0f || !(m_fUnk444 >= 0.0f);
    return TFALSE;
}

// Aims the water cannon (base, barrel and bubble models) at the target:
// blends the aiming animation by the target's side and angle, turns the aim
// direction (m_vec460) towards it by at most 0.15 a frame, leads it by its
// velocity, keeps the pitch under 45 degrees and places the bubble in front
// of the barrel.
void AJellyFishHarvester::Unk7F0E4AA8()
{
    const TFLOAT fHalf = 0.5f;
    if (m_pBottom == TNULL || m_pModel550 == TNULL || m_pModel554 == TNULL)
        return;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->Unk7F1B9338();
    if (pTarget == TNULL) {
        T2GenericDList::Node *pNode = ((AAIBehaviour *)m_oComponents.GetBehaviour())->Unk7F1B9280();
        if (pNode != TNULL)
            pTarget = (ANTWorldEntity *)static_cast<TUnk7F0AEBDCNode *>(pNode)->m_pUnk08;
    }
    TVector4 vDelta;
    TVector4 vTarget;
    TVector4 vFacing;
    TVector4 vCross;
    vFacing = Unk7F084050();
    vFacing.w = 1.0f;
    vFacing.NormaliseXZ();
    if (pTarget != TNULL) {
        pTarget->Unk7F0840F0(vTarget);
        vDelta = vTarget - (GetTranslation() + Unk7F084050());
        vDelta.NormaliseXZ();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDelta);
        vCross.CrossProduct(vDelta, vFacing);
        if (m_pAnimD0->Unk7F020E64(lbl_80196F7C) == 0)
            m_pAnimD0->PlayAnimation(lbl_80196F7C);
        TUnk7F02496C *pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(lbl_80196F7C);
        TFLOAT fBlend;
        if (!(vCross.y > 0.0f)) {
            if (!(fAngle >= lbl_801984CC))
                fBlend = fHalf - fAngle / lbl_801984C8;
            else
                fBlend = 0.0f;
        } else {
            if (!(fAngle >= lbl_801984CC))
                fBlend = fAngle / lbl_801984C8 + fHalf;
            else
                fBlend = 1.0f;
        }
        pRef->Unk7F024750(fBlend);
    } else {
        if (m_pAnimD0->Unk7F020E64(lbl_80196F7C) == 1)
            m_pAnimD0->m_oUnk18.FindAnimationRef(lbl_80196F7C)->Unk7F024750(0.5f);
        vTarget = TVector4::VEC_POSX;
        vDelta = TVector4::VEC_POSX;
    }
    TVector4 vPos;
    vPos = m_vTranslation;
    if (Unk7F0C0840() == 0) {
        m_pBottom->Unk7F084118(vPos);
        m_pBottom->Unk7F085164(vFacing);
    }
    TMatrix44 oMatrix;
    GetAnimatable()->GetModelRef()->Unk7F05C25C(m_iUnk414, oMatrix);
    oMatrix.GetTranslation(vPos);
    m_pModel550->Unk7F05BEC0(vPos);
    vPos.y -= 0.5f;
    // FRAMEGAP: the original's frame has a 64-byte slot here (0xC8-0x107, a
    // matrix's size) that no instruction touches. With an unused TMatrix44
    // here the whole function matches; it is not written (no padding
    // locals); see docs/prodg_notes.md "Frame gaps".
    TMatrix44 oBase;
    if (pTarget != TNULL) {
        vFacing = pTarget->m_vTranslation - m_vTranslation;
        vFacing.NormaliseXZ();
        if (!(m_vec460.GetAngleBetweenVector(vFacing) <= 0.15f)) {
            vCross.CrossProduct(vDelta, vFacing);
            vFacing = m_vec460;
            if (vCross.y <= 0.0f)
                vFacing.RotateY(0.15f);
            else
                vFacing.RotateY(-0.15f);
        }
        m_vec460 = vFacing;
        if (m_iUnk410 == 3) {
            TUnk7F0F5E48Object *pSettings = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC;
            if (!(m_fUnk434 <= pSettings->m_fUnk40))
                vFacing.RotateY((m_fUnk434 - pSettings->m_fUnk40) / (pSettings->m_fUnk48 - pSettings->m_fUnk40) *
                                lbl_801984D0);
        }
        vDelta = (vTarget + pTarget->Unk7F082C48()) * 0.5f - vPos;
        vFacing.y = vDelta.y;
        vFacing.Normalise();
        while (vFacing.y > lbl_801984CC * 0.5f) {
            vFacing.y = 0.75f;
            vFacing.Normalise();
        }
        Unk7F05C418(&oBase, &vFacing, &TVector4::VEC_NEGY);
        vFacing.NormaliseXZ();
        m_pModel550->Unk7F05BF78(vFacing);
        oBase.SetTranslation(vPos);
        oBase.RotateY(0.1f);
        oBase.RotateX(1.2f);
        m_pModel554->Unk7F05BBDC(oBase);
    } else {
        m_pModel554->Unk7F05BEC0(vPos);
    }
    TMatrix44 oBarrel;
    m_pModel554->Unk7F05C25C(m_iUnk42C, oBarrel);
    Unk7F05BF24(m_pModel554, vPos);
    oBarrel.GetTranslation(vFacing);
    vFacing -= vPos;
    vFacing.Normalise();
    vPos.y += m_fUnk448 * 1.2f;
    vPos.Add(vFacing * m_fUnk448 * -1.8f);
    m_pModel558->Unk7F05BEC0(vPos);
}

void AJellyFishHarvester::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    static const TFLOAT s_oUnk8006743C[4] = { 1.0f, 0.1f, 2.5f, 9.0f };
    a_rOut = *(const TVector4 *)s_oUnk8006743C;
}

void *AJellyFishHarvester::Unk7F079730()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    ANTEntityComponent *pBehaviour = (ANTEntityComponent *)AJellyFishHarvesterBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AJellyFishHarvester::Unk7F0797A4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    ANTEntityComponent *pSchedule = (ANTEntityComponent *)AJellyFishHarvesterSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void AJellyFishHarvester::Unk7F0E5554(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_oUnk4B0.m_iUnk00 == 0) {
            TMatrix44 oMatrix;
            TVector4 vPos;
            TVector4 vDir;
            vDir = Unk7F084050();
            vDir.NormaliseXZ();
            GetAnimatable()->GetModelRef()->Unk7F05C25C(m_iUnk424, oMatrix);
            oMatrix.GetTranslation(vPos);
            m_oUnk4B0.Unk7F1E59D8(&vPos, &vDir, GetTranslation() + Unk7F084050() * 2.0f);
        }
    } else {
        m_oUnk4B0.HideIfRunning();
    }
}

void AJellyFishHarvester::Unk7F0E5774()
{
    ANTWorldEntity *pTarget = static_cast<ANTWorldEntity *>(m_oComponents.m_pBehaviour->Unk7F1B9338());
    TMatrix44 oMatrix;
    m_pModel554->Unk7F05C25C(m_iUnk42C, oMatrix);
    TVector4 vShot;
    TVector4 vStart;
    oMatrix.GetTranslation(vStart);
    TVector4 vFacing;
    vFacing = Unk7F084050();
    vFacing.w = 1.0f;
    if (Unk7F084688() == 0) {
        vShot = (pTarget->GetTranslation() + pTarget->Unk7F082C48()) / 2.0f - vStart;
    } else {
        Unk7F05BF24(m_pModel554, vStart);
        oMatrix.GetTranslation(vShot);
        vShot -= vStart;
    }
    vShot.Normalise();
    vShot.Multiply(TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk2C);
    TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x15, vStart, vShot);
    ASoundManager::ms_pSingleton->Unk7F03CE84(0x105, vStart.AsVector3(), -1.0f);
}

void AJellyFishHarvester::Unk7F0E5A24(ANTCharEntity *a_pEntity)
{
    // a_pEntity itself goes to PushBack, so it lives in the stack and is
    // read again after every call.
    if (a_pEntity->IsA(&APlayerEntity::ms_oClass)) {
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(a_pEntity);
        if (pPlayer->Unk7F0A6F0C()) {
            pPlayer->Unk7F0A5660()->Unk7F1ECBF8();
            pPlayer->Unk7F0A5668(0);
            pPlayer->Unk7F084810(2, -1.0f);
        }
        if (pPlayer->m_iUnk340) {
            APropBomb *pBomb = pPlayer->m_pUnk320;
            pPlayer->Unk7F0A5498(0);
            pBomb->Unk7F084650(static_cast<TObject *>(this), 0x52, &m_vTranslation);
            if (pBomb->IsA(&APropBomb::ms_oClass) && !pBomb->Unk7F127424())
                pBomb->Unk7F1274CC();
            pPlayer->Unk7F084810(2, -1.0f);
        }
    }
    a_pEntity->m_pUnk20->m_iUnk38 = 0;
    a_pEntity->m_iUnk24 = 0;
    ANTWorldEntity *pController = TNULL;
    if (a_pEntity->Unk7F080388()) {
        if (a_pEntity->Unk7F0846BC() && a_pEntity->m_iUnk2B4) {
            pController = reinterpret_cast<ANTWorldEntity *>(a_pEntity->m_pUnk2B8);
            pController->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
        } else if (a_pEntity->Unk7F0846AC()) {
            pController = a_pEntity;
            static_cast<APlayerEntity *>(a_pEntity)->Unk7F0A3240();
            a_pEntity->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
        }
    } else {
        pController = a_pEntity;
        pController->FindComponent<AAISchedule>()->SetUnk10(0);
    }
    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(pController, 0);
    m_vec480.PushBack(a_pEntity);
    m_afUnk498[m_vec480.Size() - 1] = 0.0f;
}

TBOOL AJellyFishHarvester::Unk7F0E5EA0(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < m_vec480.Size(); i++)
        if (m_vec480.At(i) == a_pEntity)
            return TTRUE;
    return TFALSE;
}

void AJellyFishHarvester::Unk7F083C50()
{
    AEnemyBoss::Unk7F083C50();
    if (m_pModel550 != TNULL)
        m_pModel550->Unk7F05D8B4();
    if (m_pModel554 != TNULL)
        m_pModel554->Unk7F05D8B4();
    if (m_pModel558 != TNULL)
        m_pModel558->Unk7F05D8B4();
    m_oUnk4B0.Unk7F1E5CEC();
}

void AJellyFishHarvester::Unk7F0E5F74(void *a_pArg)
{
    ((AJellyFishHarvester *)a_pArg)->Unk7F0E4AA8();
}

void AJellyFishHarvester::Unk7F0E5F94()
{
    while (m_vec480.Size() > 0)
        Unk7F0E5FD8();
}

// Lets go of the last character held: puts it at the nozzle facing away
// from the harvester, gives back its collision, controls or schedule, knocks
// it back (0x52) and drops it from the held list.
void AJellyFishHarvester::Unk7F0E5FD8()
{
    if (m_vec480.Size() > 0) {
        ANTCharEntity *pEntity = m_vec480.Back();
        ANTWorldEntity *pController = TNULL;
        TVector4 vDir;
        TVector4 vNozzle;
        TMatrix44 oMatrix;
        GetAnimatable()->GetModelRef()->Unk7F05C25C(m_iUnk424, oMatrix);
        oMatrix.GetTranslation(vNozzle);
        vDir = Unk7F084050() * -1.0f;
        pEntity->Unk7F084118(vNozzle);
        pEntity->m_oComponents.m_pMotor->Unk37(0);
        pEntity->m_oComponents.m_pMotor->Unk25(vDir);
        pEntity->Unk7F085164(vDir);
        TVector4 vPos = m_vTranslation;
        pEntity->Unk7F08461C(1);
        pEntity->m_pUnk20->m_iUnk38 = lbl_80197CFC;
        pEntity->m_iUnk24 = lbl_80197CFC | 0x108;
        pEntity->m_oComponents.m_pMotor->SetUnk10(1);
        if (pEntity->Unk7F080388()) {
            if (pEntity->Unk7F0846BC() && pEntity->m_iUnk2B4) {
                pController = reinterpret_cast<ANTWorldEntity *>(pEntity->m_pUnk2B8);
                pController->FindComponent<APlayerInputComponent>()->m_iUnk64 = 0;
            } else if (pEntity->Unk7F0846AC()) {
                pController = pEntity;
                pController->FindComponent<APlayerInputComponent>()->m_iUnk64 = 0;
            }
        } else {
            pController = pEntity;
            pController->FindComponent<AAISchedule>()->SetUnk10(1);
        }
        pEntity->Unk7F084650(static_cast<TObject *>(this), 0x52, &vPos);
        TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(pController, 1);
        m_vec480.PopBack();
        m_afUnk498[m_vec480.Size()] = 0.0f;
    }
}

void AJellyFishHarvester::Unk7F0E652C(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 1:
        Unk7F0E5F94();
        break;
    case 0:
        m_vec470 = m_vTranslation;
        break;
    case 2:
    case 3:
    case 4:
        break;
    default:
        return;
    }
    m_iUnk410 = a_iUnk;
    m_fUnk434 = 0.0f;
}

void AJellyFishHarvester::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (Unk7F08466C() == 0 && (TUINT)(a_iUnk - 4) <= 1) {
        Unk7F0E652C(1);
        if (FindComponent<AAISchedule>()->Unk7F1C168C(4))
            FindComponent<AAISchedule>()->Unk7F1C1548(4);
        Unk7F0E5554(0);
        return;
    }
    if (Unk7F084624() != 0x83 && Unk7F084688() == 0 && Unk7F084674() != 0)
        AEnemyBoss::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

void AJellyFishHarvester::Unk7F0BE1E4(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    if (Unk7F084674() != 0)
        static_cast<ANTCharEntity &>(*this).ANTCharEntity::Unk7F07DA44(a_iUnk);
}

void AJellyFishHarvester::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    const TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    AAnimationBreakpoint *pBreakpoint = (AAnimationBreakpoint *)a_pUnk;
    if (pBreakpoint->GetClass() == pClass
        && ((AAnimationBreakpointFrame *)pBreakpoint)->m_strName.GetPtr() == s_strSoundImpact.m_oString.GetPtr())
        Unk7F0BDF20(0x103);
}

void AJellyFishHarvester::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    if (((AAnimationBreakpointFrame *)a_pUnk)->m_strName.GetPtr() == lbl_801970B8.GetPtr())
        Unk7F0E5554(0);
    AEnemyBoss::Unk7F07BB8C(a_pBreakpoint, a_pUnk);
}

void AJellyFishHarvester::Unk7F07C2F0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x47: {
        TVector4 v;
        TVector4 vTarget;
        TVector4 vFacing;
        TVector4 vSide;
        m_oComponents.GetBehaviour()->Unk7F1B7F84(&vTarget);
        v = vTarget - GetTranslation();
        v = ((AJellyFishHarvesterBehaviour *)m_oComponents.GetBehaviour())->Unk7F0E7C08();
        v -= GetTranslation();
        v.NormaliseXZ();
        vFacing = Unk7F084050();
        vFacing.NormaliseXZ();
        vFacing.GetAngleBetweenVector(v);
        v.NormaliseXZ();
        vSide.CrossProduct(v, vFacing);
        if (!(vSide.y < 0.0f)) {
            if (m_pAnimD0->Unk7F020E64(lbl_80197290) == 0)
                m_pAnimD0->PlayAnimation(lbl_80197290);
            if (m_pBottom->m_pAnimD0->Unk7F020E64(lbl_80197290) == 0)
                m_pBottom->m_pAnimD0->PlayAnimation(lbl_80197290);
        } else {
            if (m_pAnimD0->Unk7F020E64(lbl_8019728C) == 0)
                m_pAnimD0->PlayAnimation(lbl_8019728C);
            if (m_pBottom->m_pAnimD0->Unk7F020E64(lbl_8019728C) == 0)
                m_pBottom->m_pAnimD0->PlayAnimation(lbl_8019728C);
        }
        m_oComponents.m_pMotor->Unk25(v);
        return;
    }
    case 0x48:
        if (m_pAnimD0->Unk7F020E64(lbl_801970B8) == 0)
            m_pAnimD0->PlayAnimation(lbl_801970B8);
        m_oComponents.m_pNavigator->Unk7F1BCC7C(1);
        m_oUnk4B0.Unk7F1E5B74();
        return;
    case 0x81:
    case 0x3:
    case 0xB:
        if (m_pAnimD0->Unk7F020E64(lbl_801971D8) == 0) {
            m_pAnimD0->PlayAnimation(lbl_801971D8);
            ANTCharEntity *pChar = this;
            Unk7F08462C(pChar->m_pAnimD0->Unk7F020F98(lbl_801971D8));
        }
        return;
    default:
        AEnemy::Unk7F07C2F0(a_iUnk);
        break;
    }
}

void AJellyFishHarvester::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    if (Unk7F084624() == 0x46) {
        if (m_pAnimD0->Unk7F020E64(lbl_801970BC) == 0)
            m_pAnimD0->PlayAnimation(lbl_801970BC);
        if (m_pBottom->m_pAnimD0->Unk7F020E64(lbl_801972C4) == 0)
            m_pBottom->m_pAnimD0->PlayAnimation(lbl_801972C4);
        Unk7F0E5554(1);
        AJellyFishHarvesterBehaviour *pBehaviour = (AJellyFishHarvesterBehaviour *)m_oComponents.GetBehaviour();
        if (!(TVector4::DistanceXZ(m_vTranslation, pBehaviour->Unk7F0E7C08()) <= 1.5f)) {
            TFLOAT fStep = 1.3f;
            m_oComponents.GetNavigator()->Unk7F1BD1FC(m_vTranslation + Unk7F084050() * fStep, 0, 0.01f, 0);
        }
    } else if (m_pBottom->m_pAnimD0->Unk7F020E64(lbl_801970A8) == 0) {
        m_pBottom->m_pAnimD0->PlayAnimation(lbl_801970A8);
    }
    ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
}

void AJellyFishHarvester::Unk7F084690()
{
    TUnk80195DB8::GetSingleton()->Unk7F1FF90C(Unk7F0847A8(), lbl_80196F18, lbl_80196F14,
                                               TString8("fx_ddaytrooperexplosion"),
                                               TString8("fx_ddaytrooperexplosionadd"), 0,
                                               TVector4(0.99215698f, 0.55686003f, 0.29803899f, 1.0f), 1, 0.75f);
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    m_pUnk20->m_iUnk38 = 0;
    pChar->m_iUnk24 = 0;
    m_pBottom->m_pAnimD0->GetModelRef()->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
    Unk7F08461C(0);
    m_pModel554->Unk7F05C010(0);
    m_pModel550->Unk7F05C010(0);
    m_pBottom->Unk7F0E804C(0);
    m_pModel558->Unk7F05C010(0);
    Unk7F0E652C(4);
    TVector4 vPosition = GetTranslation();
    vPosition.y -= 1.2f;
    m_pCrater->Unk7F084118(vPosition);
    m_pCrater->Unk7F08461C(1);
    m_pUnk404->Unk7F0181B0(0);
    Unk7F0E5F94();
    Unk7F0E33C0(0);
}

void AJellyFishHarvester::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemyBoss::Unk7F0BCCC0(a_iUnk);
    FindComponent<AJellyFishHarvesterSchedule>()->Unk7F1C1548(1);
    m_pBottom->Unk7F08461C(a_iUnk);
    m_pModel550->Unk7F05C010(a_iUnk);
    m_pModel554->Unk7F05C010(a_iUnk);
    m_vec460 = Unk7F084050();
    m_pModel550->Unk7F05BF78(Unk7F084050());
    m_pModel554->Unk7F05BF78(Unk7F084050());
    // Each branch works on the ANTCharEntity base through its own pointer
    // (the original keeps a second copy of this + 0x10 for the first one).
    if (a_iUnk == 1) {
        Unk7F0E33C0(1);
        SetModelUnk20(m_pBottom->m_pAnimD0->GetModelRef(), 1.0f);
        ANTCharEntity *pChar = this;
        m_pUnk20->m_iUnk38 = 5;
        pChar->m_iUnk24 = 0x40;
        if (m_iUnk410 != 0)
            Unk7F0E652C(0);
        m_fUnk430 = 1.0f;
        m_fUnk444 = 10.0f;
        m_fUnk440 = 11.0f;
        m_vec460 = pChar->Unk7F084050();
    } else {
        Unk7F0E33C0(0);
        ANTCharEntity *pChar = this;
        m_pUnk20->m_iUnk38 = 0x40;
        pChar->m_iUnk24 = 0x40;
        Unk7F0E5F94();
        if (m_iUnk410 != 4)
            Unk7F0E652C(4);
    }
}

TBOOL AJellyFishHarvester::Unk7F0C0800()
{
    TBOOL bFlag = 1;
    if ((m_oUnk300.m_Values[0] & 1) == 0)
        bFlag = 0;
    if (bFlag == 1 && m_iUnk410 != 4)
        return TTRUE;
    return TFALSE;
}

// Stand-in for a stripped function whose two constants (-1.0f, 0.0f) sit
// between Unk7F0BCCC0's constants and the vtable.
static TSTRIPPED void AJellyFishHarvester_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; a_pOut[1] = 0.0f; }

inline void AJellyFishHarvester::Unk7F07A364(TFLOAT a_fDeltaTime) {}

inline TINT AJellyFishHarvester::Unk145() { return 0xC; }

inline TFLOAT AJellyFishHarvester::Unk7F0C3D00() { return m_fUnk430; }

inline TFLOAT AJellyFishHarvester::Unk7F07FAA4() { return s_fUnk80067B08; }

inline TFLOAT AJellyFishHarvester::Unk7F07FAB0() { return s_fUnk80067B0C; }

inline TINT AJellyFishHarvester::Unk7F084664() { return 1; }

inline bool AJellyFishHarvester::Unk7F08466C() { return m_iUnk410 != 0; }

inline TINT AJellyFishHarvester::Unk7F084674() { return m_iUnk410 == 2; }

inline TINT AJellyFishHarvester::Unk7F0C0840() { return Unk7F084674(); }

inline TINT AJellyFishHarvester::Unk7F08470C() { return 0; }

inline void AJellyFishHarvester::Unk7F07DD00(TINT /*a_iUnk*/, const TVector4 * /*a_pUnk*/) { Unk7F07E24C(); }
