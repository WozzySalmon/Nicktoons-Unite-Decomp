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

static const TFLOAT s_fUnk80067B08 = 60.0f;
static const TFLOAT s_fUnk80067B0C = 60.0f;

typedef char AssertBossSize[sizeof(AEnemyBoss) == 0x410 ? 1 : -1];

static TPString8Static s_strSoundImpact = "SoundImpact";

TClass *AJellyFishHarvester::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvester::CreateTObject() { return new AJellyFishHarvester(); }
TObject *AJellyFishHarvester::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvester(); }
void AJellyFishHarvester::InitialiseClass() {}
void AJellyFishHarvester::DeinitialiseClass() {}

AJellyFishHarvester::AJellyFishHarvester()
    : AEnemyBoss(lbl_801970B4), m_vec480(&lbl_80197624, 4, 4)
{
    m_fUnk430 = 1.0f;
    m_fUnk434 = 0.0f;
    m_fUnk440 = 11.0f;
    m_fUnk444 = 10.0f;
    m_fUnk448 = 0.0f;
    m_fUnk438 = 0.0f;
    m_fUnk43C = 0.0f;
    m_iUnk560 = -1;
    m_pCrater = TNULL;
    Unk7F08461C(1);
    Unk7F079494();
    Unk7F079564();
    Unk7F082720();
    Unk7F07A5C4(0);
    TVector4 vColour(1.05f, 1.95f, 1.05f, 1.0f);
    Unk7F082B04(vColour);
    AAIPathFinder *pFinder = FindComponent<AAIPathFinder>();
    if (pFinder != TNULL)
        pFinder->m_iUnk1C = 4;
    m_iUnk164 = 7;
    AMotorComponent *pMotor = FindComponent<AMotorComponent>();
    if (pMotor != TNULL) {
        pMotor->Unk18(TVector4(TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C,
                               TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C,
                               TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C, 1.0f));
        m_fUnk158 = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C;
        m_fUnk15C = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk4C;
        m_iUnk17C = (TINT)TUnk80195B1C::ms_pUnk80195B1C->m_pUnk4->m_fUnk8;
        m_iUnk190 = m_iUnk17C;
        m_uiUnk94 &= ~4;
    }
    if (m_iUnk410 != 0)
        Unk7F0E652C(0);
    m_pBottom = new AJellyFishHarvesterBottom();
    m_pBottom->m_pUnk150 = static_cast<ANTWorldEntity *>(static_cast<ANTCharEntity *>(this));
    {
        TString8 sName("jfishharv2cannon_base", TNULL);
        m_pModel550 = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(sName);
    }
    {
        TString8 sName("jfishharv2cannon_barrel", TNULL);
        m_pModel554 = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(sName);
    }
    {
        TString8 sName("sbw_bigbubble", TNULL);
        m_pModel558 = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(sName);
    }
    {
        TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
        TString8 sName("ch_gunlocator", TNULL);
        m_iUnk414 = oAnim->Unk7F05C1C0(sName);
    }
    {
        TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
        TString8 sName("ch_gunbaselocator", TNULL);
        m_iUnk418 = m_pModel550->Unk7F05C1C0(sName);
    }
    {
        TString8 sName("ch_gunbarrellocator", TNULL);
        m_iUnk420 = m_pModel554->Unk7F05C1C0(sName);
    }
    {
        TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
        TString8 sName("dummy01", TNULL);
        m_iUnk424 = oAnim->Unk7F05C1C0(sName);
    }
    {
        TString8 sName("ch_nozzle", TNULL);
        m_iUnk42C = m_pModel554->Unk7F05C1C0(sName);
    }
    TMatrix44 oMatrix;
    m_pModel550->Unk7F05BDBC(oMatrix);
    oMatrix.RotateX(lbl_801984CC);
    m_pModel550->Unk7F05BBDC(oMatrix);
    oMatrix.RotateX(lbl_801984C8);
    m_pModel554->Unk7F05BBDC(oMatrix);
    m_vec460 = Unk7F084050();
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);
    m_pCrater = (APropWaterCrater *)ANTEntityManager::ms_pSingleton->Unk7F080774(&APropWaterCrater::ms_oClass);
    TVector4 v1(m_vTranslation.x, m_vTranslation.y, m_vTranslation.z, m_vTranslation.w);
    TVector4 v2(1.3f, 0.3f, 1.3f, 1.0f);
    TVector4 v3(0.85f, 0.1f, 0.85f, 1.0f);
    m_pCrater->Unk7F13C748(v1, v2, "sb_creator", v3, "sb_watersprop", 3, 1, 2.0f, 0.0f, -0.375f);
    m_pCrater->Unk7F08461C(0);
    m_pBottom->Unk7F08461C(1);
    m_pModel550->Unk7F05C010(1);
    m_pModel554->Unk7F05C010(1);
    {
        TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
        oAnim->Unk7F05D948(Unk7F0E5F74, this);
    }
    Unk7F0C3B14(new TUnk7F01C4FC(this));
}

