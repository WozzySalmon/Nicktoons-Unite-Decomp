#ifndef GAME_AFLOATHUDELEMENT_H
#define GAME_AFLOATHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "game/AFriendEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F018898.h"
#include "game/TUnk7F016E88.h"
#include "game/TUnk7F01B398.h"
#include "game/TUnk801959B8.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk80195DE0.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TEvent.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TNodeList.h"

// A floating score record (0x38 bytes). The first 0x18 bytes are screen-space
// data, then an intrusive list node and the world position.
class TUnk7F01B880Float {
public:
    TFLOAT m_fUnk00;          // 0x0
    TFLOAT m_fUnk04;          // 0x4
    TUINT32 m_uiColour08;     // 0x8: alpha, red, green, blue
    const TWCHAR *m_pwzUnk0C; // 0xC
    struct Screen {
        TINT16 m_iScreenX; // 0x0
        TINT16 m_iScreenY; // 0x2
    };
    Screen m_oScreen;         // 0x10
    TFLOAT m_fUnk14;          // 0x14
    TUnk7F01B880Float *m_pUnk18; // 0x18: owning list
    TUnk7F01B880Float *m_pNext;  // 0x1C
    TUnk7F01B880Float *m_pPrev;  // 0x20
    TFLOAT m_fUnk24;         // 0x24
    TFLOAT m_fUnk28;         // 0x28
    TFLOAT m_fUnk2C;         // 0x2C
    TFLOAT m_fUnk30;         // 0x30
    TFLOAT m_fUnk34;         // 0x34

    // The node's owner is 0x18 bytes before it; the list owns nodes embedded
    // in a larger record.
    TUnk7F01B880Float *GetOwner()
    {
        return (TUnk7F01B880Float *)((TUINT32)this - 0x18);
    }
};

// The display context is TGUIDisplayContext (toshi/TGUIDisplayContext.h).

void Unk7F0568A8(void *a_pUnk, TFLOAT *a_pfValue) __asm__("Unk7F0568A8__12TUnk7F055728P8TVector3");

// The Vlad/Calamitous/Crocker/Plankton score popup element
// (fn_7F019BD4, vtable lbl_80046810).
class TUnk7F019BD4 : public TUnk7F017890 {
public:
    TUnk7F019BD4(void *a_pUnk);
    virtual ~TUnk7F019BD4();

    virtual void Update(TFLOAT a_fDeltaTime);

    void Unk7F019ED0(TINT a_iIndex);
    void Unk7F01A118();
    void Unk7F01A130();
    void Unk7F01A148(TFLOAT a_fDeltaTime);

    TFLOAT m_fUnkC4;                  // 0xC4
    TFLOAT m_fUnkC8;                  // 0xC8
    TFLOAT m_fUnkCC;                  // 0xCC
    TINT m_iUnkD0;                    // 0xD0
    TINT m_iUnkD4;                    // 0xD4
    TINT m_iUnkD8;                    // 0xD8
};

