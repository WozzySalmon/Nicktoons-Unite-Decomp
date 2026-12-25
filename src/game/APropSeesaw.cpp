// Unit 0x7F15A8FC-0x7F15C208 (was game/APropSeesaw.cpp): APropSeesaw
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

// The vector at s_vSeesawHalfSize, built in the static initialiser from the four
// floats after the class's name.
TVector4 s_vSeesawHalfSize(2.175f, 0.65f, 0.48f, 1.0f);

extern const TFLOAT g_fSeesawRiderMass __asm__("g_fSeesawRiderMass");

extern const TFLOAT g_fSeesawImpactThreshold __asm__("g_fSeesawImpactThreshold");

extern const TFLOAT g_fSeesawMaxImpactForce __asm__("g_fSeesawMaxImpactForce");

extern const TFLOAT g_fSeesawFollowSpeedScale __asm__("g_fSeesawFollowSpeedScale");

extern const TFLOAT g_fSeesawFollowStep __asm__("g_fSeesawFollowStep");

extern const TFLOAT g_fSeesawMaxFollowSpeed __asm__("g_fSeesawMaxFollowSpeed");

extern const TFLOAT g_fSeesawMinRiderSpeedY __asm__("g_fSeesawMinRiderSpeedY");

extern TFLOAT g_fSeesawFactorAtRest __asm__("g_fSeesawFactorAtRest");

extern TFLOAT g_fSeesawFactorMoving __asm__("g_fSeesawFactorMoving");

extern const TFLOAT g_fSeesawMaxReaction __asm__("g_fSeesawMaxReaction");

extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

extern TPString8 g_strPlank;

extern TPString8 g_strAnimMove __asm__("g_strAnimMove");

APropSeesaw::APropSeesaw()
    : AWorldPropAnimated()
{
    m_fTurnSpeed = 0.0f;
    m_fSeesawPosition = 0.0f;
    m_fUnk17C = 0.0f;
    m_fUnk180 = 0.0f;
    m_pSeesawAnimation = TNULL;
    m_pBarrier = TNULL;
    m_pNodeA = TNULL;
    m_pNodeB = TNULL;
    m_oList19C.m_pNext = (T2GenericSList::Node *)&m_oList19C;
    m_oList1A0.m_pNext = (T2GenericSList::Node *)&m_oList1A0;
    for (TINT i = 0; i < 8; i++) {
        SNode *pNode = (SNode *)TMalloc(sizeof(SNode));
        pNode->m_pNext = pNode;
        pNode->m_pEntity = TNULL;
        pNode->m_fPosition = 0.0f;
        pNode->m_fImpactSpeed = 0.0f;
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
    if (m_pAnimatable) {
        m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pSeesawAnimation);
        delete m_pSeesawAnimation;
    }
    m_oList1A0.List()->Clear();
    m_oList19C.List()->Clear();
}

void APropSeesaw::RemoveNetworkNodes()
{
    if (m_pNodeA) {
        AAINetwork::GetSingleton()->DeleteNode(m_pNodeA);
        m_pNodeA = TNULL;
    }
    if (m_pNodeB) {
        AAINetwork::GetSingleton()->DeleteNode(m_pNodeB);
        m_pNodeB = TNULL;
    }
}

void APropSeesaw::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::SetMatrix(a_rcTransform);

    TVector4 oPos = GetTranslation() + TVector4::VEC_NEGY * 0.67f;
    m_pCollision->m_vCentre = oPos;
    m_pBarrier->SetPosition(m_vTranslation);
}

void APropSeesaw::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);

    TVector4 oPos = a_rcPosition + TVector4::VEC_NEGY * 0.67f;
    m_pCollision->m_vCentre = oPos;
    m_pBarrier->SetPosition(m_vTranslation);
}

