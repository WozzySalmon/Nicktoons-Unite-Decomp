// Unit 0x7F15A8FC-0x7F15C208 (was game/Unk7F15A8FC.cpp): APropSeesaw
// (include/game/APropSeesaw.h).

#include <new>
#include "game/APropSeesaw.h"
#include "game/APlayerEntity.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TModel.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C58.h"
#include "game/TUnk80195CA0.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"

TDEFINE_CLASS(APropSeesaw, AWorldPropAnimated, 0x10000, 16);

// The vector at lbl_8012B160, built in the static initialiser from the four
// floats after the class's name.
TVector4 s_vecSeesawUnk8012B160(2.175f, 0.65f, 0.48f, 1.0f);

extern const TFLOAT g_fUnk80195BF0 __asm__("lbl_80195BF0");
extern const TFLOAT g_fUnk80195BF4 __asm__("lbl_80195BF4");
extern const TFLOAT g_fUnk80195BF8 __asm__("lbl_80195BF8");
extern const TFLOAT g_fUnk80195BFC __asm__("lbl_80195BFC");
extern const TFLOAT g_fUnk80195C00 __asm__("lbl_80195C00");
extern const TFLOAT g_fUnk80195C04 __asm__("lbl_80195C04");
extern const TFLOAT g_fUnk80195C08 __asm__("lbl_80195C08");
extern const TFLOAT g_fUnk80195C0C __asm__("lbl_80195C0C");
extern const TFLOAT g_fUnk80195C10 __asm__("lbl_80195C10");
extern const TFLOAT g_fUnk80195C14 __asm__("lbl_80195C14");
extern const TFLOAT g_fUnk801984F0 __asm__("lbl_801984F0");
extern TINT g_iUnk80197174 __asm__("lbl_80197174");
extern TPString8 lbl_80196E68 __asm__("lbl_80196E68");

APropSeesaw::APropSeesaw()
    : AWorldPropAnimated()
{
    m_pUnk190 = TNULL;
    m_oList19C.m_pNext = (T2GenericSList::Node *)&m_oList19C;
    m_oList1A0.m_pNext = (T2GenericSList::Node *)&m_oList1A0;
    m_fUnk170 = 0.0f;
    m_fUnk174 = 0.0f;
    m_fUnk17C = 0.0f;
    m_fUnk180 = 0.0f;
    m_pUnk184 = TNULL;
    m_pUnk188 = TNULL;
    m_pUnk18C = (TUnk7F1B4744 *)m_pUnk184;
    for (TINT i = 0; i < 8; i++) {
        SNode *pNode = (SNode *)TMalloc(sizeof(SNode));
        pNode->m_pNext = pNode;
        pNode->m_pEntity = TNULL;
        pNode->m_fUnk8 = 0.0f;
        pNode->m_fUnkC = 0.0f;
        m_oList19C.List()->PushBack(pNode);
    }
}

APropSeesaw::~APropSeesaw()
{
    T2GenericSList *pList = m_oList19C.List();
    while (pList->Begin() != pList->End()) {
        T2GenericSList::Node *pNode = pList->PopFront();
        TFree(pNode);
    }
    pList = m_oList1A0.List();
    while (pList->Begin() != pList->End()) {
        T2GenericSList::Node *pNode = pList->PopFront();
        TFree(pNode);
    }
    Unk7F084658();
    if (m_pAnimD0) {
        TRef<ANamedAnimationSet> oSet;
        oSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
        oSet->Unk7F023B6C(m_pUnk184);
        delete m_pUnk184;
    }
    m_oList1A0.List()->Clear();
    m_oList19C.List()->Clear();
}

void APropSeesaw::Unk7F084658()
{
    if (m_pUnk18C) {
        TUnk80195C58::ms_pSingleton->Unk7F1ADF74(m_pUnk18C);
        m_pUnk18C = TNULL;
    }
    if (m_pUnk190) {
        TUnk80195C58::ms_pSingleton->Unk7F1ADF74(m_pUnk190);
        m_pUnk190 = TNULL;
    }
}

void APropSeesaw::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);

    TVector4 oOffset = TVector4::VEC_NEGY * 0.67f;
    TVector4 oPos = m_vTranslation + oOffset;
    m_pUnk20->m_vUnk10 = oPos;
    m_pUnk188->Unk7F084118(m_vTranslation);
}

