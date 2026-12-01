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

extern TPString8 lbl_80196C24 __asm__("lbl_80196C24");
extern TPString8 lbl_80197124 __asm__("lbl_80197124");
extern TPString8 lbl_80197298 __asm__("lbl_80197298");
extern T2GlobalAllocator lbl_80197624;

// Stand-in for an inline member the original linker removed.
TSTRIPPED const TCHAR *TUnk7F129738::UnkStripped() { return "centreway"; }

TUnk7F129738::TUnk7F129738(TPString8 *a_pName, AProjectileDoodleBob *a_pOwner, const TVector4 &a_rVec)
{
    m_pOwner = a_pOwner;
    m_fUnk68 = 0.0f;
    m_iUnk6C = 1;
    m_iUnk74 = 2;
    m_fUnk80 = 1.0f;
    m_iUnk84 = 0;
    m_pUnk04 = TNULL;
    m_iUnk08 = 0;
    m_pUnk0C = TNULL;
    m_pUnk10 = TNULL;
    m_fUnk64 = 0.0f;
    m_iUnk70 = 0;
    m_iUnk78 = 0;
    m_fUnk7C = 1.0f;

    void *pFound = TUnk80195678::ms_pSingleton->Unk7F021938(a_pName);
    if (pFound == TNULL) {
        const TString8 *pString = *a_pName;
        m_pUnk04 = TUnk80195678::ms_pSingleton->Unk7F021524(pString->m_pBuffer, 0, 0);
    } else {
        m_pUnk04 = TUnk80195678::ms_pSingleton->Unk7F02149C(pFound, 0, 0);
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
    {
        TRef<ANamedAnimationSet> oRef(m_pUnk04->m_oUnk18.m_pNamedAnimationSet);
        oRef.Get()->Delete();
    }
    m_pUnk0C = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();

    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        m_pUnk0C->Unk7F02322C(&lbl_80197298, oRef.Get()->Unk7F05BBAC(), oVec);
    }
    m_pUnk04->m_oUnk18.m_pNamedAnimationSet->Unk7F023B34(m_pUnk0C);

    TUnk7F022F6C *pAnim = new TUnk7F022F6C(&lbl_80197624);
    m_pUnk10 = pAnim;
    {
        TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
        pAnim->Unk7F02322C(&lbl_80197124, oRef.Get()->Unk7F05BBAC(), oVec);
    }
    m_pUnk04->m_oUnk18.m_pNamedAnimationSet->Unk7F023B34(m_pUnk10);
}

