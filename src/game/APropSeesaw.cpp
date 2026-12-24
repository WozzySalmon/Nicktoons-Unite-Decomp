// Unit 0x7F15A8FC-0x7F15C208 (was game/Unk7F15A8FC.cpp): APropSeesaw
// (include/game/APropSeesaw.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APropSeesaw.h"
#include "game/APlayerEntity.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TModel.h"
#include "game/ANTEntityManager.h"
#include "game/AAINetwork.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"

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

extern TFLOAT g_fUnk80195C0C __asm__("lbl_80195C0C");

extern TFLOAT g_fUnk80195C10 __asm__("lbl_80195C10");

extern const TFLOAT g_fUnk80195C14 __asm__("lbl_80195C14");

extern const TFLOAT g_fUnk801984F0 __asm__("lbl_801984F0");

extern TPString8 lbl_80197174;

extern TPString8 lbl_80196E68 __asm__("lbl_80196E68");

APropSeesaw::APropSeesaw()
    : AWorldPropAnimated()
{
    m_fUnk170 = 0.0f;
    m_fUnk174 = 0.0f;
    m_fUnk17C = 0.0f;
    m_fUnk180 = 0.0f;
    m_pUnk184 = TNULL;
    m_pUnk188 = TNULL;
    m_pUnk18C = TNULL;
    m_pUnk190 = TNULL;
    m_oList19C.m_pNext = (T2GenericSList::Node *)&m_oList19C;
    m_oList1A0.m_pNext = (T2GenericSList::Node *)&m_oList1A0;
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
    T2GenericSList &rList = *m_oList19C.List();
    while (!rList.IsEmpty())
        TFree(rList.PopFront());
    T2GenericSList &rList1A0 = *m_oList1A0.List();
    while (!rList1A0.IsEmpty())
        TFree(rList1A0.PopFront());
    RemoveNetworkNodes();
    if (m_pAnimD0) {
        m_pAnimD0->m_oUnk18.GetNamedAnimationSet()->RemoveAnimation(m_pUnk184);
        delete m_pUnk184;
    }
    m_oList1A0.List()->Clear();
    m_oList19C.List()->Clear();
}

void APropSeesaw::RemoveNetworkNodes()
{
    if (m_pUnk18C) {
        AAINetwork::GetSingleton()->DeleteNode(m_pUnk18C);
        m_pUnk18C = TNULL;
    }
    if (m_pUnk190) {
        AAINetwork::GetSingleton()->DeleteNode(m_pUnk190);
        m_pUnk190 = TNULL;
    }
}

void APropSeesaw::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::SetMatrix(a_rcTransform);

    TVector4 oPos = GetTranslation() + TVector4::VEC_NEGY * 0.67f;
    m_pCollision->m_vCentre = oPos;
    m_pUnk188->SetPosition(m_vTranslation);
}

void APropSeesaw::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);

    TVector4 oPos = a_rcPosition + TVector4::VEC_NEGY * 0.67f;
    m_pCollision->m_vCentre = oPos;
    m_pUnk188->SetPosition(m_vTranslation);
}

void APropSeesaw::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->SetMatrix(GetTransform());
    }

    if (m_iUnk194 >= 0) {
        TMatrix44 oMatrix;
        m_pAnimD0->GetModelRef()->GetBoneMatrix(m_iUnk194, oMatrix);
        m_pUnk18C->m_vPosition = oMatrix.GetTranslation();
    } else {
        m_pUnk18C->m_vPosition = m_vTranslation;
    }
    if (m_iUnk198 >= 0) {
        TMatrix44 oMatrix;
        m_pAnimD0->GetModelRef()->GetBoneMatrix(m_iUnk198, oMatrix);
        m_pUnk190->m_vPosition = oMatrix.GetTranslation();
    } else {
        m_pUnk190->m_vPosition = m_vTranslation;
    }

    // The push of everything standing on the seesaw.
    SNode *pNode;
    TFLOAT fTotal = 0.0f;
    T2SList<SNode>::Iterator it(m_oList1A0.List()->Begin());
    T2SList<SNode>::Iterator itEnd(m_oList1A0.List()->End());
    for (; it != itEnd; it++) {
        pNode = it;
        TFLOAT fWeight = g_fUnk80195BF0 * 9.8f;
        fTotal += pNode->m_fUnk8 * fWeight * a_fDeltaTime;
        if (pNode->m_fUnkC > 0.0f) {
            TFLOAT fTime = pNode->m_fUnkC / a_fDeltaTime;
            if (fTime > g_fUnk80195BF4) {
                fTime -= g_fUnk80195BF4;
                fTime = TMath::Min(g_fUnk80195BF8, fTime);
                if (pNode->m_fUnk8 < 0.0f)
                    fTime = -fTime;
                fTotal += fTime;
            }
        }
    }

    m_fUnk170 = fTotal * a_fDeltaTime + m_fUnk170;
    m_fUnk174 -= m_fUnk170 * a_fDeltaTime;
    if (m_fUnk174 < 0.0f) {
        m_fUnk174 = 0.0f;
        m_fUnk170 = 0.0f;
    } else if (m_fUnk174 > 1.0f) {
        m_fUnk174 = 1.0f;
        m_fUnk170 = 0.0f;
    }

    // Pushes the ones on the side going down.
    while (!m_oList1A0.List()->IsEmpty()) {
        pNode = (SNode *)m_oList1A0.List()->PopBack();
        if ((pNode->m_fUnk8 < 0.0f && m_fUnk170 >= 0.0f) ||
            (pNode->m_fUnk8 >= 0.0f && m_fUnk170 < 0.0f)) {
            TFLOAT fScale = TMath::Min(g_fUnk80195C04, TMath::Abs(m_fUnk170 * pNode->m_fUnk8));
            TVector4 oVec;
            AMotorComponentView *pMotor = pNode->m_pEntity->m_oComponents.m_pMotor;
            TVector4 oPos;
            pMotor->GetVelocity(oPos);
            if (oPos.y > -fScale * g_fUnk80195BFC) {
                oPos.y = -fScale * g_fUnk80195BFC;
                if (oPos.y < g_fUnk80195C08)
                    oPos.y = g_fUnk80195C08;
                pMotor->SetVelocity(oPos);
            }
            pNode->m_pEntity->GetPosition(oVec);
            oVec.y -= fScale * a_fDeltaTime * g_fUnk80195C00;
            pNode->m_pEntity->SetPosition(oVec);
        }
        m_oList19C.List()->PushBack(pNode);
    }

    AToshiAnimationRef *pAnim = m_pAnimD0->m_oUnk18.GetMainAnimation();
    if (pAnim)
        pAnim->SetTime(m_fUnk174 * m_fUnk178);
}

