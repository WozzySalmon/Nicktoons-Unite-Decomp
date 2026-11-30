#ifndef GAME_TUNK7F194E2C_H
#define GAME_TUNK7F194E2C_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/T2RedBlackTree.h"

class T2Allocator;

// The 0x24-byte weapon-slot descriptor built by fn_7F1948BC. Its name is
// its constructor's; its own unit is still the original's code.
class TUnk7F1948BC {
public:
    TUnk7F1948BC() {}
    TUnk7F1948BC(TINT a_iUnk0, const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk14, TINT a_iUnk20);

    TINT m_iUnk0;          // 0x0
    TString8 m_oUnk4;      // 0x4
    TINT m_iUnk10;         // 0x10
    TINT m_iUnk14;         // 0x14
    TINT m_iUnk18;         // 0x18
    TINT m_iUnk1C;         // 0x1C
    TINT m_iUnk20;         // 0x20
};

// The red-black tree wrapper at block+0x260. Its constructor and destructor
// only call the generic tree's ones; the rest are the callbacks the manager
// uses to keep a name-to-weapon map.
// The generic tree's API is what fn_7F196928/fn_7F196958 call. The alias
// keeps the declaration readable; the class adds no data of its own.
typedef T2GenericRedBlackTree TUnk7F196928Base;

class TUnk7F196928 : public TUnk7F196928Base {
public:
    TUnk7F196928() {}
    TUnk7F196928(T2Allocator *a_pAllocator);
    ~TUnk7F196928();

    static T2GenericRedBlackTreeNode **Unk7F1969C8(T2GenericRedBlackTreeNode **a_ppOut, TUnk7F196928 *a_pTree);
    static T2GenericRedBlackTreeNode **Unk7F196A00(T2GenericRedBlackTreeNode **a_ppOut, TUnk7F196928 *a_pTree);
    T2GenericRedBlackTreeNode *Unk7F196A0C(T2GenericRedBlackTreeNode **a_ppNode, T2GenericRedBlackTreeNode **a_ppEnd);
    void Unk7F196AA8();
    void Unk7F1969A8(TINT a_iFlag);
    // fn_7F1969A8 calls the destructor (fn_7F196958) with its own flag
    // still in r4, which an explicit destructor call can't write: this
    // declaration names the destructor's symbol and is never defined.
    void DestroyWithFlag(TINT a_iFlag) __asm__("_._12TUnk7F196928");
    static TUnk7F196928 **Unk7F196AFC(TUnk7F196928 **a_ppOut, TUnk7F196928 *a_pTree, TUnk7F1948BC *a_pValue);
    static TUnk7F196928 *Unk7F196978(TUnk7F196928 *a_pTree, T2Allocator *a_pAllocator);
};

// The 0x18-byte tree node: the generic node plus a name and an index.
class TUnk7F196AFCNode {
public:
    T2GenericRedBlackTreeNode m_oBase; // 0x0
    const TCHAR *m_pzName; // 0x10
    void *m_pUnk14;        // 0x14
};

// A tiny value object used by fn_7F196C18.
class TUnk7F196C18 {
public:
    TCHAR *m_pzUnk0;
    TINT m_iUnk4;

    TUnk7F196C18 *Unk7F196C18(TUnk7F196928 *a_pTree,
                              TCHAR **a_ppName, TINT *a_pIndex);
};

// One entry of the sorted array at block+0x254.
struct TUnk7F1952B4Entry {
    TINT m_iKey;
    void *m_pValue;
};
// The allocation returned by TMalloc: its header word is the element count.
struct TUnk7F1952B4Buffer {
    TINT m_iAllocated;
    TUnk7F1952B4Entry m_aEntries[1];
};

// The 0x288-byte block built by fn_7F194918, twice inside the manager.
class TUnk7F194918 {
public:
    TUnk7F194918();
    TUnk7F194918 &Unk7F194C70(const TUnk7F194918 &a_rOther);
    void Unk7F196C60(TINT a_iFlag);

    // Inlined into fn_7F1952B4, four times.
    void Unk7F1952B4Insert(TINT a_iKey, void *a_pValue)
    {
        TUnk7F1952B4Entry oKey;
        oKey.m_iKey = a_iKey;
        oKey.m_pValue = a_pValue;
        TUnk7F1952B4Buffer *pData = (TUnk7F1952B4Buffer *)m_pUnk25C;
        TINT iLow = 0;
        TINT iHigh = pData->m_iAllocated - 1;
        TINT iIndex;
        if (iHigh >= 0) {
            for (;;) {
                TINT iSum = iLow + iHigh;
                TINT iMid = (iSum + (iSum >> 31)) >> 1;
                TINT iCmp = oKey.m_iKey - pData->m_aEntries[iMid].m_iKey;
                if (iCmp < 0)
                    iHigh = iMid - 1;
                else if (iCmp > 0)
                    iLow = iMid + 1;
                else {
                    iLow = iMid + 1;
                    while (iLow <= iHigh && pData->m_aEntries[iLow].m_iKey == oKey.m_iKey)
                        iLow++;
                }
                if (iLow > iHigh)
                    break;
            }
            iIndex = iLow;
        } else
            iIndex = iLow;

        if ((pData->m_iAllocated + 1) > m_iUnk258) {
            TINT iGrow = 1;
            if (pData->m_iAllocated > 1)
                iGrow = pData->m_iAllocated;
            TINT iNewSize = m_iUnk258 + iGrow;
            TUnk7F1952B4Buffer *pNew = (TUnk7F1952B4Buffer *)TMalloc(sizeof(TUnk7F1952B4Buffer) + (iNewSize - 1) * sizeof(TUnk7F1952B4Entry), TNULL, TNULL, -1);
            pNew->m_iAllocated = iNewSize;
            if (pData != TNULL) {
                for (TINT i = 0; i < iIndex; i++)
                    pNew->m_aEntries[i] = pData->m_aEntries[i];
                for (TINT i = iIndex; i < pData->m_iAllocated; i++)
                    pNew->m_aEntries[i + 1] = pData->m_aEntries[i];
                TFree(pData);
            }
            m_iUnk258 = iNewSize;
            m_pUnk25C = pNew;
            pData = pNew;
        } else if (iIndex < pData->m_iAllocated) {
            for (TINT i = pData->m_iAllocated - 1; i >= iIndex; i--)
                pData->m_aEntries[i + 1] = pData->m_aEntries[i];
        }
        pData->m_iAllocated++;
        pData->m_aEntries[iIndex] = oKey;
    }

    TUnk7F1948BC m_aUnk0[16];   // 0x0..0x240: four groups of four slots
    TUnk7F1948BC *m_apUnk240[4]; // 0x240..0x250
    TINT m_iUnk250;              // 0x250: 0xA
    TINT m_iUnk254;              // 0x254: number of entries in m_pUnk25C
    TINT m_iUnk258;              // 0x258: allocated entries
    void *m_pUnk25C;             // 0x25C: pairs of words
    TUnk7F196928 m_oUnk260;      // 0x260..0x278
    TINT m_aiUnk278[4];          // 0x278..0x288: 8, 0xC, 7, 0
};


#endif
