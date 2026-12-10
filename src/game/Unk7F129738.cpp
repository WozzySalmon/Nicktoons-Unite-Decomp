// game/Unk7F129738.cpp (0x7F129738-0x7F12ADAC): the DoodleBob state objects
// APropEndLevel uses (include/game/TUnk7F129738.h, include/game/TUnk7F12AB84.h).
// Split off APropEndLevel's unit in main 9a0e50c2; its code reads only the
// .rodata from 0x80075290 (two "bad_alloc" blocks, so probably two source
// files). Still NonMatching.

#include <new>
#include "game/ATimmyWeapon.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F129738.h"
#include "game/TUnk7F12AB84.h"
#include "game/TUnk80195958.h"
#include "game/TUnk8019599C.h"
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

extern TPString8 lbl_80196C24 __asm__("lbl_80196C24");
extern TPString8 lbl_80197124 __asm__("lbl_80197124");
extern TPString8 lbl_80197298 __asm__("lbl_80197298");
extern T2GlobalAllocator lbl_80197624;

// Stand-in for an inline member the original linker removed.
TSTRIPPED const TCHAR *TUnk7F129738::UnkStripped() { return "centreway"; }

TUnk7F129738::TUnk7F129738(TPString8 *a_pName, AProjectileDoodleBob *a_pOwner, const TVector4 &a_rVec)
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

    TUnk7F02132C *pSingleton = TUnk80195678::ms_pSingleton;
    void *pFound = pSingleton->Unk7F021938(a_pName);
    if (pFound == TNULL) {
        m_pUnk04 = pSingleton->Unk7F021524(a_pName->GetString(), 0, 0);
    } else {
        m_pUnk04 = pSingleton->Unk7F02149C(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        oRef.Get()->Unk7F05C808();
    }
    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        oRef.Get()->m_uiUnk14 |= 0x10;
    }

    Unk7F129A04();
    TUnk80195678::ms_pSingleton->Unk7F0215AC(m_pUnk04);
    m_pUnk60 = TUnk8019599C::ms_pSingleton->m_pUnk20;
    Unk7F12A244(a_rVec);
}

TUnk7F129738::~TUnk7F129738()
{
    AAnimatableObject *pModel = m_pUnk04;
    if (pModel != TNULL) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(pModel);
        m_pUnk04 = TNULL;
    }
}

void TUnk7F129738::Unk7F129A04()
{
    ANamedAnimationSet *pNamedSet = m_pUnk04->m_oUnk18.GetNamedAnimationSet();
    m_pUnk0C = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    TUnk7F022F6C *pFirst = m_pUnk0C;
    oVec.m_iUnk10 = 0;

    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        pFirst->Unk7F02322C(&lbl_80197298, oRef.Get()->Unk7F05BBAC(), oVec);
    }
    pNamedSet->Unk7F023B34(m_pUnk0C);

    TUnk7F022F6C *pAnim = new TUnk7F022F6C(&lbl_80197624);
    m_pUnk10 = pAnim;
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        pAnim->Unk7F02322C(&lbl_80197124, oRef.Get()->Unk7F05BBAC(), oVec);
    }
    pNamedSet->Unk7F023B34(m_pUnk10);
}

void TUnk7F129738::Unk7F129C84()
{
    if (m_iUnk08 == 0) {
        m_iUnk08 = 1;
        Unk7F12A244(Unk7F12A1E4());
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->Unk7F05D8B4();
        }
        Unk7F12A440(1);
        m_fUnk64 = m_pUnk60->m_fUnk90;
        m_iUnk74 = 2;
        m_fUnk7C = 1.0f;
        m_iUnk6C = 0;
        m_iUnk84 = 0;
        m_iUnk78 = 0;
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->Unk7F05C5A0(m_fUnk7C);
        }
    }
}

void TUnk7F129738::Unk7F129E50()
{
    if (m_iUnk08 == 1) {
        m_iUnk6C = 1;
        m_iUnk08 = 0;
        m_pOwner = TNULL;
        m_iUnk70 = 0;
        m_pUnk04->Unk7F020DF4(lbl_80197124);
        Unk7F12A440(0);
        m_fUnk80 = 1.0f;
    }
}