AJellyFishHarvester::~AJellyFishHarvester()
{
    Unk7F0E33C0(0);
    delete m_pBottom;
    m_vec480.Clear();
    if (m_vec480.m_pAllocator != TNULL)
        m_vec480.Reallocate(0, 4);
    else
        m_vec480.m_poElements = TNULL;
}

void AJellyFishHarvester::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (static_cast<ANTCharEntity &>(*this).m_iUnkCC == 2)
        Unk7F0E33C0(0);
    else if (m_iUnk410 != 4)
        Unk7F0E33C0(1);
    if (Unk7F08466C() != 0)
        m_fUnk434 += a_fDeltaTime;
    if (m_iUnk410 == 4 || Unk7F084624() == 0x83) {
        m_pUnk404->Unk7F0181B0(0);
        m_pModel554->Unk7F05C010(0);
        m_pModel550->Unk7F05C010(0);
        m_pBottom->Unk7F0E804C(0);
        m_pModel558->Unk7F05C010(0);
        return;
    }
    Unk7F0E486C(a_fDeltaTime);
    TUnk7F0F5E48Object *pTuning = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC;
    switch (m_iUnk410) {
    case 1: {
        m_fUnk430 = 0.0f;
        if (m_fUnk434 < pTuning->m_fUnk48) {
            TRef<AModelInstance> oAnim = m_pBottom->m_pAnimD0->GetModelRef();
            TFLOAT fProgress = (pTuning->m_fUnk48 - m_fUnk434) / pTuning->m_fUnk48;
            oAnim->m_vUnk20 = TVector4(fProgress, fProgress, fProgress, 1.0f);
            TVector4 v = m_vTranslation;
            v.y += (a_fDeltaTime / pTuning->m_fUnk48) * 1.3f;
            Unk7F084118(v);
        } else {
            Unk7F0E652C(2);
        }
        break;
    }
    case 2: {
        Unk7F0E652C(3);
        Unk7F0E5554(1);
        m_vec470 = Unk7F084050();
        break;
    }
    case 3: {
        TRef<AModelInstance> oAnim = m_pBottom->m_pAnimD0->GetModelRef();
        if (Unk7F084688() == 0) {
            oAnim->m_vUnk20 = TVector4(pTuning->m_fUnk48 - m_fUnk434, pTuning->m_fUnk48 - m_fUnk434,
                                        pTuning->m_fUnk48 - m_fUnk434, 1.0f);
        } else {
            oAnim->m_vUnk20 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
        }
        if (Unk7F084688() == 0) {
            TVector4 vRot = m_vec470;
            vRot.y -= pTuning->m_fUnk40;
            vRot.RotateY(((m_fUnk434 - pTuning->m_fUnk40) / (pTuning->m_fUnk48 - pTuning->m_fUnk40)) * lbl_801984D0);
            m_pBottom->Unk7F084118(vRot);
        } else {
            m_fUnk430 = m_fUnk434 / pTuning->m_fUnk40;
        }
        break;
    }
    }
    if (m_vec480.Size() > 0) {
        m_fUnk440 -= a_fDeltaTime;
        if (m_fUnk440 > 0.0f && ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->m_iUnk120 != 3) {
            ((AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour)->Unk7F0E7DB8(3);
            AJellyFishHarvesterSchedule *pSchedule = FindComponent<AJellyFishHarvesterSchedule>();
            if (pSchedule != TNULL)
                pSchedule->Unk7F1C1548(0x43);
        }
    } else {
        m_fUnk440 = 11.0f;
    }
    if (m_iUnk410 == 0) {
        TFLOAT fDist = TVector4::DistanceSq(m_vTranslation, m_vec470);
        m_fUnk444 -= a_fDeltaTime;
        AJellyFishHarvesterSchedule *pSchedule = FindComponent<AJellyFishHarvesterSchedule>();
        if (pSchedule != TNULL)
            pSchedule->Unk7F1C1548(0x10);
        if (fDist <= 10.0f)
            m_vec470 = m_vTranslation;
    }
    for (TINT i = 0; i < m_vec480.Size(); i++) {
        ANTWorldEntity *pEntity = m_vec480[i];
        TMatrix44 oMatrix;
        TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
        oAnim->Unk7F05C25C(m_iUnk424, oMatrix);
        m_afUnk498[i] += a_fDeltaTime;
        pEntity->Unk7F084118(m_vTranslation);
        TVector4 vTarget = pEntity->m_vTranslation;
        TVector4 vGoal = m_vec470;
        TVector4 vDir = vGoal - vTarget;
        vDir.Multiply(m_afUnk498[i] / pTuning->m_fUnk34);
        TVector4 vNew = vTarget + vDir;
        pEntity->Unk7F08461C(1);
        pEntity->Unk7F084118(vNew);
        if (pEntity->Unk7F0846BC() != 0) {
            APlayerInputComponent *pInput = pEntity->FindComponent<APlayerInputComponent>();
            if (pInput != TNULL)
                pInput->m_iUnk64 = 1;
        } else {
            AAISchedule *pSchedule = pEntity->FindComponent<AAISchedule>();
            if (pSchedule != TNULL)
                pSchedule->SetUnk10(0);
        }
        TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(pEntity, 0);
    }
    if (Unk7F0E4A24() != 0) {
        TVector4 vDir = Unk7F084050();
        TVector4 vScaled;
        vScaled.Multiply(vDir, 2.0f);
        TVector4 vSearch = m_vTranslation + vScaled;
        TUINT32 uiCount = 0;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
            &vSearch, &uiCount, TNULL, 0, 0x1F4, 0, 1.3f);
        for (TUINT32 j = 0; j < uiCount; j++) {
            ANTWorldEntity *pEntity = pResults[j].m_pEntity;
            TObject *pObject = static_cast<TObject *>(pEntity);
            if (pObject->GetClass()->IsA(&ANTCharEntity::ms_oClass) != 0) {
                if (pEntity->Unk7F0846BC() == 0) {
                    TBOOL bPlayer = pObject->GetClass()->IsA(&APlayerEntity::ms_oClass) != 0;
                    if ((bPlayer && ((ANTCharEntity *)pEntity)->m_iUnk2B4 == 0) || (!bPlayer && ((ANTCharEntity *)pEntity)->m_iUnk2B4 != 0)) {
                        AAINavigator *pNav = pEntity->FindComponent<AAINavigator>();
                        if (pNav != TNULL && !Unk7F0E5EA0(pEntity))
                            Unk7F0E5A24(pEntity);
                    }
                }
            } else if (pObject->GetClass()->IsA(&APropInteractable::ms_oClass) != 0) {
                pEntity->Unk7F084650(static_cast<TObject *>(this), 0x52, &m_vTranslation);
            } else if (pObject->GetClass()->IsA(&APropBomb::ms_oClass) != 0) {
                APropBomb *pBomb = static_cast<APropBomb *>(pEntity);
                if (!pBomb->Unk7F127424())
                    pBomb->Unk7F1274CC();
            }
        }
    } else if (Unk7F084624() == 0x48) {
        Unk7F0E5FD8();
        m_fUnk43C = 0.0f;
        m_fUnk438 = 0.0f;
    }
    if (Unk7F084688() != 0 && Unk7F084624() != 0x83) {
        AJellyFishHarvesterSchedule *pSchedule = FindComponent<AJellyFishHarvesterSchedule>();
        if (pSchedule != TNULL)
            pSchedule->Unk7F1C1548(0x10);
    }
    if (Unk7F084688() == 0) {
        TVector4 vGoal = m_vec470;
        TMatrix44 oMatrix;
        TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
        oAnim->Unk7F05C25C(m_iUnk424, oMatrix);
        vGoal.Multiply(vGoal, 2.0f);
        TVector4 vPos = m_vTranslation + vGoal;
        m_oUnk4B0.Unk7F1E5BF8(a_fDeltaTime, &m_vec460, &m_vec470, vPos);
    }
    if (m_iUnk560 != -1)
        ASoundManager::ms_pSingleton->Unk7F03D92C(m_iUnk560, m_vTranslation, 0.0f);
    AEnemyBoss::Unk7F082B5C(a_fDeltaTime);
}

