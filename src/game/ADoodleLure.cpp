// Unit 0x7F129738-0x7F12AB84: the DoodleBob state objects APropEndLevel
// uses (include/game/ADoodleLure.h). Split off APropEndLevel's unit in main
// 9a0e50c2. Still NonMatching.

#include <new>
#include "toshi/TRenderName.h"
#include "game/ATimmyWeapon.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/AEntityParams.h"
#include "game/AAnimatableObject.h"
#include "game/ADoodleLure.h"
#include "game/ADoodleBobPool.h"
#include "game/AWorldStateView.h"
#include "game/AGameplayData.h"
#include "game/AEntityHash.h"
#include "game/AEntityResultList.h"
#include "game/AEnemy.h"
#include "game/APlankton.h"
#include "game/AJellyFish.h"
#include "game/APropEndLevel.h"
#include "toshi/TModel.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "toshi/TArray.h"

extern TPString8 g_strLure __asm__("g_strLure");
extern TPString8 g_strUnfold __asm__("g_strUnfold");
extern T2GlobalAllocator g_oGlobalAllocator;

// Stand-in for an inline member the original linker removed.
TSTRIPPED const TCHAR *ADoodleLure::UnkStripped() { return "centreway"; }

ADoodleLure::ADoodleLure(TPString8 *a_pName, AProjectileDoodleBob *a_pOwner, const TVector4 &a_rVec)
{
    m_pOwner = a_pOwner;
    m_pModel = TNULL;
    m_iActive = 0;
    m_pAnimations = TNULL;
    m_pLureAnimation = TNULL;
    m_fTimeLeft = 0.0f;
    m_fGatherTime = 0.0f;
    m_iPreviousFadePhase = 1;
    m_iHasLured = 0;
    m_iState = 2;
    m_iFadePhase = 0;
    m_fBrightness = 1.0f;
    m_fScale = 1.0f;
    m_iBig = 0;

    AAnimatableObjectManager *pSingleton = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pSingleton->FindType(a_pName);
    if (pFound == TNULL) {
        m_pModel = pSingleton->CreateObjectFromModel(a_pName->GetString(), 0, 0);
    } else {
        m_pModel = pSingleton->CreateObjectFromType(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oRef = m_pModel->GetModelRef();
        oRef.Get()->SetBlendModeAlpha();
    }
    {
        TRef<AModelInstance> oRef = m_pModel->GetModelRef();
        oRef.Get()->m_iFlags |= 0x10;
    }

    CreateAnimations();
    AAnimatableObjectManagerView::ms_pSingleton->AddBreakpoints(m_pModel);
    m_pData = AGameplayData::ms_pSingleton->m_pGeneral;
    SetDoodlePosition(a_rVec);
}

ADoodleLure::~ADoodleLure()
{
    AAnimatableObject *pModel = m_pModel;
    if (pModel != TNULL) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(pModel);
        m_pModel = TNULL;
    }
}

void ADoodleLure::CreateAnimations()
{
    ANamedAnimationSet *pNamedSet = m_pModel->m_oAnimations.GetNamedAnimationSet();
    m_pAnimations = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    ANamedAnimation *pFirst = m_pAnimations;
    oVec.m_iUnk10 = 0;

    {
        TRef<AModelInstance> oRef = m_pModel->GetModelRef();
        pFirst->Create(&g_strUnfold, oRef.Get()->GetSkeleton(), oVec);
    }
    pNamedSet->AddAnimation(m_pAnimations);

    ANamedAnimation *pAnim = new ANamedAnimation(&g_oGlobalAllocator);
    m_pLureAnimation = pAnim;
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oRef = m_pModel->GetModelRef();
        pAnim->Create(&g_strLure, oRef.Get()->GetSkeleton(), oVec);
    }
    pNamedSet->AddAnimation(m_pLureAnimation);
}