void APropSeesaw::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);

    TVector4 oOffset = TVector4::VEC_NEGY * 0.67f;
    TVector4 oPos = a_rcPosition + oOffset;
    m_pUnk20->m_vUnk10 = oPos;
    m_pUnk188->Unk7F084118(m_vTranslation);
}

void APropSeesaw::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TMatrix44 oMatrix = Unk7F083F24();
        oModel->Unk7F05BBDC(oMatrix);
    }

    if (m_iUnk194 >= 0) {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_iUnk194, oMatrix);
        m_pUnk18C->m_vUnk10 = oMatrix.GetTranslation();
    } else {
        m_pUnk18C->m_vUnk10 = m_vTranslation;
    }
    if (m_iUnk198 >= 0) {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_iUnk198, oMatrix);
        m_pUnk190->m_vUnk10 = oMatrix.GetTranslation();
    } else {
        m_pUnk190->m_vUnk10 = m_vTranslation;
    }

    TFLOAT fTotal = 0.0f;
    for (SNode *pNode = (SNode *)m_oList1A0.List()->Begin(); pNode != (SNode *)m_oList1A0.List()->End(); pNode = (SNode *)pNode->m_pNext) {
        fTotal = fTotal + pNode->m_fUnk8 * (g_fUnk80195BF0 * 9.8f) * a_fDeltaTime;
        if (pNode->m_fUnkC > 0.0f) {
            TFLOAT fTime = pNode->m_fUnkC / a_fDeltaTime;
            if (fTime > g_fUnk80195BF4)
                fTime = fTime - g_fUnk80195BF4;
            if (fTime > g_fUnk80195BF8)
                fTime = g_fUnk80195BF8;
            if (pNode->m_fUnk8 < 0.0f)
                fTime = -fTime;
            fTotal = fTotal + fTime;
        }
    }

    m_fUnk170 = fTotal * a_fDeltaTime + m_fUnk170;
    m_fUnk174 = m_fUnk174 - m_fUnk170 * a_fDeltaTime;
    if (!(m_fUnk174 > 0.0f)) {
        m_fUnk170 = 0.0f;
        m_fUnk174 = 0.0f;
    } else if (m_fUnk174 > 1.0f) {
        m_fUnk174 = 1.0f;
        m_fUnk170 = 0.0f;
    }

    while (m_oList1A0.List()->Begin() != m_oList1A0.List()->End()) {
        SNode *pNode = (SNode *)m_oList1A0.List()->PopBack();
        if (m_fUnk170 >= 0.0f) {
            TFLOAT fValue = m_fUnk170 * pNode->m_fUnk8;
            if (fabs(fValue) < g_fUnk80195C04)
                fValue = g_fUnk80195C04;

            TVector4 oPos;
            TUnk7F074AB4 *pMotor = pNode->m_pEntity->m_oComponents.m_pMotor;
            pMotor->Unk17(oPos);
            if (oPos.y < -fValue * g_fUnk80195BFC) {
                oPos.y = -fValue * g_fUnk80195BFC;
                if (oPos.y > g_fUnk80195C08)
                    oPos.y = g_fUnk80195C08;
                pMotor->Unk18(oPos);
            }
            TVector4 oVec;
            pNode->m_pEntity->Unk7F0840F0(oVec);
            oVec.y = oVec.y - fValue * a_fDeltaTime * g_fUnk80195C00;
            pNode->m_pEntity->Unk7F084118(oVec);
        }
        m_oList19C.List()->PushBack(pNode);
    }

    TUnk7F02496C *pAnim = m_pAnimD0->m_oUnk18.Unk7F024BC8();
    if (pAnim)
        pAnim->Unk7F024680(m_fUnk174 * m_fUnk178);
}