void AJellyFishHarvester::Unk7F0E4AA8()
{
    if (m_pModel550 == TNULL || m_pModel554 == TNULL || m_pModel558 == TNULL)
        return;
    APlayerBehaviour *pBehaviour = m_oComponents.m_pBehaviour;
    void *pTarget = pBehaviour->Unk7F1B9338();
    if (pTarget == TNULL) {
        AAIBehaviour *pAI = (AAIBehaviour *)pBehaviour;
        T2GenericDList::Node *pNode = pAI->Unk7F1B9280();
        if (pNode != TNULL) {
            TUnk7F0AEBDCNode *pTargetNode = static_cast<TUnk7F0AEBDCNode *>(pNode);
            pTarget = pTargetNode->m_pUnk08;
        }
    }
    TVector4 vFacing = Unk7F084050();
    vFacing.NormaliseXZ();
    if (Unk7F084688() == 0) {
        if (pTarget != TNULL) {
            TVector4 vTarget;
            static_cast<ANTWorldEntity *>(pTarget)->Unk7F0840F0(vTarget);
            TVector4 vDelta = vTarget - m_vTranslation;
            vDelta.NormaliseXZ();
            TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDelta);
            TVector4 vCross;
            vCross.CrossProduct(vDelta, vFacing);
            if (m_pAnimD0->Unk7F020E64(lbl_80196F7C) == 0)
                m_pAnimD0->PlayAnimation(lbl_80196F7C);
            if (vCross.w > 0.0f) {
                m_pAnimD0->Unk7F021050(lbl_80196F7C, 0.5f - (fAngle / 3.1415927f));
            } else {
                m_pAnimD0->Unk7F021050(lbl_80196F7C, 0.5f + (fAngle / 3.1415927f));
            }
        } else if (m_pAnimD0->Unk7F020E64(lbl_80196F7C) != 0) {
            m_pAnimD0->Unk7F021050(lbl_80196F7C, 0.5f);
        }
    }
    m_pBottom->Unk7F084118(m_vTranslation);
    TMatrix44 oMatrix;
    m_pModel554->Unk7F05BDBC(oMatrix);
    oMatrix.RotateX(lbl_801984CC);
    m_pModel554->Unk7F05BBDC(oMatrix);
    if (pTarget != TNULL) {
        TVector4 vTarget;
        static_cast<ANTWorldEntity *>(pTarget)->Unk7F0840F0(vTarget);
        TVector4 vDelta = vTarget - m_vTranslation;
        vDelta.NormaliseXZ();
        m_pBottom->Unk7F08461C(1);
        if (m_iUnk410 == 3) {
            vDelta.RotateY(((m_fUnk434 - lbl_801984CC) /
                            (TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk48 - lbl_801984CC)) * lbl_801984D0);
        }
        m_pBottom->Unk7F084118(m_vTranslation);
    } else {
        m_pBottom->Unk7F08461C(0);
    }
    TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
    oAnim->Unk7F05C25C(m_iUnk414, oMatrix);
    m_pModel558->Unk7F05BF78(vFacing);
    m_pModel558->Unk7F05BDBC(oMatrix);
    oMatrix.RotateY(0.1f);
    oMatrix.RotateX(1.2f);
    m_pModel554->Unk7F05BBDC(oMatrix);
    TVector4 vTip;
    Unk7F05BF24(m_pModel554, vTip);
    TVector4 vScale;
    vScale.Multiply(vFacing, -1.8f);
    TVector4 vEnd = vTip + vScale;
    m_pModel558->Unk7F05BEC0(vEnd);
}