void ADoodleLure::Start()
{
    if (m_iActive == 0) {
        m_iActive = 1;
        SetDoodlePosition(GetDoodlePosition());
        {
            TRef<AModelInstance> oRef = m_pModel->GetModelRef();
            oRef.Get()->UpdateBillboard();
        }
        ShowModel(1);
        m_fTimeLeft = m_pData->m_fLureTime;
        m_iState = 2;
        m_fBrightness = 1.0f;
        m_iPreviousFadePhase = 0;
        m_iBig = 0;
        m_iFadePhase = 0;
        {
            TRef<AModelInstance> oRef = m_pModel->GetModelRef();
            oRef.Get()->SetOpacity(m_fBrightness);
        }
    }
}

void ADoodleLure::Stop()
{
    if (m_iActive == 1) {
        m_iPreviousFadePhase = 1;
        m_iActive = 0;
        m_pOwner = TNULL;
        m_iHasLured = 0;
        m_pModel->StopAnimation(g_strLure);
        ShowModel(0);
        m_fScale = 1.0f;
    }
}

void ADoodleLure::Update(TFLOAT a_fDelta)
{
    if (m_pOwner == TNULL || m_iActive != 1)
        return;

    if (m_iFadePhase == 1) {
        m_fBrightness -= a_fDelta / AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleBounceImpulse;
        if (m_fBrightness >= 0.0f) {
            TRef<AModelInstance> oRef = m_pModel->GetModelRef();
            oRef.Get()->SetOpacity(m_fBrightness);
        } else {
            m_iPreviousFadePhase = m_iFadePhase;
        }
    }

    switch (m_iState) {
    case 2:
        m_pModel->PlayAnimation(g_strUnfold);
        m_iState = 3;
        return;
    case 3:
        if (!m_pModel->IsPlayingAnimation(g_strUnfold) || m_pModel->IsAnimationDone(g_strUnfold)) {
            m_pModel->PlayAnimation(g_strLure);
            m_iState = 4;
            return;
        }
        break;
    case 4:
        if (m_fTimeLeft > 0.0f)
            m_fTimeLeft -= a_fDelta;
        else
            m_iPreviousFadePhase = 1;
        m_fGatherTime += a_fDelta;
        if (m_fGatherTime >= 0.2f && m_iHasLured == 0) {
            LureNearby();
            m_fGatherTime = 0.0f;
        }
        break;
    }
}

void ADoodleLure::UpdateModel()
{
    if (m_pModel != TNULL) {
        TRef<AModelInstance> oRef = m_pModel->GetModelRef();
        TVector4 v(m_fScale, m_fScale, m_fScale, 1.0f);
        oRef.Get()->SetScale(v);
        oRef.Get()->UpdateBillboard();
    }
}

TVector4 ADoodleLure::GetDoodlePosition() const
{
    if (m_pOwner != TNULL)
        return m_oMatrix20.GetTranslation();
    const TVector4 &vZero = TVector4::VEC_ZERO;
    return vZero;
}

void ADoodleLure::SetDoodlePosition(const TVector4 &a_rVec)
{
    TVector4 v = a_rVec + TVector4(0.0f, -0.0f, 0.0f);
    if (m_pModel != TNULL) {
        {
            TRef<AModelInstance> oRef = m_pModel->GetModelRef();
            oRef.Get()->SetPositionAndDirection(v, TVector4::VEC_POSX);
        }
        {
            TRef<AModelInstance> oRef = m_pModel->GetModelRef();
            oRef.Get()->GetMatrix(m_oMatrix20);
        }
    }
}

void ADoodleLure::ShowModel(TINT a_iUnk)
{
    if (m_pModel != TNULL)
        m_pModel->SetVisible(a_iUnk);
}