void APropSeesaw::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->SetMatrix(GetTransform());
    }

    if (m_iNodeABone >= 0) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNodeABone, oMatrix);
        m_pNodeA->m_vPosition = oMatrix.GetTranslation();
    } else {
        m_pNodeA->m_vPosition = m_vTranslation;
    }
    if (m_iNodeBBone >= 0) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNodeBBone, oMatrix);
        m_pNodeB->m_vPosition = oMatrix.GetTranslation();
    } else {
        m_pNodeB->m_vPosition = m_vTranslation;
    }

    // The push of everything standing on the seesaw.
    SNode *pNode;
    TFLOAT fTotal = 0.0f;
    T2SList<SNode>::Iterator it(m_oList1A0.List()->Begin());
    T2SList<SNode>::Iterator itEnd(m_oList1A0.List()->End());
    for (; it != itEnd; it++) {
        pNode = it;
        TFLOAT fWeight = g_fSeesawRiderMass * 9.8f;
        fTotal += pNode->m_fPosition * fWeight * a_fDeltaTime;
        if (pNode->m_fImpactSpeed > 0.0f) {
            TFLOAT fTime = pNode->m_fImpactSpeed / a_fDeltaTime;
            if (fTime > g_fSeesawImpactThreshold) {
                fTime -= g_fSeesawImpactThreshold;
                fTime = TMath::Min(g_fSeesawMaxImpactForce, fTime);
                if (pNode->m_fPosition < 0.0f)
                    fTime = -fTime;
                fTotal += fTime;
            }
        }
    }

    m_fTurnSpeed = fTotal * a_fDeltaTime + m_fTurnSpeed;
    m_fSeesawPosition -= m_fTurnSpeed * a_fDeltaTime;
    if (m_fSeesawPosition < 0.0f) {
        m_fSeesawPosition = 0.0f;
        m_fTurnSpeed = 0.0f;
    } else if (m_fSeesawPosition > 1.0f) {
        m_fSeesawPosition = 1.0f;
        m_fTurnSpeed = 0.0f;
    }

    // Pushes the ones on the side going down.
    while (!m_oList1A0.List()->IsEmpty()) {
        pNode = (SNode *)m_oList1A0.List()->PopBack();
        if ((pNode->m_fPosition < 0.0f && m_fTurnSpeed >= 0.0f) ||
            (pNode->m_fPosition >= 0.0f && m_fTurnSpeed < 0.0f)) {
            TFLOAT fScale = TMath::Min(g_fSeesawMaxFollowSpeed, TMath::Abs(m_fTurnSpeed * pNode->m_fPosition));
            TVector4 oVec;
            AMotorComponentView *pMotor = pNode->m_pEntity->m_oComponents.m_pMotor;
            TVector4 oPos;
            pMotor->GetVelocity(oPos);
            if (oPos.y > -fScale * g_fSeesawFollowSpeedScale) {
                oPos.y = -fScale * g_fSeesawFollowSpeedScale;
                if (oPos.y < g_fSeesawMinRiderSpeedY)
                    oPos.y = g_fSeesawMinRiderSpeedY;
                pMotor->SetVelocity(oPos);
            }
            pNode->m_pEntity->GetPosition(oVec);
            oVec.y -= fScale * a_fDeltaTime * g_fSeesawFollowStep;
            pNode->m_pEntity->SetPosition(oVec);
        }
        m_oList19C.List()->PushBack(pNode);
    }

    AToshiAnimationRef *pAnim = m_pAnimatable->m_oAnimations.GetMainAnimation();
    if (pAnim)
        pAnim->SetTime(m_fSeesawPosition * m_fAnimationDuration);
}

void APropSeesaw::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (!a_rObject.IsA(&APlayerEntity::ms_oClass))
        return;
    TPString8 *pMaterial = (TPString8 *)a_pUnk3;
    if (g_strPlank != *pMaterial)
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
        if ((oVec.x >= 0.0f && m_fTurnSpeed >= 0.0f) || (oVec.x <= 0.0f && m_fTurnSpeed <= 0.0f))
            m_fTurnSpeed = oVec.x * -0.25f;
        else
            m_fTurnSpeed = oVec.x * 0.25f + m_fTurnSpeed;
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
        pNode->m_fPosition = oVec.x;

        AMotorComponentView *pMotor = static_cast<ANTWorldEntity &>(a_rObject).m_oComponents.m_pMotor;
        TVector4 oOut;
        pMotor->GetVelocity(oOut);
        pNode->m_fImpactSpeed = 2.0f * oOut.y;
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

    AToshiAnimationRef *pAnim = m_pAnimatable->PlayAnimation(g_strAnimMove);
    m_fAnimationDuration = pAnim->GetDuration();
    pAnim->SetSpeed(0.0f);
    pAnim->SetTime(0.0f);
    pAnim->SetWeight(1.0f);

    SetVisible(1);
    ResetComponents();
    SetHalfSize(s_vSeesawHalfSize);

    m_pBarrier = static_cast<AAvoidanceBarrier *>(ANTEntityManager::ms_pSingleton->CreateEntity(&AAvoidanceBarrier::ms_oClass));
    m_pBarrier->SetHalfSize(s_vSeesawHalfSize * 1.2f);
}