void AJellyFishHarvester::Unk7F0E5A24(ANTWorldEntity *a_pEntity)
{
    if (a_pEntity == TNULL)
        return;
    TObject *pObject = static_cast<TObject *>(a_pEntity);
    if (pObject->GetClass()->IsA(&APlayerEntity::ms_oClass) != 0) {
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(a_pEntity);
        if (pPlayer->Unk7F0A6F0C() != 0) {
            AShield *pShield = pPlayer->Unk7F0A5660();
            pShield->Unk7F084650(pObject, 0x52, &m_vTranslation);
            pPlayer->Unk7F0A5668(0);
            pPlayer->Unk7F08461C(2);
        }
        if (pPlayer->m_iUnk340 != 0) {
            APropBomb *pBomb = pPlayer->m_pUnk320;
            pPlayer->Unk7F0A5498(0);
            pBomb->Unk7F084650(pObject, 0x52, &m_vTranslation);
            if (!pBomb->Unk7F127424())
                pBomb->Unk7F1274CC();
            pPlayer->Unk7F08461C(2);
        }
    }
    a_pEntity->m_pUnk20->m_iUnk38 = 0;
    a_pEntity->m_iUnk24 = 0;
    ANTWorldEntity *pInputOwner = a_pEntity;
    if (a_pEntity->Unk7F0846BC() != 0) {
        if (((ANTCharEntity *)a_pEntity)->m_iUnk2B4 != 0)
            pInputOwner = static_cast<ANTWorldEntity *>(((ANTCharEntity *)a_pEntity)->m_pUnk2B8);
        APlayerInputComponent *pInput = pInputOwner->FindComponent<APlayerInputComponent>();
        if (pInput != TNULL)
            pInput->m_iUnk64 = 1;
    } else {
        AAISchedule *pSchedule = a_pEntity->FindComponent<AAISchedule>();
        if (pSchedule != TNULL)
            pSchedule->SetUnk10(0);
    }
    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(pInputOwner, 0);
    if (!Unk7F0E5EA0(a_pEntity)) {
        m_vec480.PushBack(a_pEntity);
        m_afUnk498[m_vec480.Size() - 1] = 0.0f;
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

void AJellyFishHarvester::Unk7F0E486C(TFLOAT a_fDeltaTime)
{
    TFLOAT f20 = Unk7F0C0840() != 0 ? TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk24
                                     : TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk20;
    m_pModel558->Unk7F05C010(1);
    if (m_oComponents.m_pBehaviour->Unk7F1B9338() == 0 || m_fUnk438 < 0.0f) {
        m_fUnk448 = 0.001f;
        m_fUnk438 = 0.0f;
        m_pModel558->m_vUnk20.x = 0.001f;
        m_pModel558->m_vUnk20.y = 0.001f;
        m_pModel558->m_vUnk20.z = 0.001f;
        m_pModel558->m_vUnk20.w = 1.0f;
        return;
    }
    TFLOAT f12 = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk28;
    TFLOAT f11 = m_fUnk438;
    TFLOAT f31;
    if (!(f11 < f20 - f12)) {
        f31 = 1.0f - ((f11 - f20 + f12) / f12);
        m_fUnk438 += a_fDeltaTime;
        if (f31 <= 0.0f)
            f31 = 0.0f;
        if (m_fUnk438 >= f20) {
            Unk7F0E5774();
            m_fUnk438 = 0.0f;
        }
    } else {
        f31 = f11 / (f20 - f12);
        m_fUnk438 += a_fDeltaTime;
    }
    m_fUnk448 = f31 * 0.19f + 0.01f;
    m_pModel558->m_vUnk20.x = m_fUnk448;
    m_pModel558->m_vUnk20.y = m_fUnk448;
    m_pModel558->m_vUnk20.z = m_fUnk448;
    m_pModel558->m_vUnk20.w = 1.0f;
}

TBOOL AJellyFishHarvester::Unk7F0E4A24()
{
    if (m_vec480.Size() > 0)
        return m_afUnk498[0] > TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk3C
            || m_fUnk440 < 0.0f || !(m_fUnk444 >= 0.0f);
    return TFALSE;
}

ANTWorldEntity *AJellyFishHarvester::Unk7F0E748C(T2DynamicVector<ANTWorldEntity *> *a_pVec)
{
    ANTWorldEntity **ppElements = (ANTWorldEntity **)a_pVec->m_poElements;
    return (ANTWorldEntity *)&ppElements[a_pVec->m_iNumElements - 1];
}

void AJellyFishHarvester::Unk7F0E74A4(T2DynamicVector<ANTWorldEntity *> *a_pVec)
{
    a_pVec->m_iNumElements--;
}

static const TFLOAT s_oUnk8006743C[4] = { 1.0f, 0.1f, 2.5f, 9.0f };

void AJellyFishHarvester::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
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
            TVector4 vDir = Unk7F084050();
            TMatrix44 oMatrix;
            TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
            oAnim->Unk7F05C25C(m_iUnk424, oMatrix);
            TVector4 vPos(oMatrix.m_f11, oMatrix.m_f12, oMatrix.m_f13, oMatrix.m_f14);
            m_oUnk4B0.Unk7F1E59D8(&m_vTranslation, &vDir, vPos);
        }
    } else {
        if (m_oUnk4B0.m_iUnk00 != 0)
            m_oUnk4B0.Unk7F1E5AB0();
    }
}

