#ifndef GAME_TUNK80195DE0_H
#define GAME_TUNK80195DE0_H

#include "game/TUnkGUIElement.h"
#include "toshi/T2Array.h"
#include "toshi/TArray.h"
#include "toshi/TSingleton.h"

class TUnk7F2AECAC;

// A TArray kept sorted by its items' m_iKey; Find gives the first item with
// the key (binary search, then back over the equal ones), or End().
template <class T>
class TUnk80195DE0Table : public TArray<T> {
public:
    typedef typename TArray<T>::Iterator Iterator;

    TUnk80195DE0Table(TINT a_iGrowSize, TINT a_iSize) : TArray<T>(a_iGrowSize, a_iSize) {}

    // m_pData indexed directly and the key compared first: the original
    // indexes as offset + base (lwzx rD, rOff, rBase) and keeps the key in
    // one register through the backward scan.
    Iterator Find(const T &a_rKey)
    {
        TINT iLow = 0;
        TINT iHigh = this->Size() - 1;
        while (iLow <= iHigh) {
            TINT iMiddle = (iLow + iHigh) / 2;
            TINT iResult = a_rKey.m_iKey - this->m_pData[iMiddle].m_iKey;
            if (iResult < 0) {
                iHigh = iMiddle - 1;
            } else if (iResult > 0) {
                iLow = iMiddle + 1;
            } else {
                for (iMiddle--; iMiddle >= iLow && a_rKey.m_iKey == this->m_pData[iMiddle].m_iKey; iMiddle--)
                    ;
                Iterator it;
                it.m_iIndex = iMiddle + 1;
                it.m_poArray = this;
                return it;
            }
        }
        return this->End();
    }

    // Where an item with a_rItem's key goes: after the items with that key
    // (a_rbFound set), else where it would be. The name is made up.
    Iterator FindInsertPos(const T &a_rItem, TBOOL &a_rbFound)
    {
        a_rbFound = TFALSE;
        TINT iLow = 0;
        TINT iHigh = this->Size() - 1;
        while (iLow <= iHigh) {
            TINT iMiddle = (iLow + iHigh) / 2;
            TINT iResult = a_rItem.m_iKey - (*this)[iMiddle].m_iKey;
            if (iResult < 0) {
                iHigh = iMiddle - 1;
            } else if (iResult > 0) {
                iLow = iMiddle + 1;
            } else {
                for (iMiddle++; iMiddle <= iHigh && (*this)[iMiddle].m_iKey == a_rItem.m_iKey; iMiddle++)
                    ;
                a_rbFound = TTRUE;
                Iterator it;
                it.m_iIndex = iMiddle;
                it.m_poArray = this;
                return it;
            }
        }
        Iterator it;
        it.m_iIndex = iLow;
        it.m_poArray = this;
        return it;
    }

    // Opens a_iCount items of room at a_iIndex (made-up name).
    void MakeRoom(TINT a_iIndex, TINT a_iCount)
    {
        if (this->m_iNumElements + a_iCount > this->m_iNumAllocElements) {
            TINT iNewSize = this->m_iNumAllocElements + TArray<T>::TArrayMax(a_iCount, this->m_iGrowSize);
            T *pNewBuffer = new T[iNewSize];
            if (this->m_pData) {
                for (TINT i = 0; i < a_iIndex; i++)
                    pNewBuffer[i] = this->m_pData[i];
                for (TINT i = a_iIndex; i < this->m_iNumElements; i++)
                    pNewBuffer[i + a_iCount] = this->m_pData[i];
                delete[] this->m_pData;
            }
            this->m_iNumAllocElements = iNewSize;
            this->m_pData = pNewBuffer;
        } else if (a_iIndex < this->m_iNumElements) {
            for (TINT i = this->m_iNumElements - 1; i >= a_iIndex; i--)
                this->m_pData[i + a_iCount] = this->m_pData[i];
        }
        this->m_iNumElements += a_iCount;
    }

    void InsertBefore(const Iterator &a_rIt, const T &a_rItem)
    {
        MakeRoom(a_rIt.m_iIndex, 1);
        (*this)[a_rIt.m_iIndex] = a_rItem;
    }

    // Adds an item after the ones with the same key.
    void Insert(const T &a_rItem)
    {
        TBOOL bFound = TFALSE;
        Iterator it = FindInsertPos(a_rItem, bFound);
        InsertBefore(it, a_rItem);
    }
};