void APropSeesaw::PostCreate()
{
    AAINetwork *pNetwork = AAINetwork::GetSingleton();
    m_pNodeA = pNetwork->CreateNode();
    m_pNodeB = pNetwork->CreateNode();
    m_pNodeA->m_uiFlags |= 4;
    m_pNodeB->m_uiFlags |= 4;

    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        m_iNodeABone = oModel->FindBone(TString8("nodea", TNULL));
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        m_iNodeBBone = oModel->FindBone(TString8("nodeb", TNULL));
    }

    if (m_iNodeABone >= 0 && m_iNodeBBone >= 0) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNodeABone, oMatrix);
        m_pNodeA->m_vPosition = oMatrix.GetTranslation();
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iNodeBBone, oMatrix);
        m_pNodeB->m_vPosition = oMatrix.GetTranslation();
        AAINodeHash::GetSingleton()->Hash(m_pNodeA);
        AAINodeHash::GetSingleton()->Hash(m_pNodeB);

        AAINode *aNodes[2];
        aNodes[0] = m_pNodeA;
        aNodes[1] = m_pNodeB;
        AAINode *pFound = pNetwork->GetClosestNode(m_pNodeA->m_vPosition, 10.0f, aNodes, 2);
        if (pFound) {
            AAILink *pLink = pNetwork->CreateLink(m_pNodeA, pFound);
            pLink->m_iMoveType = AAILink::MOVETYPE_Jump;
            pLink->m_uiFlags |= 8;
            m_pNodeA->m_uiSegmentID = pFound->m_uiSegmentID;
        }
        pFound = pNetwork->GetClosestNode(m_pNodeB->m_vPosition, 10.0f, aNodes, 2);
        if (pFound) {
            AAILink *pLink = pNetwork->CreateLink(m_pNodeB, pFound);
            pLink->m_iMoveType = AAILink::MOVETYPE_Jump;
            pLink->m_uiFlags |= 8;
            m_pNodeB->m_uiSegmentID = pFound->m_uiSegmentID;
        }
        m_pNodeB->m_uiFlags |= 0x10;
        m_pNodeA->m_uiFlags |= 0x10;
        m_pNodeB->ClearFlag(0x8);
        m_pNodeA->ClearFlag(0x8);
    }
    AWorldPropAnimated::PostCreate();
}

void APropSeesaw::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pSeesawAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oParams;

    if (m_pSeesawAnimation->Create(&g_strAnimMove, m_pAnimatable->GetModelRef()->GetSkeleton(), oParams) == TTRUE)
        pSet->AddAnimation(m_pSeesawAnimation);
}

void APropSeesaw::GetEndNodes(AAINode **a_ppA, AAINode **a_ppB)
{
    *a_ppA = m_pNodeA;
    *a_ppB = m_pNodeB;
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
    TFLOAT fValue = m_fTurnSpeed * oVec.x;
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
    TFLOAT fUnk174 = m_fSeesawPosition;
    bool bPositive = (oVec.x >= 0.0f && fUnk174 > 0.0f) || (oVec.x < 0.0f && fUnk174 < 1.0f);
    if (bPositive && !bNegative) {
        if (fabs(m_fTurnSpeed) <= g_fEpsilon)
            fFactor = g_fSeesawFactorAtRest;
        else
            fFactor = g_fSeesawFactorMoving;
    }
    fDiff = fDiff * (1.0f - fFactor);
    fDiff = TMath::Max(fDiff, -g_fSeesawMaxReaction);
    fDiff = TMath::Min(fDiff, g_fSeesawMaxReaction);
    return TVector4(0.0f, fDiff, 0.0f, -1.0f);
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APropSeesaw_StrippedConstant()
{
    return -1.0f;
}
