// Unit 0x7F14BA28-0x7F14C7E8 (was game/Unk7F14BA28.cpp): the powerup table
// (TUnk7F14BA28) and APropBubblePlatform (include/game/APropBubblePlatform.h).

#include <new>
// The original's .rodata has TRenderName.h's empty string and message right
// after "bad_alloc", so this header is read before the game headers.
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector4.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F14BA28.h"
#include "game/APropBubblePlatform.h"
#include "game/APropTramp.h"
#include "game/AModelInstance.h"

// The format string at lbl_80195BDC is filled in by another unit's table
// ("data\\common\\%s"); the TRB file name is a literal in the original's
// .rodata, just before this unit's "bad_alloc".
extern const TCHAR *g_pszUnk80195BDC __asm__("lbl_80195BDC");
extern TFLOAT *g_pfUnk80195C34 __asm__("lbl_80195C34");

void Unk7F18ADD0(const TCHAR *a_szFile) __asm__("fn_7F18ADD0");
void Unk7F18AE60() __asm__("fn_7F18AE60");

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strBubble __asm__("lbl_80196E90");
extern TPString8 g_strAnimIdle __asm__("lbl_80196E58");
extern TPString8 g_strAnimMove __asm__("lbl_80196E68");
extern TPString8 g_strUnk80196E4C __asm__("lbl_80196E4C");
extern TINT g_iUnk80197128 __asm__("lbl_80197128");
extern TVector4 s_vAPropBubblePlatformUnk;


// ---------------------------------------------------------------------------
// TUnk7F14BA28: the "Powerup.trb" table.

TUnk7F14BA28::TUnk7F14BA28()
{
    ms_pSingleton = this;
    TUnk7F14BA28Table *pTable = &m_oTable;
    pTable->m_iNumElements = 0;
    m_oTable.m_iGrowSize = 10;
    pTable->m_iAllocSize = 0;
    pTable->m_pEntries = TNULL;
    Unk7F14BB1C("Powerup.trb");
}

TUnk7F14BA28::~TUnk7F14BA28()
{
    Unk7F18AE60();
    delete [] m_oTable.m_pEntries;
    ms_pSingleton = TNULL;
}

TINT TUnk7F14BA28::Unk7F14BB1C(const TCHAR *a_szFile)
{
    TString8 str;
    str.Format(g_pszUnk80195BDC, a_szFile);
    Unk7F18ADD0(str);
    TFLOAT fValue;
    fValue = g_pfUnk80195C34[0];
    Unk7F14BBDC(6, &fValue);
    fValue = g_pfUnk80195C34[1];
    Unk7F14BBDC(7, &fValue);
    fValue = g_pfUnk80195C34[2];
    Unk7F14BBDC(8, &fValue);
    return 1;
}

void TUnk7F14BA28::Unk7F14BBDC(TINT a_iId, TFLOAT *a_pfValue)
{
    TUnk7F14BA28Entry oEntry;
    oEntry.m_iId = a_iId;
    oEntry.m_fValue = *a_pfValue;
    TUnk7F14BA28Table *pTable = &m_oTable;

    // As in OpenBarnyard's SortedArray::Insert: binary search for the slot
    // just past the entries with the same id, then open a gap there.
    TINT iInsert = 0;
    TINT iLow = 0;
    TINT iHigh = pTable->m_iNumElements - 1;
    TUnk7F14BA28Entry *pEntries = pTable->m_pEntries;
    while (iLow <= iHigh) {
        TINT iMid = (iLow + iHigh) / 2;
        TINT iDiff = oEntry.m_iId - pEntries[iMid].m_iId;
        if (iDiff < 0)
            iHigh = iMid - 1;
        else if (iDiff > 0)
            iLow = iMid + 1;
        else {
            iLow = iMid + 1;
            while (iLow <= iHigh && pEntries[iLow].m_iId == oEntry.m_iId)
                iLow++;
            iInsert = iLow;
            break;
        }
    }
    iInsert = iLow;

    if (pTable->m_iNumElements + 1 > pTable->m_iAllocSize) {
        TINT iGrow = pTable->m_iGrowSize;
        if (iGrow <= 1)
            iGrow = 1;
        TINT iNewSize = pTable->m_iAllocSize + iGrow;
        TUnk7F14BA28Entry *pNew = new TUnk7F14BA28Entry[iNewSize];
        if (pTable->m_pEntries != TNULL) {
            for (TINT i = 0; i < iInsert; i++) {
                pNew[i].m_iId = pTable->m_pEntries[i].m_iId;
                pNew[i].m_fValue = pTable->m_pEntries[i].m_fValue;
            }
            for (TINT i = iInsert; i < pTable->m_iNumElements; i++) {
                pNew[i + 1].m_iId = pTable->m_pEntries[i].m_iId;
                pNew[i + 1].m_fValue = pTable->m_pEntries[i].m_fValue;
            }
            delete [] pTable->m_pEntries;
        }
        pTable->m_iAllocSize = iNewSize;
        pTable->m_pEntries = pNew;
    } else if (iInsert < pTable->m_iNumElements) {
        for (TINT i = pTable->m_iNumElements - 1; i >= iInsert; i--) {
            pTable->m_pEntries[i + 1].m_iId = pTable->m_pEntries[i].m_iId;
            pTable->m_pEntries[i + 1].m_fValue = pTable->m_pEntries[i].m_fValue;
        }
    }

    pTable->m_iNumElements = pTable->m_iNumElements + 1;
    pTable->m_pEntries[iInsert] = oEntry;
}