// The HUD's icon tables' items: a key and texture section names. Their
// empty constructor and destructor are needed: the destructor gives new[]
// its count word and delete[] its (empty) loop over the items, and the
// constructor makes the table constructor's new[] keep a branch that splits
// the HUD manager's constructor into blocks.
struct TUnk80195DE0Icon {
    TUnk80195DE0Icon() {}
    TUnk80195DE0Icon(TINT a_iKey) : m_iKey(a_iKey) {}
    TUnk80195DE0Icon(TINT a_iKey, const TCHAR *a_szName) : m_iKey(a_iKey), m_szName(a_szName) {}
    ~TUnk80195DE0Icon() {}

    TINT m_iKey;          // 0x0
    const TCHAR *m_szName; // 0x4
};

// A character's two texture section names (the second is its "bad" look).
struct TUnk80195DE0Names {
    TUnk80195DE0Names() {}
    TUnk80195DE0Names(const TCHAR *a_szName, const TCHAR *a_szName2) : m_szName(a_szName), m_szName2(a_szName2) {}

    const TCHAR *m_szName;  // 0x0
    const TCHAR *m_szName2; // 0x4
};

struct TUnk80195DE0Icon2 {
    TUnk80195DE0Icon2() {}
    TUnk80195DE0Icon2(TINT a_iKey, const TUnk80195DE0Names &a_rNames) : m_iKey(a_iKey), m_oNames(a_rNames) {}
    ~TUnk80195DE0Icon2() {}

    TINT m_iKey;                 // 0x0
    TUnk80195DE0Names m_oNames;  // 0x4
};

// The in-game HUD's manager (0x44 bytes, constructor fn_7F205A24, code in
// game/TUnk80195DE0.cpp; vtable lbl_800A37E8 after its data). AApplication
// creates it. Its two roots (0x24 and 0x28) hang under the GUI system's
// root element.
class TUnk80195DE0 : public TSingleton<TUnk80195DE0> {
public:
    // 13 instructions off (the order of the member stores and the GUI
    // system's load), so it keeps its label.
    TUnk80195DE0() __asm__("fn_7F205A24");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F20A58C");
    virtual ~TUnk80195DE0();
    // Fill the icon tables (not written yet).
    void Unk7F205DE8() __asm__("fn_7F205DE8");
    // Written, not matching (see docs/unit_notes.md).
    void Unk7F208C7C() __asm__("fn_7F208C7C");
    // TTRUE while a fly-through state is on.
    TBOOL Unk7F20A7EC();
    // Scales the HUD's root (0x24), and moves it.
    void Unk7F20A01C(TFLOAT a_fScale);
    void Unk7F20A088(TFLOAT a_fX, TFLOAT a_fY);
    // Texture sections of the HUD's icon tables (sorted by key): the name
    // in 0x4's table, and the first and second names in 0x14's.
    TUnk7F2AECAC *Unk7F20992C(TINT a_iKey) __asm__("fn_7F20992C");
    TUnk7F2AECAC *Unk7F209A9C(TINT a_iKey) __asm__("fn_7F209A9C");
    TUnk7F2AECAC *Unk7F209C0C(TINT a_iKey) __asm__("fn_7F209C0C");

    // 0x0: the singleton base
    TUnk80195DE0Table<TUnk80195DE0Icon> m_oUnk04;  // 0x4
    TUnk80195DE0Table<TUnk80195DE0Icon2> m_oUnk14; // 0x14
    TUnkGUIElement *m_pUnk24;        // 0x24: the HUD's root
    TUnkGUIElement *m_pUnk28;        // 0x28
    TFLOAT m_fUnk2C;                 // 0x2C: time to the next flash
    T2Array<TINT, 4> m_aiUnk30; // 0x30: each player's energy bar is flashing
};

// The HUD's colour and player-name helpers (code in game/TUnk80195DE0.cpp).
TINT Unk7F20A09C(TUINT32 a_uiColour, TUINT32 a_uiTarget, TUINT32 *a_puiOut, TINT a_iAlpha, TFLOAT a_fStep);
TINT Unk7F20A424(TUINT32 a_uiColour1, TUINT32 a_uiColour2, TINT a_iAlpha);
const TWCHAR *Unk7F20A47C(TINT a_iPlayer);
const TWCHAR *Unk7F20A504(TINT a_iPlayer);

#endif