void APropSeesaw::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (!a_rObject.IsA(&APlayerEntity::ms_oClass))
        return;
    TPString8 *pMaterial = (TPString8 *)a_pUnk3;
    if (lbl_80197174 != *pMaterial)
        return;
    TFLOAT fDot = ((TVector4 *)a_pUnk2)->DotProduct3(TVector4::VEC_NEGY);
    if (TMath::Abs(fDot) < 0.1f)
        return;
    if (fDot <= 0.0f) {
        TMatrix44 oInverse;
        oInverse.InvertOrthogonal(GetTransform());
        TVector4 oVec = *a_pUnk;
        TMatrix44::TransformVector(oVec, oInverse, oVec);
        // Same side (or still): the seesaw is set moving; the other
        // side: the push is added.
        if ((oVec.x >= 0.0f && m_fUnk170 >= 0.0f) || (oVec.x <= 0.0f && m_fUnk170 <= 0.0f))
            m_fUnk170 = oVec.x * -0.25f;
        else
            m_fUnk170 = oVec.x * 0.25f + m_fUnk170;
    } else {
        T2SList<SNode>::Iterator it(m_oList1A0.List()->Begin());
        T2SList<SNode>::Iterator itEnd(m_oList1A0.List()->End());
        SNode *pNode = TNULL;
        for (; it != itEnd; it++) {
            if (static_cast<TObject *>(it->m_pEntity) == &a_rObject) {
                pNode = it;
                break;
            }
        }
        if (!pNode) {
            if (m_oList19C.List()->IsEmpty())
                return;
            pNode = (SNode *)m_oList19C.List()->PopBack();
            m_oList1A0.List()->PushBack(pNode);
        }
        pNode->m_pEntity = &static_cast<ANTWorldEntity &>(a_rObject);
        TMatrix44 oInverse;
        oInverse.InvertOrthogonal(GetTransform());
        TVector4 oVec = *a_pUnk;
        TMatrix44::TransformVector(oVec, oInverse, oVec);
        pNode->m_fUnk8 = oVec.x;

        AMotorComponentView *pMotor = static_cast<ANTWorldEntity &>(a_rObject).m_oComponents.m_pMotor;
        TVector4 oOut;
        pMotor->GetVelocity(oOut);
        pNode->m_fUnkC = 2.0f * oOut.y;
    }
}

void APropSeesaw::SetHalfSize(const TVector4 &a_rcColour)
{
    if (m_pCollision)
        m_pCollision->m_vHalfSize = a_rcColour;
    AWorldPropAnimated::SetHalfSize(a_rcColour);
    m_fEntityRadius = a_rcColour.Magnitude();
}

void APropSeesaw::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);
    CreateAnimations();

    AToshiAnimationRef *pAnim = m_pAnimD0->PlayAnimation(lbl_80196E68);
    m_fUnk178 = pAnim->GetDuration();
    pAnim->SetSpeed(0.0f);
    pAnim->SetTime(0.0f);
    pAnim->SetWeight(1.0f);

    SetVisible(1);
    ResetComponents();
    SetHalfSize(s_vecSeesawUnk8012B160);

    m_pUnk188 = static_cast<AAvoidanceBarrier *>(ANTEntityManager::ms_pSingleton->CreateEntity(&AAvoidanceBarrier::ms_oClass));
    m_pUnk188->SetHalfSize(s_vecSeesawUnk8012B160 * 1.2f);
}