void Unk7F2AC944(void *a_pElement, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("Unk7F2AC944__14TUnkGUIElementfff");
// Formats text a_iText of the locale into a_wszOut (as in TUnk7F20EFA4.h).
void Unk7F0124B0(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText, const PPropertyValue &a_rValue) __asm__("fn_7F0124B0");
void Unk7F209E5C(void *a_pElement, TFLOAT a_fValue) __asm__("SetAlpha__14TUnkGUIElementf");
void *Unk7F1C5104(void *a_pUnk) __asm__("fn_7F1C5104");
TINT Unk7F1C5268(void *a_pUnk) __asm__("fn_7F1C5268");
void Unk7F2AF1E8(TFLOAT *a_pf) __asm__("__14T2GUITransform");
void Unk7F2AF228(void *a_pDst, TFLOAT *a_pf) __asm__("PreMultiply__14T2GUITransformRC14T2GUITransform");

// Crocker's and FleeBot's walk bars (fn_7F01B184 and fn_7F01B398). They
// only override the destructor of TUnk7F016E88.
class TUnk7F01B184 : public TUnk7F016E88 {
public:
    TUnk7F01B184(ANTWorldEntity *a_pOwner);
    virtual ~TUnk7F01B184();
};

// One floating number as drawn (0x18 bytes): its colour, the text handed to
// the renderer, the screen position and the squared distance it is sorted by
// (AFloatHudElement::Unk7F01BC98 draws the far ones first).
class AFloatHudItem {
public:
    TUINT8 m_aUnk00[0x8];  // 0x0
    TGUIColour m_oColour;  // 0x8: opaque white at first
    void *m_pUnkC;         // 0xC: passed to the renderer's slot 21
    TINT16 m_iX;           // 0x10
    TINT16 m_iY;           // 0x12
    TFLOAT m_fDistanceSq;  // 0x14
};

// A floating number in the world (0x38 bytes): AFloatHudElement keeps 64 of
// them, in its list of free ones (0x640) or of shown ones (0x630).
class AFloatHudEntry : public AFloatHudItem, public TNodeList<AFloatHudEntry>::TNode {
public:
    // A copy of the position (AFloatHudElement::Unk7F01BE10 copies it
    // straight into its locals).
    TVector3 GetPosition() const { return m_vPosition; }

    TVector3 m_vPosition;  // 0x24
    TFLOAT m_fUnk30;       // 0x30: the time left
    TFLOAT m_fUnk34;       // 0x34: the rise speed
};

// The order of the shown numbers: nearest first (a difference within 1e-6
// counts as equal).
struct AFloatHudEntrySort {
    TINT operator()(AFloatHudEntry *const &a_rpFirst, AFloatHudEntry *const &a_rpSecond) const
    {
        TFLOAT fDiff = a_rpSecond->m_fDistanceSq - a_rpFirst->m_fDistanceSq;
        TINT iResult;
        if (!(fDiff >= -0.000001f))
            iResult = -1;
        else
            iResult = fDiff > 0.000001f;
        return -iResult;
    }
};

// A TArray kept sorted by SortResults (the name is made up): the search is
// T2SortedVector::FindInsertionPoint, and an insert into a full buffer
// copies the elements around the gap into the new buffer.
template <class T, class SortResults>
class TSortedArray : public TArray<T> {
public:
    // Like TArray's iterator, but copied member by member: the search's
    // result goes straight into the by-value argument of Insert. (TArray's
    // own iterator copies as a block; its users differ with this one.)
    class Iterator {
    public:
        Iterator() : m_iIndex(0), m_poArray(TNULL) {}
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_poArray(a_rOther.m_poArray) {}

        TINT Index() const { return m_iIndex; }

        TINT m_iIndex;            // 0x0
        TSortedArray *m_poArray;  // 0x4
    };

    TSortedArray(TINT a_iGrowSize, TINT a_iSize) : TArray<T>(a_iGrowSize, a_iSize) {}

    // The place a_rcValue goes, after any equal items.
    Iterator FindInsertionPoint(const T &a_rcValue, TBOOL &a_rbNotUnique)
    {
        TINT iSearchStart = 0;
        TINT iSearchEnd = Size() - 1;
        a_rbNotUnique = TFALSE;

        while (iSearchStart <= iSearchEnd) {
            TINT iMiddle = (iSearchStart + iSearchEnd) / 2;
            TINT iSortResult = SortResults()(a_rcValue, m_pData[iMiddle]);

            if (iSortResult < 0) {
                iSearchEnd = iMiddle - 1;
            } else if (iSortResult > 0) {
                iSearchStart = iMiddle + 1;
            } else {
                for (iMiddle++; iMiddle <= iSearchEnd && SortResults()(a_rcValue, m_pData[iMiddle]) == 0; iMiddle++)
                    ;

                a_rbNotUnique = TTRUE;
                Iterator it;
                it.m_iIndex = iMiddle;
                it.m_poArray = this;
                return it;
            }
        }

        Iterator it;
        it.m_iIndex = iSearchStart;
        it.m_poArray = this;
        return it;
    }

    // Opens a gap of a_iCount elements at a_iIndex. A full buffer is
    // replaced by a larger one with the elements copied around the gap.
    void InsertGap(TINT a_iIndex, TINT a_iCount)
    {
        TINT i;
        if (m_iNumElements + a_iCount > m_iNumAllocElements) {
            TINT iNewSize = m_iNumAllocElements + TArrayMax(a_iCount, m_iGrowSize);
            T *pNewBuffer = new T[iNewSize];
            TINT iNumElements = m_iNumElements;
            if (m_pData) {
                if (a_iIndex > 0) {
                    for (i = 0; i < a_iIndex; i++)
                        pNewBuffer[i] = m_pData[i];
                }
                if (iNumElements - a_iIndex > 0) {
                    for (i = a_iIndex; i < iNumElements; i++)
                        pNewBuffer[i + a_iCount] = m_pData[i];
                }
                if (m_pData)
                    delete[] m_pData;
            }
            m_iNumAllocElements = iNewSize;
            m_pData = pNewBuffer;
            m_iNumElements += a_iCount;
        } else {
            if (a_iIndex < m_iNumElements) {
                for (i = m_iNumElements - 1; i >= a_iIndex; i--)
                    m_pData[i + a_iCount] = m_pData[i];
            }
            m_iNumElements += a_iCount;
        }
    }

    void Insert(Iterator a_itInsertBefore, const T &a_rcItem)
    {
        InsertGap(a_itInsertBefore.Index(), 1);
        m_pData[a_itInsertBefore.Index()] = a_rcItem;
    }

    void Push(const T &a_rcValue)
    {
        TBOOL bNotUnique = TFALSE;
        Insert(FindInsertionPoint(a_rcValue, bNotUnique), a_rcValue);
    }

    // Drops the last element, if there is one.
    void PopBack()
    {
        if (m_iNumElements > 0)
            m_iNumElements--;
    }
};

// The floating numbers HUD element (0x678 bytes, vtable lbl_80046C20).
class AFloatHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    AFloatHudElement();
    virtual ~AFloatHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Reset();

    static TBOOL Unk7F01BC78(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL Unk7F01BC98(void *a_pOwner, void *a_pData);
    void Unk7F01BB5C();
    void Unk7F01BE10();

    TGUIFont *m_pFont;                      // 0x18: "Speechfont_10pt"
    AFloatHudItem m_aItems[64];             // 0x1C
    TArray<AFloatHudItem *> m_oVector61C;   // 0x61C: grows by 10
    TINT m_iUnk62C;                         // 0x62C
    TNodeList<AFloatHudEntry> m_oShown;     // 0x630
    TNodeList<AFloatHudEntry> m_oFree;      // 0x640
    TSortedArray<AFloatHudEntry *, AFloatHudEntrySort> m_oVector650; // 0x650: grows by 10; the shown entries in view, nearest first
    TINT m_iUnk660;                         // 0x660
    TGenericListener m_oListener;           // 0x664
};

extern void *lbl_801956C4;
extern void *lbl_80046700[];
extern void *lbl_80046810[];
extern void *lbl_80046928[];
extern void *lbl_800469E8[];
extern void *lbl_80046AD8[];
extern void *lbl_80046C20[];

typedef TINT TUnk48Offset;

#endif