void TUnk7F129738::Unk7F129EBC(TFLOAT a_fDelta)
{
    if (m_pOwner == TNULL || m_iUnk08 != 1)
        return;

    if (m_iUnk78 == 1) {
        m_fUnk7C -= a_fDelta / TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk40;
        if (!(m_fUnk7C < 0.0f)) {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->Unk7F05C5A0(m_fUnk7C);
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
        if (!m_pUnk04->Unk7F020E64(lbl_80197298) || m_pUnk04->Unk7F020ECC(lbl_80197298)) {
            m_pUnk04->PlayAnimation(lbl_80197124);
            m_iUnk74 = 4;
            return;
        }
        break;
    case 4:
        if (!(m_fUnk64 <= 0.0f))
            m_fUnk64 -= a_fDelta;
        else
            m_iUnk6C = 1;
        m_fUnk68 += a_fDelta;
        if (!(m_fUnk68 < 0.2f) && m_iUnk70 == 0) {
            Unk7F12A46C();
            m_fUnk68 = 0.0f;
        }
        break;
    }
}

void TUnk7F129738::Unk7F12A0D4()
{
    if (m_pUnk04 != TNULL) {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        TVector4 v(m_fUnk80, m_fUnk80, m_fUnk80, 1.0f);
        oRef.Get()->SetUnk20(v);
        oRef.Get()->Unk7F05D8B4();
    }
}

TVector4 TUnk7F129738::Unk7F12A1E4() const
{
    if (m_pOwner != TNULL)
        return m_oMatrix20.GetTranslation();
    const TVector4 &vZero = TVector4::VEC_ZERO;
    return vZero;
}

void TUnk7F129738::Unk7F12A244(const TVector4 &a_rVec)
{
    TVector4 v = a_rVec + TVector4(0.0f, -0.0f, 0.0f);
    if (m_pUnk04 != TNULL) {
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->Unk7F05BD54(v, TVector4::VEC_POSX);
        }
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->Unk7F05BDBC(m_oMatrix20);
        }
    }
}

void TUnk7F129738::Unk7F12A440(TINT a_iUnk)
{
    if (m_pUnk04 != TNULL)
        m_pUnk04->Unk7F021188(a_iUnk);
}

void TUnk7F129738::Unk7F12A46C()
{
    TUINT32 uiCount;
    AEntityHash *pSingleton = AEntityHash::ms_pSingleton;
    AEntityHashResult *apFound;
    {
        TVector4 oPos = Unk7F12A1E4();
        apFound = pSingleton->Unk7F075B94(&oPos, &uiCount, TNULL, 0, 0xC8, 0, m_pUnk60->m_fUnk8C);
    }

    TArray<ANTWorldEntity *> oResults((TINT)uiCount, (TINT)uiCount);
    oResults.SetNumElements((TINT)uiCount);
    for (TUINT32 i = 0; i < uiCount; i++)
        oResults[i] = apFound[i].m_pEntity;

    if (uiCount != 0) {
        TUnk7F12AA80 oCandidates;
        for (TUINT32 i = 0; i < uiCount; i++) {
            ANTWorldEntity *pEntity = oResults[i];
            if (pEntity->Unk7F084614() == 1
                && ((static_cast<TObject *>(pEntity)->GetClass()->IsA(&AEnemy::ms_oClass)
                         && !static_cast<TObject *>(pEntity)->GetClass()->IsA(&APlankton::ms_oClass))
                    || static_cast<TObject *>(pEntity)->GetClass() == &AJellyFish::ms_oClass)) {
                TVector4 oArea = Unk7F12A84C();
                if (pEntity->Unk7F1B713C(&oArea) != 0)
                    oCandidates.Unk7F12AA80(&oResults[i]);
            }
        }

        TINT iReactions = 1;
        if (m_iUnk84 == 1)
            iReactions = 3;
        for (TINT i = 0; i < iReactions; i++) {
            ANTWorldEntity *pFoundEntity = Unk7F12A908(&oCandidates);
            if (pFoundEntity != TNULL) {
                ANTWorldEntity *pEntity = pFoundEntity;
                if (static_cast<TObject *>(pEntity)->GetClass()->IsA(&AEnemy::ms_oClass) == TTRUE) {
                    // AEnemy's ANTWorldEntity base is at +0x10.
                    static_cast<AEnemy *>(pEntity)->Unk7F0BFCB8(this);
                    m_iUnk70 = 1;
                }
                if (static_cast<TObject *>(pEntity)->GetClass()->IsA(&AJellyFish::ms_oClass) == TTRUE) {
                    static_cast<AJellyFish *>(pEntity)->Unk7F0D4E44(this);
                    m_iUnk70 = 1;
                }
            }
        }
        oCandidates.Unk7F12AAA4();
    }
}