void APropSeesaw::PostCreate()
{
    AAINetwork *pNetwork = AAINetwork::GetSingleton();
    m_pUnk18C = pNetwork->CreateNode();
    m_pUnk190 = pNetwork->CreateNode();
    m_pUnk18C->m_uiFlags |= 4;
    m_pUnk190->m_uiFlags |= 4;

    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        m_iUnk194 = oModel->FindBone(TString8("nodea", TNULL));
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        m_iUnk198 = oModel->FindBone(TString8("nodeb", TNULL));
    }

    if (m_iUnk194 >= 0 && m_iUnk198 >= 0) {
        TMatrix44 oMatrix;
        m_pAnimD0->GetModelRef()->GetBoneMatrix(m_iUnk194, oMatrix);
        m_pUnk18C->m_vPosition = oMatrix.GetTranslation();
        m_pAnimD0->GetModelRef()->GetBoneMatrix(m_iUnk198, oMatrix);
        m_pUnk190->m_vPosition = oMatrix.GetTranslation();
        AAINodeHash::GetSingleton()->Hash(m_pUnk18C);
        AAINodeHash::GetSingleton()->Hash(m_pUnk190);

        AAINode *aNodes[2];
        aNodes[0] = m_pUnk18C;
        aNodes[1] = m_pUnk190;
        AAINode *pFound = pNetwork->GetClosestNode(m_pUnk18C->m_vPosition, 10.0f, aNodes, 2);
        if (pFound) {
            AAILink *pLink = pNetwork->CreateLink(m_pUnk18C, pFound);
            pLink->m_iMoveType = AAILink::MOVETYPE_Jump;
            pLink->m_uiFlags |= 8;
            m_pUnk18C->m_uiSegmentID = pFound->m_uiSegmentID;
        }
        pFound = pNetwork->GetClosestNode(m_pUnk190->m_vPosition, 10.0f, aNodes, 2);
        if (pFound) {
            AAILink *pLink = pNetwork->CreateLink(m_pUnk190, pFound);
            pLink->m_iMoveType = AAILink::MOVETYPE_Jump;
            pLink->m_uiFlags |= 8;
            m_pUnk190->m_uiSegmentID = pFound->m_uiSegmentID;
        }
        m_pUnk190->m_uiFlags |= 0x10;
        m_pUnk18C->m_uiFlags |= 0x10;
        m_pUnk190->ClearFlag(0x8);
        m_pUnk18C->ClearFlag(0x8);
    }
    AWorldPropAnimated::PostCreate();
}

void APropSeesaw::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();
    m_pUnk184 = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSettings oParams;

    if (m_pUnk184->Create(&lbl_80196E68, m_pAnimD0->GetModelRef()->GetSkeleton(), oParams) == TTRUE)
        pSet->AddAnimation(m_pUnk184);
}

void APropSeesaw::GetEndNodes(AAINode **a_ppA, AAINode **a_ppB)
{
    *a_ppA = m_pUnk18C;
    *a_ppB = m_pUnk190;
}

TVector4 APropSeesaw::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (a_rcVec.y <= 0.0f)
        return TVector4(0.0f, 0.0f, 0.0f, 1.0f);
    ANTWorldEntity *pEntity = (ANTWorldEntity *)a_pMotor->m_pOwner;
    const TVector4 &rTranslation = pEntity->m_vTranslation;
    TMatrix44 oInverse;
    oInverse.InvertOrthogonal(GetTransform());
    TVector4 oVec = rTranslation;
    TMatrix44::TransformVector(oVec, oInverse, oVec);

    TVector4 oOut;
    a_pMotor->GetVelocity(oOut);
    TFLOAT fValue = m_fUnk170 * oVec.x;
    TFLOAT fDiff = 0.0f;
    bool bNegative = false;
    if (fValue >= 0.0f) {
        if (fValue < a_rcVec.y) {
            fDiff = fValue - oOut.y;
        } else {
            return TVector4(0.0f, 0.0f, 0.0f, -1.0f);
        }
    } else {
        bNegative = true;
        fDiff = fValue - oOut.y;
    }
    TFLOAT fFactor = 0.0f;
    TFLOAT fUnk174 = m_fUnk174;
    bool bPositive = (oVec.x >= 0.0f && fUnk174 > 0.0f) || (oVec.x < 0.0f && fUnk174 < 1.0f);
    if (bPositive && !bNegative) {
        if (fabs(m_fUnk170) <= g_fUnk801984F0)
            fFactor = g_fUnk80195C0C;
        else
            fFactor = g_fUnk80195C10;
    }
    fDiff = fDiff * (1.0f - fFactor);
    fDiff = TMath::Max(fDiff, -g_fUnk80195C14);
    fDiff = TMath::Min(fDiff, g_fUnk80195C14);
    return TVector4(0.0f, fDiff, 0.0f, -1.0f);
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APropSeesaw_StrippedConstant()
{
    return -1.0f;
}
