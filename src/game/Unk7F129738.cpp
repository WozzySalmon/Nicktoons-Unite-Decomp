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
#include "game/TUnk7F12A46C.h"
#include "game/AEnemy.h"
#include "game/APlankton.h"
#include "game/AJellyFish.h"
#include "game/APropEndLevel.h"
#include "toshi/TModel.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "toshi/TArray.h"

extern TPString8 lbl_80197124 __asm__("lbl_80197124");
extern TPString8 lbl_80197298 __asm__("lbl_80197298");
extern T2GlobalAllocator lbl_80197624;

// Stand-in for an inline member the original linker removed.
TSTRIPPED const TCHAR *ADoodleLure::UnkStripped() { return "centreway"; }

ADoodleLure::ADoodleLure(TPString8 *a_pName, AProjectileDoodleBob *a_pOwner, const TVector4 &a_rVec)
{
    m_pOwner = a_pOwner;
    m_pUnk04 = TNULL;
    m_iUnk08 = 0;
    m_pUnk0C = TNULL;
    m_pUnk10 = TNULL;
    m_fUnk64 = 0.0f;
    m_fUnk68 = 0.0f;
    m_iUnk6C = 1;
    m_iUnk70 = 0;
    m_iUnk74 = 2;
    m_iUnk78 = 0;
    m_fUnk7C = 1.0f;
    m_fUnk80 = 1.0f;
    m_iUnk84 = 0;

    AAnimatableObjectManager *pSingleton = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pSingleton->FindType(a_pName);
    if (pFound == TNULL) {
        m_pUnk04 = pSingleton->CreateObjectFromModel(a_pName->GetString(), 0, 0);
    } else {
        m_pUnk04 = pSingleton->CreateObjectFromType(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        oRef.Get()->SetBlendModeAlpha();
    }
    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        oRef.Get()->m_uiUnk14 |= 0x10;
    }

    CreateAnimations();
    AAnimatableObjectManagerView::ms_pSingleton->AddBreakpoints(m_pUnk04);
    m_pUnk60 = AGameplayData::ms_pSingleton->m_pUnk20;
    SetDoodlePosition(a_rVec);
}

ADoodleLure::~ADoodleLure()
{
    AAnimatableObject *pModel = m_pUnk04;
    if (pModel != TNULL) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(pModel);
        m_pUnk04 = TNULL;
    }
}

void ADoodleLure::CreateAnimations()
{
    ANamedAnimationSet *pNamedSet = m_pUnk04->m_oUnk18.GetNamedAnimationSet();
    m_pUnk0C = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSettings oVec;
    ANamedAnimation *pFirst = m_pUnk0C;
    oVec.m_iUnk10 = 0;

    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        pFirst->Create(&lbl_80197298, oRef.Get()->GetSkeleton(), oVec);
    }
    pNamedSet->AddAnimation(m_pUnk0C);

    ANamedAnimation *pAnim = new ANamedAnimation(&lbl_80197624);
    m_pUnk10 = pAnim;
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        pAnim->Create(&lbl_80197124, oRef.Get()->GetSkeleton(), oVec);
    }
    pNamedSet->AddAnimation(m_pUnk10);
}

void ADoodleLure::Start()
{
    if (m_iUnk08 == 0) {
        m_iUnk08 = 1;
        SetDoodlePosition(GetDoodlePosition());
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->UpdateBillboard();
        }
        ShowModel(1);
        m_fUnk64 = m_pUnk60->m_fUnk90;
        m_iUnk74 = 2;
        m_fUnk7C = 1.0f;
        m_iUnk6C = 0;
        m_iUnk84 = 0;
        m_iUnk78 = 0;
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->SetOpacity(m_fUnk7C);
        }
    }
}

void ADoodleLure::Stop()
{
    if (m_iUnk08 == 1) {
        m_iUnk6C = 1;
        m_iUnk08 = 0;
        m_pOwner = TNULL;
        m_iUnk70 = 0;
        m_pUnk04->StopAnimation(lbl_80197124);
        ShowModel(0);
        m_fUnk80 = 1.0f;
    }
}

void ADoodleLure::Update(TFLOAT a_fDelta)
{
    if (m_pOwner == TNULL || m_iUnk08 != 1)
        return;

    if (m_iUnk78 == 1) {
        m_fUnk7C -= a_fDelta / AGameplayData::ms_pSingleton->m_pUnk08->m_fUnk40;
        if (m_fUnk7C >= 0.0f) {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->SetOpacity(m_fUnk7C);
        } else {
            m_iUnk6C = m_iUnk78;
        }
    }

    switch (m_iUnk74) {
    case 2:
        m_pUnk04->PlayAnimation(lbl_80197298);
        m_iUnk74 = 3;
        return;
    case 3:
        if (!m_pUnk04->IsPlayingAnimation(lbl_80197298) || m_pUnk04->IsAnimationDone(lbl_80197298)) {
            m_pUnk04->PlayAnimation(lbl_80197124);
            m_iUnk74 = 4;
            return;
        }
        break;
    case 4:
        if (m_fUnk64 > 0.0f)
            m_fUnk64 -= a_fDelta;
        else
            m_iUnk6C = 1;
        m_fUnk68 += a_fDelta;
        if (m_fUnk68 >= 0.2f && m_iUnk70 == 0) {
            LureNearby();
            m_fUnk68 = 0.0f;
        }
        break;
    }
}

void ADoodleLure::UpdateModel()
{
    if (m_pUnk04 != TNULL) {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        TVector4 v(m_fUnk80, m_fUnk80, m_fUnk80, 1.0f);
        oRef.Get()->SetUnk20(v);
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
    if (m_pUnk04 != TNULL) {
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->SetPositionAndDirection(v, TVector4::VEC_POSX);
        }
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->GetMatrix(m_oMatrix20);
        }
    }
}

void ADoodleLure::ShowModel(TINT a_iUnk)
{
    if (m_pUnk04 != TNULL)
        m_pUnk04->SetVisible(a_iUnk);
}

void ADoodleLure::LureNearby()
{
    TUINT32 uiCount;
    AEntityHash *pSingleton = AEntityHash::ms_pSingleton;
    AEntityHashResult *apFound;
    {
        TVector4 oPos = GetDoodlePosition();
        apFound = pSingleton->FindInRadius(&oPos, m_pUnk60->m_fUnk8C, &uiCount, TNULL, 0, 0xC8, 0);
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
        if (m_iUnk84 == 1)
            iReactions = 3;
        for (TINT i = 0; i < iReactions; i++) {
            ANTWorldEntity *pFoundEntity = GetClosestTo(&oCandidates);
            if (pFoundEntity != TNULL) {
                ANTWorldEntity *pEntity = pFoundEntity;
                if (static_cast<TObject *>(pEntity)->GetClass()->IsA(&AEnemy::ms_oClass) == TTRUE) {
                    // AEnemy's ANTWorldEntity base is at +0x10.
                    static_cast<AEnemy *>(pEntity)->SetLure(this);
                    m_iUnk70 = 1;
                }
                if (static_cast<TObject *>(pEntity)->GetClass()->IsA(&AJellyFish::ms_oClass) == TTRUE) {
                    static_cast<AJellyFish *>(pEntity)->SetLure(this);
                    m_iUnk70 = 1;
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
    m_iUnk84 = a_iFlag;
    if (a_iFlag == 1)
        m_fUnk80 = AGameplayData::ms_pSingleton->m_pUnk08->m_fUnk44;
    else
        m_fUnk80 = 1.0f;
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
static TSTRIPPED TFLOAT Unk7F129738_StrippedMinusOne() { return -1.0f; }