TFLOAT TUnk7F14BA28::Unk7F14BEE8(TINT a_iId)
{
    TUnk7F14BA28Table *pTable = &m_oTable;
    TINT iIndex = -1;
    TINT iLow = 0;
    TINT iHigh = pTable->m_iNumElements - 1;
    TUnk7F14BA28Entry *pEntries = pTable->m_pEntries;
    while (iLow <= iHigh) {
        TINT iMid = (iLow + iHigh) / 2;
        TINT iDiff = a_iId - pEntries[iMid].m_iId;
        if (iDiff < 0)
            iHigh = iMid - 1;
        else if (iDiff > 0)
            iLow = iMid + 1;
        else {
            iMid--;
            while (iMid >= iLow && pEntries[iMid].m_iId == a_iId)
                iMid--;
            iIndex = iMid + 1;
            break;
        }
    }
    return pEntries[iIndex].m_fValue;
}

TDEFINE_CLASS(APropBubblePlatform, APropPlatform, 0x10000, 16);

// The colour passed to slot 66, built after the TClass in the initialiser.
TVector4 s_vAPropBubblePlatformUnk(2.5f, 1.5f, 2.5f, 1.0f);

APropBubblePlatform::APropBubblePlatform()
    : APropPlatform(g_strBubble, 1)
{
    m_pUnk260 = TNULL;
    m_iUnk174 = 0;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05CD80(1);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05D0AC();
    }
}

APropBubblePlatform::~APropBubblePlatform()
{
    delete m_pUnk260;
}

void APropBubblePlatform::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    // The shared slot keeps the parent's void * arguments; the original
    // reads the 4th as an id.
    const TINT *pId = static_cast<TINT *>(a_pUnk3);
    if (g_iUnk80197128 == *pId && m_iUnk170 == 1) {
        m_pUnk260->Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
        Unk7F150928();
    }
}

void APropBubblePlatform::Unk7F150928()
{
    if (m_pAnimD0->Unk7F020E64(g_strAnimIdle) || m_pAnimD0->Unk7F020ECC(g_strAnimMove)) {
        m_pAnimD0->KillAllAnimations();
        m_pAnimD0->PlayAnimation(g_strUnk80196E4C);
    }
}

void APropBubblePlatform::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropPlatform::Unk7F0828CC(a_pProperties);

    TPString8Pool *pPool = TUnk80196050::GetTPString8Pool();
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    TPString8 strName = TPString8::Create(pPool, *oModel->Unk7F05BBD0(), 0);
    APropTramp *pBubble = new APropTramp(strName, this);
    m_pUnk260 = pBubble;
    pBubble->Unk7F08461C(0);
    Unk7F082B04(s_vAPropBubblePlatformUnk);
}

void APropBubblePlatform::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 == 0) {
        m_iUnk170 = 1;
        m_pAnimD0->PlayAnimation(g_strAnimMove);
    }
}

void APropBubblePlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropPlatform::Unk7F082B5C(a_fDeltaTime);
    m_pUnk260->Unk7F082B5C(a_fDeltaTime);
    TBOOL bPlaying = (m_pAnimD0->m_oUnk18.Unk7F024BC8() != 0);
    if (bPlaying == 0) {
        m_pAnimD0->KillAllAnimations();
        m_pAnimD0->PlayAnimation(g_strAnimIdle);
    }
}

void APropBubblePlatform::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    APropPlatform::Unk7F083FF4(a_rcTransform);
    m_pUnk260->Unk7F083FF4(a_rcTransform);
}

void APropBubblePlatform::Unk7F084118(const TVector4 &a_rcPosition)
{
    APropPlatform::Unk7F084118(a_rcPosition);
    m_pUnk260->Unk7F084118(a_rcPosition);
}