void AJellyFishHarvester::Unk7F0E5774()
{
    ANTWorldEntity *pTarget = static_cast<ANTWorldEntity *>(m_oComponents.m_pBehaviour->Unk7F1B9338());
    TMatrix44 oMatrix;
    m_pModel554->Unk7F05C25C(m_iUnk42C, oMatrix);
    TVector4 vShot;
    TVector4 vStart = oMatrix.GetTranslation();
    TVector4 vFacing;
    vFacing = Unk7F084050();
    vFacing.w = 1.0f;
    if (Unk7F084688() == 0) {
        vShot = (pTarget->m_vTranslation + pTarget->Unk7F082C48()) / 2.0f - vStart;
    } else {
        Unk7F05BF24(m_pModel554, vStart);
        vShot = oMatrix.GetTranslation();
        vShot -= vStart;
    }
    vShot.Normalise();
    vShot.Multiply(TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk2C);
    TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x15, vStart, vShot);
    ASoundManager::ms_pSingleton->Unk7F03CE84(0x105, vStart.AsVector3(), -1.0f);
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

void AJellyFishHarvester::Unk7F0E5FD8()
{
    if (m_vec480.Size() <= 0)
        return;
    ANTWorldEntity *pEntity = Unk7F0E748C(&m_vec480);
    TMatrix44 oMatrix;
    TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
    oAnim->Unk7F05C25C(m_iUnk424, oMatrix);
    TVector4 vDir = Unk7F084050();
    vDir.Multiply(-1.0f);
    TVector4 vPos = m_vTranslation + vDir;
    pEntity->Unk7F083FF4(oMatrix);
    pEntity->Unk7F08461C(1);
    pEntity->m_oComponents.m_pMotor->Unk18(vPos);
    Unk7F0E74A4(&m_vec480);
    m_afUnk498[m_vec480.Size()] = 0.0f;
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
        && ((AAnimationBreakpointFrame *)pBreakpoint)->m_strName.m_pPtr == s_strSoundImpact.m_oString.m_pPtr)
        Unk7F0BDF20(0x103);
}