void ADoodleLure::LureNearby()
{
    TUINT32 uiCount;
    AEntityHash *pSingleton = AEntityHash::ms_pSingleton;
    AEntityHashResult *apFound;
    {
        TVector4 oPos = GetDoodlePosition();
        apFound = pSingleton->FindInRadius(&oPos, m_pData->m_fLureRadius, &uiCount, TNULL, 0, 0xC8, 0);
    }

    TArray<ANTWorldEntity *> oResults((TINT)uiCount, (TINT)uiCount);
    oResults.SetNumElements((TINT)uiCount);
    for (TUINT32 i = 0; i < uiCount; i++)
        oResults[i] = apFound[i].m_pEntity;

    if (uiCount != 0) {
        ADoodleTargetList oCandidates;
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (oResults[i]->IsVisible() == 1
                && ((oResults[i]->IsA(&AEnemy::ms_oClass) && !oResults[i]->IsA(&APlankton::ms_oClass))
                    || oResults[i]->GetClass() == &AJellyFish::ms_oClass)) {
                ANTWorldEntity *pEntity = oResults[i];
                TVector4 oArea = GetLurePoint();
                if (pEntity->CanBeSeenFrom(&oArea) != 0)
                    oCandidates.PushItem(&oResults[i]);
            }
        }

        TINT iReactions = 1;
        if (m_iBig == 1)
            iReactions = 3;
        for (TINT i = 0; i < iReactions; i++) {
            ANTWorldEntity *pFoundEntity = GetClosestTo(&oCandidates);
            if (pFoundEntity != TNULL) {
                ANTWorldEntity *pEntity = pFoundEntity;
                if (static_cast<TObject *>(pEntity)->GetClass()->IsA(&AEnemy::ms_oClass) == TTRUE) {
                    // AEnemy's ANTWorldEntity base is at +0x10.
                    static_cast<AEnemy *>(pEntity)->SetLure(this);
                    m_iHasLured = 1;
                }
                if (static_cast<TObject *>(pEntity)->GetClass()->IsA(&AJellyFish::ms_oClass) == TTRUE) {
                    static_cast<AJellyFish *>(pEntity)->SetLure(this);
                    m_iHasLured = 1;
                }
            }
        }
        oCandidates.ClearItems();
    }
}

TVector4 ADoodleLure::GetLurePoint() const
{
    return GetDoodlePosition() + TVector4(0.0f, -0.5f, 0.0f);
}

ANTWorldEntity *ADoodleLure::GetClosestTo(ADoodleTargetList *a_pList)
{
    ANTWorldEntity *pResult = TNULL;
    TFLOAT fBest = 3.402823466e+38f;
    ADoodleTargetList::Iterator itBest;
    for (ADoodleTargetList::Iterator it = a_pList->Begin(); it != a_pList->End(); ++it) {
        TFLOAT fDist = TVector4::Distance((*it)->m_vTranslation, GetDoodlePosition());
        if (fDist < fBest) {
            pResult = *it;
            itBest = it;
            fBest = fDist;
        }
    }
    if (pResult != TNULL)
        a_pList->Remove(itBest);
    return pResult;
}

void ADoodleLure::SetBig(TINT a_iFlag)
{
    m_iBig = a_iFlag;
    if (a_iFlag == 1)
        m_fScale = AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleBigScale;
    else
        m_fScale = 1.0f;
}

void ADoodleTargetList::PushItem(ANTWorldEntity *const *a_ppItem)
{
    m_apItems[m_iCount] = *a_ppItem;
    m_iCount++;
}

void ADoodleTargetList::ClearItems()
{
    for (TINT i = 0; i < m_iCount; i++)
        m_apItems[i] = TNULL;
    m_iCount = 0;
}

ADoodleTargetList::Iterator ADoodleTargetList::Begin()
{
    return Iterator(0, this);
}

ADoodleTargetList::Iterator ADoodleTargetList::End()
{
    return Iterator(m_iCount, this);
}

ADoodleTargetList::Iterator ADoodleTargetList::Remove(Iterator a_oIt)
{
    TINT iIndex = a_oIt.m_iIndex;
    for (TINT i = iIndex; i < m_iCount - 1; i++)
        m_apItems[i] = m_apItems[i + 1];
    m_apItems[m_iCount - 1] = TNULL;
    m_iCount--;
    return Iterator(a_oIt.m_iIndex, this);
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT ADoodleLure_StrippedMinusOne() { return -1.0f; }
