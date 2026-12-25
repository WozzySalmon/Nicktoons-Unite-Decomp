// Unit 0x7F08861C-0x7F0895D8: the base of the player components
// (include/game/ATargetMarkers.h). The component that follows it, up to
// 0x7F0899C0, is a separate source file (game/AInteractionMarkers.cpp).

#include <new>
#include "toshi/TSkeleton.h"
// This unit defines the base class's small virtual functions in the class
// body (see the header); other units only declare them.
#define ATARGETMARKERS_DEFINE_INLINES
#include "game/ATargetMarkers.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/ASSeqController.h"
#include "game/AEntityHash.h"
#include "toshi/TVector4.h"
#include "game/APlayerManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// A 0.0f comes first in the original's constants, and no code reads it: a
// constant of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h). This stand-in gives it; what the function was is
// unknown.
static TSTRIPPED TFLOAT ATargetMarkers_StrippedConstant()
{
    return 0.0f;
}

ATargetMarkers::ATargetMarkers(ANTWorldEntity *a_pOwner)
    : m_pOwner(a_pOwner), m_oTargets(&g_oGlobalAllocator, 5, 1), m_iPreviousMode(0)
{
}

ATargetMarkers::~ATargetMarkers()
{
    while (!m_oMarkers.IsEmpty()) {
        ATargetMarker *pMarker = m_oMarkers.Pop();
        delete pMarker;
    }
}

void ATargetMarkers::CreateMarkers()
{
    for (TUINT i = 0; i < (TUINT)GetNumMarkers(); i++) {
        ATargetMarker *pMarker = (ATargetMarker *)CreateMarker();
        m_oMarkers.Push(pMarker);
    }
}

void ATargetMarkers::UpdateTargets()
{
    typedef T2DynamicVector<ATargetMarkerEntry> Vector;
    TVector4 vPosition = GetOwner()->m_vTranslation;
    TINT iMode;
    if (((ANTCharEntity *)GetOwner())->IsPlayerControlled() && !ASSeqController::ms_pSingleton->IsPlaying())
        iMode = GetMode();
    else
        iMode = 0;
    if (iMode != m_iPreviousMode && m_iPreviousMode != 0) {
        if (MarksOwner() != 0) {
            if (GetOwner()->HasMarker(GetMarkerSlot())) {
                ATargetMarker *pMarker = GetOwner()->RemoveMarker(GetMarkerSlot());
                pMarker->Reset();
                ReturnMarker(pMarker);
            }
        }
        for (Vector::Iterator it = m_oTargets.Begin(); it != m_oTargets.End(); ++it) {
            ATargetMarkerEntry oEntry = it.Value();
            ATargetMarker *pMarker = oEntry.m_pEntity->RemoveMarker(GetMarkerSlot());
            ReturnMarker(pMarker);
        }
        m_oTargets.Clear();
    }
    m_iPreviousMode = iMode;
    if (iMode == 0)
        return;

    TFLOAT fRadius = GetRange();
    Vector::Iterator it = m_oTargets.Begin();
    while (it != m_oTargets.End()) {
        ATargetMarkerEntry oEntry = it.Value();
        ANTWorldEntity *pEntity = oEntry.m_pEntity;
        oEntry.m_fDistance = TVector4::Distance(vPosition, pEntity->m_vTranslation) - pEntity->m_fEntityRadius;
        if (oEntry.m_fDistance > fRadius || !RateTarget(*pEntity) || !oEntry.m_pEntity->IsVisible()) {
            ATargetMarker *pMarker = oEntry.m_pEntity->RemoveMarker(GetMarkerSlot());
            ReturnMarker(pMarker);
            m_oTargets.Erase(it);
        } else {
            ++it;
        }
    }

    TINT iFound = 0;
    TUINT32 uiCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->FindInRadius(&vPosition, GetRange(), &uiCount,
                                                                          TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTWorldEntity *pEntity = aResults[i].m_pEntity;
        if (!pEntity->IsVisible())
            continue;
        if (pEntity->HasMarker(GetMarkerSlot()))
            continue;
        TFLOAT fDistance = TVector4::Distance(vPosition, pEntity->m_vTranslation) - pEntity->m_fEntityRadius;
        TINT iRating = RateTarget(*pEntity);
        if (iRating == 0)
            continue;
        if (fDistance >= fRadius)
            continue;
        iFound++;
        if (MarksOwner() != 0) {
            if (GetOwner()->HasMarker(GetMarkerSlot()))
                break;
            ATargetMarker *pMarker = TakeMarker();
            if (iRating == 1)
                pMarker->SetOpacity(0.5f);
            GetOwner()->AddMarker(pMarker);
            break;
        }
        ATargetMarkerEntry oNew = {TNULL, 0};
        oNew.m_pEntity = pEntity;
        oNew.m_fDistance = fDistance;
        if (m_oTargets.Size() == GetMaxTargets()) {
            Vector::Iterator itLast = m_oTargets.End();
            ATargetMarkerEntry oLast = (--itLast).Value();
            m_oTargets.PopBack();
            if (oLast.m_fDistance < oNew.m_fDistance) {
                m_oTargets.PushBack(oLast);
            } else {
                ATargetMarker *pMarker = oLast.m_pEntity->RemoveMarker(GetMarkerSlot());
                if (iRating == 1)
                    pMarker->SetOpacity(0.5f);
                pEntity->AddMarker(pMarker);
                InsertTarget(oNew);
            }
        } else {
            ATargetMarker *pMarker = TakeMarker();
            if (iRating == 1)
                pMarker->SetOpacity(0.5f);
            if (pEntity->AddMarker(pMarker) == 1)
                InsertTarget(oNew);
            else
                ReturnMarker(pMarker);
        }
    }
    if (iFound == 0 && MarksOwner() != 0) {
        if (GetOwner()->HasMarker(GetMarkerSlot())) {
            ATargetMarker *pMarker = GetOwner()->RemoveMarker(GetMarkerSlot());
            ReturnMarker(pMarker);
        }
    }
}