TVector4 APropSeesaw::Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    TVector4 oResult;
    if (!(a_rcVec.y > 0.0f)) {
        oResult.Set(0.0f, 0.0f, 0.0f, 1.0f);
    } else {
        AMotorComponent *pComponent = a_pMotor;
        ANTWorldEntity *pEntity = (ANTWorldEntity *)pComponent->m_pUnk0C;
        TMatrix44 oMatrix = Unk7F083F24();
        TMatrix44 oInverse;
        oInverse.InvertOrthogonal(oMatrix);
        TVector4 oVec = pEntity->m_vTranslation;
        TMatrix44::Unk7F293550(oVec, oInverse, oVec);

        TVector4 oOut;
        pComponent->Unk17(oOut);
        TFLOAT fValue = m_fUnk170 * oVec.x;
        if (fValue < 0.0f || fValue > a_rcVec.y) {
            oResult.Set(0.0f, 0.0f, 0.0f, -1.0f);
        } else {
            TFLOAT fDiff = fValue - oOut.y;
            TFLOAT fFactor = 0.0f;
            bool bPositive = (oVec.x >= 0.0f) ? (m_fUnk174 > 0.0f) : (m_fUnk174 > 1.0f);
            if (bPositive && fValue >= 0.0f) {
                fFactor = (fabs(m_fUnk170) > g_fUnk801984F0) ? g_fUnk80195C0C : g_fUnk80195C10;
            }
            fDiff = fDiff * (1.0f - fFactor);
            fDiff = (fDiff < -g_fUnk80195C14) ? -g_fUnk80195C14 : fDiff;
            if (fDiff > g_fUnk80195C14)
                fDiff = g_fUnk80195C14;
            oResult.Set(0.0f, fDiff, -1.0f, 0.0f);
        }
    }
    return oResult;
}

void APropSeesaw::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TClass *pClass = a_rObject.GetClass();
    if (pClass->IsA(&APlayerEntity::ms_oClass)) {
        {
            TFLOAT fDot = a_pUnk->Unk7F299154(TVector4::VEC_NEGY);
            if (fabs(fDot) >= 0.1f) {
                if (fDot <= 0.0f) {
                    TMatrix44 oMatrix = Unk7F083F24();
                    TMatrix44 oInverse;
                    oInverse.InvertOrthogonal(oMatrix);
                    TVector4 oVec = *a_pUnk;
                    TMatrix44::Unk7F293550(oVec, oInverse, oVec);
                    if (oVec.x < 0.0f || m_fUnk170 <= 0.0f)
                        m_fUnk170 = oVec.x * -0.25f;
                    else
                        m_fUnk170 = oVec.x * 0.25f + m_fUnk170;
                } else {
                    SNode *pNode = TNULL;
                    for (SNode *pIt = (SNode *)m_oList1A0.List()->Begin(); pIt != (SNode *)m_oList1A0.List()->End(); pIt = (SNode *)pIt->m_pNext) {
                        if (pIt->m_pEntity) {
                            if ((TObject *)(pIt->m_pEntity + 0x18) == &a_rObject)
                                break;
                        } else if (&a_rObject == TNULL) {
                            pNode = pIt;
                            break;
                        }
                    }
                    if (!pNode && m_oList19C.List()->Begin() != m_oList19C.List()->End()) {
                        pNode = (SNode *)m_oList19C.List()->PopBack();
                        m_oList1A0.List()->PushBack(pNode);
                    }
                    if (pNode) {
                        pNode->m_pEntity = (ANTWorldEntity *)((TUINT8 *)&a_rObject - 0x18);
                        TMatrix44 oMatrix = Unk7F083F24();
                        TMatrix44 oInverse;
                        oInverse.InvertOrthogonal(oMatrix);
                        TVector4 oVec = *a_pUnk;
                        TMatrix44::Unk7F293550(oVec, oInverse, oVec);
                        pNode->m_fUnk8 = oVec.x;

                        TUnk7F074AB4 *pMotor = ((ANTWorldEntity *)&a_rObject)->m_oComponents.m_pMotor;
                        TVector4 oOut;
                        pMotor->Unk17(oOut);
                        pNode->m_fUnkC = 2.0f * oOut.y;
                    }
                }
            }
        }
    }
}