TVector4 TUnk7F129738::Unk7F12A84C() const
{
    return Unk7F12A1E4() + TVector4(0.0f, -0.5f, 0.0f);
}

ANTWorldEntity *TUnk7F129738::Unk7F12A908(TUnk7F12AA80 *a_pList)
{
    ANTWorldEntity *pResult = TNULL;
    TFLOAT fBest = 3.402823466e+38f;
    TUnk7F12AAE0 oBest;
    TUnk7F12AAE0 oIndex(a_pList);
    while (oIndex != TUnk7F12AAF4(a_pList)) {
        TFLOAT fDist = TVector4::Distance((*oIndex)->m_vTranslation, Unk7F12A1E4());
        if (!(fDist >= fBest)) {
            pResult = *oIndex;
            oBest = oIndex;
            fBest = fDist;
        }
        oIndex.m_iIndex++;
    }
    if (pResult != TNULL) {
        TUnk7F12AAE0 oBestIndex = oBest;
        TUnk7F12AB08 oRemoved(a_pList, &oBestIndex);
    }
    return pResult;
}

void TUnk7F129738::Unk7F12AA50(TINT a_iFlag)
{
    m_iUnk84 = a_iFlag;
    if (a_iFlag == 1)
        m_fUnk80 = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk44;
    else
        m_fUnk80 = 1.0f;
}

void TUnk7F12AA80::Unk7F12AA80(ANTWorldEntity *const *a_ppItem)
{
    m_apItems[m_iCount] = *a_ppItem;
    m_iCount++;
}

void TUnk7F12AA80::Unk7F12AAA4()
{
    for (TINT i = 0; i < m_iCount; i++)
        m_apItems[i] = TNULL;
    m_iCount = 0;
}

TUnk7F12AAE0::TUnk7F12AAE0(TUnk7F12AA80 *a_pList)
    : m_iIndex(0), m_pList(a_pList)
{
}

TUnk7F12AAF4::TUnk7F12AAF4(TUnk7F12AA80 *a_pList)
    : m_iIndex(a_pList->m_iCount), m_pList(a_pList)
{
}

TUnk7F12AB08::TUnk7F12AB08(TUnk7F12AA80 *a_pList, TUnk7F12AAE0 *a_pIndex)
{
    TINT iIndex = a_pIndex->m_iIndex;
    for (TINT i = iIndex; i < a_pList->m_iCount - 1; i++)
        a_pList->m_apItems[i] = a_pList->m_apItems[i + 1];
    a_pList->m_apItems[a_pList->m_iCount - 1] = TNULL;
    a_pList->m_iCount--;
    m_iIndex = a_pIndex->m_iIndex;
    m_pList = a_pList;
}

// The stack's Push and Pop are written out after the manager's functions.
template<> void TUnk7F12AD64List::Push(TUnk7F129738 *const &a_rItem);
template<> TUnk7F129738 *&TUnk7F12AD64List::Pop();

TUnk7F12AB84::TUnk7F12AB84()
    : m_oList(-1)
{
    Unk7F12AC20();
}

TUnk7F12AB84::~TUnk7F12AB84()
{
    Unk7F12AC94();
}

void TUnk7F12AB84::Unk7F12AC20()
{
    TUINT32 i = 0;
    do {
        TUnk7F129738 *pObj = new TUnk7F129738(&lbl_80196C24, TNULL, TVector4::VEC_ZERO);
        m_oList.Push(pObj);
        i++;
    } while (i <= 0x17);
}

void TUnk7F12AB84::Unk7F12AC94()
{
    TUINT32 i = 0;
    do {
        TUnk7F129738 *&rpObj = m_oList.Pop();
        if (rpObj != TNULL)
            delete rpObj;
        i++;
    } while (i <= 0x17);
}

TUnk7F129738 *TUnk7F12AB84::Unk7F12ACFC()
{
    return m_oList.Pop();
}

void TUnk7F12AB84::Unk7F12AD24(TUnk7F129738 *a_pObj)
{
    a_pObj->Unk7F129E50();
    m_oList.Push(a_pObj);
}

template<> void TUnk7F12AD64List::Push(TUnk7F129738 *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x17)
        m_aItems[m_iTop] = a_rItem;
}

template<> TUnk7F129738 *&TUnk7F12AD64List::Pop()
{
    return m_aItems[m_iTop--];
}