void TUnk7F129738::Unk7F129C84()
{
    if (m_iUnk08 == 0) {
        m_iUnk08 = 1;
        {
            TVector4 oPos;
            oPos = Unk7F12A1E4();
            Unk7F12A244(oPos);
        }
        {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->Unk7F05D8B4();
        }
        Unk7F12A440(1);
        m_iUnk74 = 2;
        m_fUnk64 = m_pUnk60->m_fUnk90;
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
        if (!(m_fUnk7C >= 0.0f)) {
            m_iUnk6C = m_iUnk78;
        } else {
            TRef<AModelInstance> oRef = m_pUnk04->GetModelRef();
            oRef.Get()->Unk7F05C5A0(m_fUnk7C);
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
        if (!(m_fUnk64 >= 0.0f))
            m_iUnk6C = 1;
        else
            m_fUnk64 -= a_fDelta;
        m_fUnk68 += a_fDelta;
        if (m_fUnk68 >= 0.2f && m_iUnk70 == 0) {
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
        AModelInstance *pModel = oRef.Get();
        TVector4 v(m_fUnk80, m_fUnk80, m_fUnk80, 1.0f);
        pModel->m_vUnk20 = v;
        pModel->Unk7F05D8B4();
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
    TVector4 vOffset(0.0f, -0.0f, 1.0f, 0.0f);
    TVector4 v(a_rVec.x + vOffset.x, a_rVec.y + vOffset.y, a_rVec.z + vOffset.z, a_rVec.w);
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
    TVector4 oPos;
    oPos = Unk7F12A1E4();
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(&oPos, &uiCount, TNULL, 0, 0xC8, 0, m_pUnk60->m_fUnk8C);

    TUnk7F12A46CList oResults;
    oResults.m_iCapacity = (TINT)uiCount;
    if (uiCount > 0)
        oResults.m_apItems = (ANTWorldEntity **)TMalloc(uiCount * 4, TNULL, TNULL, -1);
    if ((TINT)uiCount > oResults.m_iCapacity) {
        TINT iNewCount = (TINT)uiCount;
        ANTWorldEntity **apNew = (ANTWorldEntity **)TMalloc(iNewCount * 4, TNULL, TNULL, -1);
        TINT iCopy = oResults.m_iUsed < iNewCount ? oResults.m_iUsed : iNewCount;
        for (TINT i = 0; i < iCopy; i++)
            apNew[i] = oResults.m_apItems[i];
        oResults.m_iCapacity = iNewCount;
        if (oResults.m_apItems != TNULL)
            TFree(oResults.m_apItems);
        oResults.m_apItems = apNew;
    }
    oResults.m_iUsed = (TINT)uiCount;
    for (TUINT32 i = 0; i < uiCount; i++)
        oResults.m_apItems[i] = apFound[i].m_pEntity;

    if (uiCount != 0) {
        TUnk7F12AA80 oCandidates;
        TVector4 oArea;
        for (TUINT32 i = 0; i < uiCount; i++) {
            ANTWorldEntity *pEntity = oResults.m_apItems[i];
            TClass *pClass = static_cast<TObject *>(pEntity)->GetClass();
            if (pEntity->Unk7F084614() == 1
                && (pClass->IsA(&AEnemy::ms_oClass) || pClass->IsA(&APlankton::ms_oClass)
                    || pClass == &AJellyFish::ms_oClass)) {
                oArea = Unk7F12A84C();
                if (pEntity->Unk7F1B713C(&oArea) != 0) {
                    ANTWorldEntity *pItem = pEntity;
                    oCandidates.Unk7F12AA80(&pItem);
                }
            }
        }

        TINT iReactions = 1;
        if (m_iUnk84 == 1)
            iReactions = 3;
        for (TINT i = 0; i < iReactions; i++) {
            ANTWorldEntity *pFoundEntity = Unk7F12A908(&oCandidates);
            if (pFoundEntity != TNULL) {
                ANTWorldEntity *pEntity = pFoundEntity;
                TClass *pClass = static_cast<TObject *>(pEntity)->GetClass();
                if (pClass->IsA(&AEnemy::ms_oClass) == true) {
                    // AEnemy's ANTWorldEntity base is at +0x10.
                    static_cast<AEnemy *>(pEntity)->Unk7F0BFCB8();
                    m_iUnk70 = 1;
                }
                if (pClass->IsA(&AJellyFish::ms_oClass) == true) {
                    static_cast<AJellyFish *>(pEntity)->Unk7F0D4E44(this);
                    m_iUnk70 = 1;
                }
            }
        }
        oCandidates.Unk7F12AAA4();
    }
    if (oResults.m_apItems != TNULL)
        TFree(oResults.m_apItems);
}

TVector4 TUnk7F129738::Unk7F12A84C() const
{
    TVector4 vPos = Unk7F12A1E4();
    TVector4 vOffset(0.0f, -0.5f, 1.0f, 0.0f);
    return TVector4(vPos.x + vOffset.x, vPos.y + vOffset.y, vPos.z + vOffset.z, vPos.w);
}

ANTWorldEntity *TUnk7F129738::Unk7F12A908(TUnk7F12AA80 *a_pList)
{
    ANTWorldEntity *pResult = TNULL;
    TINT iBest = 0;
    TFLOAT fBest = 3.402823466e+38f;
    for (;;) {
        TUnk7F12AAF4 oCurrent(a_pList);
        if (iBest == oCurrent.m_iIndex)
            break;
        ANTWorldEntity *pEntity = a_pList->m_apItems[iBest];
        TVector4 oPos;
        oPos = Unk7F12A1E4();
        TFLOAT fDist = TVector4::Distance(pEntity->m_vTranslation, oPos);
        if (fDist < fBest) {
            pResult = pEntity;
            fBest = fDist;
        }
        iBest++;
    }
    if (pResult != TNULL) {
        TUnk7F12AAE0 oIndex(a_pList);
        oIndex.m_iIndex = iBest - 1;
        TUnk7F12AB08 oRemoved(a_pList, &oIndex);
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

TUnk7F12AB84::TUnk7F12AB84()
{
    TUnk7F12AB84::ms_pSingleton = this;
    m_oList.m_iCount = -1;
    Unk7F12AC20();
}

TUnk7F12AB84::~TUnk7F12AB84()
{
    Unk7F12AC94();
    TUnk7F12AB84::ms_pSingleton = TNULL;
}

void TUnk7F12AB84::Unk7F12AC20()
{
    TUINT32 i = 0;
    do {
        TUnk7F129738 *pObj = new (TMalloc(0x90, TNULL, TNULL, -1)) TUnk7F129738(&lbl_80196C24, 0, TVector4::VEC_ZERO);
        TUnk7F129738 **ppObj = &pObj;
        m_oList.Unk7F12AD64(ppObj);
        i++;
    } while (i <= 0x17);
}

void TUnk7F12AB84::Unk7F12AC94()
{
    TUINT32 i = 0;
    do {
        TUnk7F129738 **ppObj = m_oList.Unk7F12AD8C();
        if (*ppObj != TNULL)
            delete *ppObj;
        i++;
    } while (i <= 0x17);
}

TUnk7F129738 *TUnk7F12AB84::Unk7F12ACFC()
{
    return *m_oList.Unk7F12AD8C();
}

void TUnk7F12AB84::Unk7F12AD24(TUnk7F129738 *a_pObj)
{
    a_pObj->Unk7F129E50();
    m_oList.Unk7F12AD64(&a_pObj);
}

void TUnk7F12AD64List::Unk7F12AD64(TUnk7F129738 *const *a_ppItem)
{
    TINT i = ++m_iCount;
    if (i <= 0x17)
        m_apItems[i] = *a_ppItem;
}

TUnk7F129738 **TUnk7F12AD64List::Unk7F12AD8C()
{
    TINT i = m_iCount;
    TUnk7F129738 **ppResult = &m_apItems[i];
    m_iCount = i - 1;
    return ppResult;
}