void APropSeesaw::Unk7F082B04(const TVector4 &a_rcColour)
{
    if (m_pUnk20)
        m_pUnk20->m_vUnk20 = a_rcColour;
    AWorldPropAnimated::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

void APropSeesaw::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);
    Unk7F15BD04();

    TUnk7F02496C *pAnim = m_pAnimD0->PlayAnimation(lbl_80196E68);
    m_fUnk178 = pAnim->Unk7F024674();
    pAnim->Unk7F0246C8(0.0f);
    pAnim->Unk7F024680(0.0f);
    pAnim->Unk7F024750(1.0f);

    Unk7F08461C(1);
    Unk7F082720();
    Unk7F082B04(s_vecSeesawUnk8012B160);

    m_pUnk188 = static_cast<AAvoidanceBarrier *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&AAvoidanceBarrier::ms_oClass));
    m_pUnk188->Unk7F082B04(s_vecSeesawUnk8012B160 * 1.2f);
}

void APropSeesaw::Unk7F084654()
{
    TUnk80195C58 *pMgr = TUnk80195C58::ms_pSingleton;
    m_pUnk18C = pMgr->Unk7F1ADF0C();
    m_pUnk190 = pMgr->Unk7F1ADF0C();
    m_pUnk18C->m_uFlags38 |= 4;
    m_pUnk190->m_uFlags38 |= 4;

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TString8 strName("nodea", TNULL);
        m_iUnk194 = oModel->Unk7F05C16C(strName);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TString8 strName("nodeb", TNULL);
        m_iUnk198 = oModel->Unk7F05C16C(strName);
    }

    if (m_iUnk194 >= 0 && m_iUnk198 >= 0) {
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
            TMatrix44 oMatrix;
            oModel->Unk7F05C25C(m_iUnk194, oMatrix);
            m_pUnk18C->m_vUnk10 = oMatrix.GetTranslation();
        }
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
            TMatrix44 oMatrix;
            oModel->Unk7F05C25C(m_iUnk198, oMatrix);
            m_pUnk190->m_vUnk10 = oMatrix.GetTranslation();
        }
        TUnk80195CA0::ms_pSingleton->Unk7F1B4F58(m_pUnk18C->m_vUnk10);
        TUnk80195CA0::ms_pSingleton->Unk7F1B4F58(m_pUnk190->m_vUnk10);

        TUnk7F1B4744 *aNodes[2];
        aNodes[0] = m_pUnk18C;
        aNodes[1] = m_pUnk190;
        TUnk7F1B4744 *pFound = pMgr->Unk7F1AE040(m_pUnk18C->m_vUnk10, aNodes, 2, 10.0f);
        if (pFound) {
            void *pLink = pMgr->Unk7F1AE578(m_pUnk18C, pFound);
            ((TUINT8 *)pLink)[0x0D] = 1;
            ((TUINT8 *)pLink)[0x0C] |= 8;
            m_pUnk18C->m_uc3A = ((TUINT8 *)pFound)[0x3A];
        }
        pFound = pMgr->Unk7F1AE040(m_pUnk190->m_vUnk10, aNodes, 2, 10.0f);
        if (pFound) {
            void *pLink = pMgr->Unk7F1AE578(m_pUnk190, pFound);
            ((TUINT8 *)pLink)[0x0D] = 1;
            ((TUINT8 *)pLink)[0x0C] |= 8;
            m_pUnk190->m_uc3A = ((TUINT8 *)pFound)[0x3A];
        }
        m_pUnk190->m_uFlags3C |= 0x10;
        m_pUnk18C->m_uFlags3C |= 0x10;
        m_pUnk190->m_uFlags3C &= ~0x8;
        m_pUnk18C->m_uFlags3C &= ~0x8;
    }
    AWorldPropAnimated::Unk7F084654();
}

void APropSeesaw::Unk7F15BD04()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
    {
        TRef<ANamedAnimationSet> oSet(pSet);
    }
    m_pUnk184 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oParams;
    oParams.Initialise();

    TBOOL bOk = TFALSE;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        bOk = m_pUnk184->Unk7F02322C(&lbl_80196E68, oModel->Unk7F05BBAC(), oParams);
    }
    if (bOk)
        pSet->Unk7F023B34(m_pUnk184);
}

void APropSeesaw::Unk7F15BEA0(TUnk7F1B4744 **a_ppA, TUnk7F1B4744 **a_ppB)
{
    *a_ppA = m_pUnk18C;
    *a_ppB = m_pUnk190;
}
