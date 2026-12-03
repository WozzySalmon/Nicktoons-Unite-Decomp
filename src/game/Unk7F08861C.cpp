// Unit 0x7F08861C-0x7F0895D8: the base of the player components
// (include/game/TUnk7F08861C.h). The component that follows it, up to
// 0x7F0899C0, is a separate source file (game/Unk7F0895D8.cpp).

#include <new>
#include "toshi/TSkeleton.h"
// This unit defines the base class's small virtual functions in the class
// body (see the header); other units only declare them.
#define TUNK7F08861C_DEFINE_INLINES
#include "game/TUnk7F08861C.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/ASSeqController.h"
#include "game/AEntityHash.h"
#include "toshi/TVector4.h"
#include "game/TUnk80195D14.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"

extern T2GlobalAllocator lbl_80197624;

TUnk7F08861C::TUnk7F08861C(ANTWorldEntity *a_pOwner)
    : m_pOwner(a_pOwner), m_oTargets(&lbl_80197624, 5, 1), m_iUnk34(0)
{
}

TUnk7F08861C::~TUnk7F08861C()
{
    while (!m_oMarkers.IsEmpty()) {
        TUnk7F0882E4 *pMarker = m_oMarkers.Pop();
        delete pMarker;
    }
}

void TUnk7F08861C::Unk7F08875C()
{
    for (TUINT i = 0; i < (TUINT)Unk8(); i++) {
        TUnk7F0882E4 *pMarker = (TUnk7F0882E4 *)Unk4();
        m_oMarkers.Push(pMarker);
    }
}

void TUnk7F08861C::Unk7F0887D8()
{
    typedef T2DynamicVector<TUnk7F08861CEntry> Vector;
    TVector4 vPosition = GetOwner()->m_vTranslation;
    TINT iMode;
    if (((ANTCharEntity *)GetOwner())->Unk7F080388() && !ASSeqController::ms_pSingleton->Unk7F23AC40())
        iMode = Unk5();
    else
        iMode = 0;
    if (iMode != m_iUnk34 && m_iUnk34 != 0) {
        if (Unk6() != 0) {
            if (GetOwner()->Unk7F08390C(Unk3())) {
                TUnk7F0882E4 *pMarker = GetOwner()->Unk7F08394C(Unk3());
                pMarker->Reset();
                Unk7F089158(pMarker);
            }
        }
        for (Vector::Iterator it = m_oTargets.Begin(); it != m_oTargets.End(); ++it) {
            TUnk7F08861CEntry oEntry = it.Value();
            TUnk7F0882E4 *pMarker = oEntry.m_pEntity->Unk7F08394C(Unk3());
            Unk7F089158(pMarker);
        }
        m_oTargets.Clear();
    }
    m_iUnk34 = iMode;
    if (iMode == 0)
        return;

    TFLOAT fRadius = Unk9();
    Vector::Iterator it = m_oTargets.Begin();
    while (it != m_oTargets.End()) {
        ANTWorldEntity *pEntity = it.Value().m_pEntity;
        TFLOAT fDistance = TVector4::Distance(vPosition, pEntity->m_vTranslation) - pEntity->m_fUnk80;
        if (!(fDistance > fRadius) && Unk10(*pEntity) && pEntity->Unk7F084614()) {
            ++it;
        } else {
            TUnk7F0882E4 *pMarker = pEntity->Unk7F08394C(Unk3());
            Unk7F089158(pMarker);
            Vector::Iterator itCopy(it);
            m_oTargets.Erase(itCopy);
        }
    }

    TINT iFound = 0;
    TUINT32 uiCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->Unk7F075B94(&vPosition, &uiCount, TNULL, 0, 500, 0, Unk9());
    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTWorldEntity *pEntity = aResults[i].m_pEntity;
        if (!pEntity->Unk7F084614())
            continue;
        if (pEntity->Unk7F08390C(Unk3()))
            continue;
        TFLOAT fDistance = TVector4::Distance(vPosition, pEntity->m_vTranslation) - pEntity->m_fUnk80;
        TINT iRating = Unk10(*pEntity);
        if (iRating == 0)
            continue;
        if (!(fDistance < fRadius))
            continue;
        iFound++;
        if (Unk6() != 0) {
            if (GetOwner()->Unk7F08390C(Unk3()))
                break;
            TUnk7F0882E4 *pMarker = Unk7F0890E0();
            if (iRating == 1)
                pMarker->SetUnk10(0.5f);
            GetOwner()->Unk7F083804(pMarker);
            break;
        }
        TUnk7F08861CEntry oNew = {TNULL, 0};
        oNew.m_pEntity = pEntity;
        oNew.m_fDistance = fDistance;
        if (m_oTargets.Size() == Unk7()) {
            Vector::Iterator itLast = m_oTargets.End();
            --itLast;
            TUnk7F08861CEntry oLast = itLast.Value();
            m_oTargets.PopBack();
            if (oLast.m_fDistance >= oNew.m_fDistance) {
                TUnk7F0882E4 *pMarker = oLast.m_pEntity->Unk7F08394C(Unk3());
                if (iRating == 1)
                    pMarker->SetUnk10(0.5f);
                pEntity->Unk7F083804(pMarker);
                Unk7F0891AC(oNew);
            } else {
                m_oTargets.PushBack(oLast);
            }
        } else {
            TUnk7F0882E4 *pMarker = Unk7F0890E0();
            if (iRating == 1)
                pMarker->SetUnk10(0.5f);
            if (pEntity->Unk7F083804(pMarker) == 1)
                Unk7F0891AC(oNew);
            else
                Unk7F089158(pMarker);
        }
    }
    if (iFound == 0 && Unk6() != 0) {
        if (GetOwner()->Unk7F08390C(Unk3())) {
            TUnk7F0882E4 *pMarker = GetOwner()->Unk7F08394C(Unk3());
            Unk7F089158(pMarker);
        }
    }
}