void AJellyFishHarvester::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    if (((AAnimationBreakpointFrame *)a_pUnk)->m_strName.m_pPtr == lbl_801970B8.m_pPtr)
        Unk7F0E5554(0);
    AEnemyBoss::Unk7F07BB8C(a_pBreakpoint, a_pUnk);
}

void AJellyFishHarvester::Unk7F07C2F0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x47: {
        AJellyFishHarvesterBehaviour *pBehaviour = (AJellyFishHarvesterBehaviour *)m_oComponents.m_pBehaviour;
        TVector4 v = pBehaviour->Unk7F0E7C08() - m_vTranslation;
        v.NormaliseXZ();
        TVector4 vFacing = Unk7F084050();
        vFacing.NormaliseXZ();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(v);
        v.CrossProduct(v, vFacing);
        if (!(v.w < 0.0f)) {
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
    m_pUnk20->m_iUnk38 = 0;
    m_iUnk24 = 0;
    m_pBottom->m_pAnimD0->GetModelRef()->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
    Unk7F08461C(0);
    m_pModel554->Unk7F05C010(0);
    m_pModel550->Unk7F05C010(0);
    m_pBottom->Unk7F0E804C(0);
    m_pModel558->Unk7F05C010(0);
    Unk7F0E652C(4);
    TVector4 vPosition = m_vTranslation;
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
    AJellyFishHarvesterSchedule *pSchedule = FindComponent<AJellyFishHarvesterSchedule>();
    if (pSchedule)
        pSchedule->Unk7F1C1548(1);
    m_pBottom->Unk7F08461C(a_iUnk);
    m_pModel550->Unk7F05C010(a_iUnk);
    m_pModel554->Unk7F05C010(a_iUnk);
    m_vec460 = Unk7F084050();
    m_pModel550->Unk7F05BF78(m_vec460);
    m_pModel554->Unk7F05BF78(m_vec460);
    if (a_iUnk == 1) {
        Unk7F0E33C0(1);
        TRef<AModelInstance> oAnim = m_pAnimD0->GetModelRef();
        oAnim = m_pAnimD0->GetModelRef();
        m_iUnk190 = 5;
        m_vec460 = Unk7F084050();
        if (m_iUnk410 != 0)
            Unk7F0E652C(0);
        m_fUnk430 = 1.0f;
        m_fUnk444 = 10.0f;
        m_fUnk440 = 11.0f;
        m_vec460 = Unk7F084050();
        return;
    }
    Unk7F0E33C0(0);
    m_iUnk190 = 0x40;
    Unk7F0E5F94();
    if (m_iUnk410 != 4)
        Unk7F0E652C(4);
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

TClass AJellyFishHarvester::ms_oClass("AJellyFishHarvester", &AEnemyBoss::ms_oClass,
                                      AJellyFishHarvester::CreateTObject,
                                      AJellyFishHarvester::CreateTObjectInPlace,
                                      AJellyFishHarvester::InitialiseClass,
                                      AJellyFishHarvester::DeinitialiseClass, 0x10000,
                                      sizeof(AJellyFishHarvester), 16);

void AJellyFishHarvester::Unk7F07A364(TFLOAT a_fDeltaTime) {}
TINT AJellyFishHarvester::Unk145() { return 0xC; }
TFLOAT AJellyFishHarvester::Unk7F0C3D00() { return m_fUnk430; }
TFLOAT AJellyFishHarvester::Unk7F07FAA4() { return s_fUnk80067B08; }
TFLOAT AJellyFishHarvester::Unk7F07FAB0() { return s_fUnk80067B0C; }
TINT AJellyFishHarvester::Unk7F08466C() { return m_iUnk410 != 0; }
TINT AJellyFishHarvester::Unk7F084674() { return m_iUnk410 == 2; }
TINT AJellyFishHarvester::Unk7F0C0840() { return Unk7F084674(); }
TINT AJellyFishHarvester::Unk7F08470C() { return 0; }
void AJellyFishHarvester::Unk7F07DD00(TINT /*a_iUnk*/, const TVector4 * /*a_pUnk*/) { Unk7F07E24C(); }
TINT AJellyFishHarvester::Unk7F084664() { return 1; }
