// Unit 0x7F1C2928-0x7F1C2F6C: TUnk7F1C2928.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/TUnk80195918.h"
#include "game/TUnk80195960.h"
#include "game/AApplication.h"
#include "game/TUnk7F1C27E4.h"
#include "game/TUnk7F1C2928.h"
#include "game/TUnk80195D08.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk80195D14.h"
#include "game/AAINetwork.h"
#include "game/TUnk801956B4.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/TUnk8019565C.h"
#include "game/APlayerInputComponent.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk8019599C.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195D1C.h"
#include "toshi/TUtil.h"
#include "game/TUnk801956A0.h"
#include "toshi/TMath.h"

TUnk7F1C2928::TUnk7F1C2928()
{
}

TUnk7F1C2928::~TUnk7F1C2928()
{
}

void TUnk7F1C2928::Unk7F1C296C()
{
    for (TINT i = 0; i < 8; i++) {
        TUnk7F1C2928Node *pNode = new TUnk7F1C2928Node;
        pNode->m_pUnk8 = TNULL;
        pNode->m_iUnkC = 0;
        pNode->m_iUnk10 = 0;
        m_oSpare.PushBack(pNode);
    }
}

void TUnk7F1C2928::Unk7F1C29DC()
{
    m_oSpare.DeleteAll();
    m_oUsed.DeleteAll();
}

TBOOL TUnk7F1C2928::Unk7F1C2A14(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

TINT TUnk7F1C2928::Unk7F1C2AA4(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity)
            return it->m_iUnkC;
    }
    return 0;
}

TINT TUnk7F1C2928::Unk7F1C2B34(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity)
            return it->m_iUnk10;
    }
    return 0;
}

void TUnk7F1C2928::Unk7F1C2BC4(ANTCharEntity *a_pEntity, TINT a_iState)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity) {
            it->m_iUnk10 = a_iState;
            return;
        }
    }
}

void TUnk7F1C2928::Unk7F1C2C54(ANTCharEntity *a_pEntity)
{
    if (m_oSpare.IsEmpty())
        return;
    if (!Unk7F1C2A14(a_pEntity)) {
        TUnk7F1C2928Node *pNode = m_oSpare.PopBack();
        pNode->m_pUnk8 = a_pEntity;
        pNode->m_iUnkC = 1;
        m_oUsed.PushBack(pNode);
    } else {
        T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
        T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
        for (; it != itEnd; ++it) {
            if (it->m_pUnk8 == a_pEntity)
                it->m_iUnkC++;
        }
    }
}

void TUnk7F1C2928::Unk7F1C2D34(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity) {
            it->m_iUnkC--;
            if (it->m_iUnkC <= 0) {
                it->m_iUnkC = 0;
                it->m_iUnk10 = 0;
                T2DList<TUnk7F1C2928Node>::Iterator itErase = it;
                m_oUsed.Erase(itErase);
                m_oSpare.PushBack(it);
            }
            return;
        }
    }
}