TUnk7F0882E4 *TUnk7F08861C::Unk7F0890E0()
{
    TUnk7F0882E4 *pMarker = m_oMarkers.Pop();
    if (Unk5() == 1)
        pMarker->SetUnk10(0.5f);
    return pMarker;
}

void TUnk7F08861C::Unk7F089158(TUnk7F0882E4 *a_pMarker)
{
    a_pMarker->Reset();
    m_oMarkers.Push(a_pMarker);
}

void TUnk7F08861C::Unk7F0891AC(TUnk7F08861CEntry a_oEntry)
{
    typedef T2DynamicVector<TUnk7F08861CEntry> Vector;
    if (m_oTargets.Size() == 0) {
        m_oTargets.PushBack(a_oEntry);
        return;
    }
    Vector::Iterator it = m_oTargets.Begin();
    Vector *pTargets = &m_oTargets;
    for (; it != pTargets->End(); ++it) {
        TUnk7F08861CEntry oElement = it.Value();
        if (a_oEntry.m_fDistance < oElement.m_fDistance) {
            Vector::Iterator itCopy(it);
            pTargets->Insert(itCopy, a_oEntry);
            return;
        }
    }
    pTargets->PushBack(a_oEntry);
}

ANTWorldEntity *TUnk7F08861C::Unk7F0892CC() { return TUnk80195D14::ms_pSingleton->m_apPlayers[1]; }
ANTWorldEntity *TUnk7F08861C::Unk7F0892D8() { return TUnk80195D14::ms_pSingleton->m_apPlayers[0]; }
ANTWorldEntity *TUnk7F08861C::Unk7F0892E4() { return TUnk80195D14::ms_pSingleton->m_apPlayers[2]; }
ANTWorldEntity *TUnk7F08861C::Unk7F0892F0() { return TUnk80195D14::ms_pSingleton->m_apPlayers[3]; }