ATargetMarker *ATargetMarkers::TakeMarker()
{
    ATargetMarker *pMarker = m_oMarkers.Pop();
    if (GetMode() == 1)
        pMarker->SetOpacity(0.5f);
    return pMarker;
}

void ATargetMarkers::ReturnMarker(ATargetMarker *a_pMarker)
{
    a_pMarker->Reset();
    m_oMarkers.Push(a_pMarker);
}

void ATargetMarkers::InsertTarget(ATargetMarkerEntry a_oEntry)
{
    typedef T2DynamicVector<ATargetMarkerEntry> Vector;
    if (m_oTargets.Size() == 0) {
        m_oTargets.PushBack(a_oEntry);
        return;
    }
    Vector::Iterator it = m_oTargets.Begin();
    for (; it != m_oTargets.End(); ++it) {
        ATargetMarkerEntry oElement = it.Value();
        if (a_oEntry.m_fDistance < oElement.m_fDistance) {
            m_oTargets.InsertBefore(Vector::Iterator(it), a_oEntry);
            return;
        }
    }
    m_oTargets.PushBack(a_oEntry);
}

ANTWorldEntity *ATargetMarkers::GetTimmy() { return APlayerManager::ms_pSingleton->m_apPlayers[1]; }
ANTWorldEntity *ATargetMarkers::GetJimmy() { return APlayerManager::ms_pSingleton->m_apPlayers[0]; }
ANTWorldEntity *ATargetMarkers::GetBob() { return APlayerManager::ms_pSingleton->m_apPlayers[2]; }
ANTWorldEntity *ATargetMarkers::GetDanny() { return APlayerManager::ms_pSingleton->m_apPlayers[3]; }


