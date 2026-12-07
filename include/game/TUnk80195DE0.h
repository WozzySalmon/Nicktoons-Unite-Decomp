#ifndef GAME_TUNK80195DE0_H
#define GAME_TUNK80195DE0_H

#include "game/TUnkGUIElement.h"
#include "toshi/TArray.h"

class TUnk7F2AECAC;

// A TArray kept sorted by its items' m_iKey; Find gives the first item with
// the key (binary search, then back over the equal ones), or End().
template <class T>
class TUnk80195DE0Table : public TArray<T> {
public:
    typedef typename TArray<T>::Iterator Iterator;

    TUnk80195DE0Table(TINT a_iGrowSize, TINT a_iSize) : TArray<T>(a_iGrowSize, a_iSize) {}

    Iterator Find(const T &a_rKey)
    {
        TINT iLow = 0;
        TINT iHigh = this->Size() - 1;
        while (iLow <= iHigh) {
            TINT iMiddle = (iLow + iHigh) / 2;
            TINT iResult = a_rKey.m_iKey - (*this)[iMiddle].m_iKey;
            if (iResult < 0) {
                iHigh = iMiddle - 1;
            } else if (iResult > 0) {
                iLow = iMiddle + 1;
            } else {
                for (iMiddle--; iMiddle >= iLow && (*this)[iMiddle].m_iKey == a_rKey.m_iKey; iMiddle--)
                    ;
                Iterator it;
                it.m_iIndex = iMiddle + 1;
                it.m_poArray = this;
                return it;
            }
        }
        return this->End();
    }
};

// The HUD's icon tables' items: a key and texture section names.
struct TUnk80195DE0Icon {
    TINT m_iKey;          // 0x0
    const TCHAR *m_szName; // 0x4
};

struct TUnk80195DE0Icon2 {
    TINT m_iKey;           // 0x0
    const TCHAR *m_szName;  // 0x4
    const TCHAR *m_szName2; // 0x8
};

// The object in lbl_80195DE0 (0x44 bytes, vtable at 0x40). AApplication
// declares it locally; the front-end HUD code reaches the root GUI element
// through its 0x4.
class TUnk80195DE0 {
public:
    TUnk80195DE0() __asm__("fn_7F205A24");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F20A58C");
    virtual ~TUnk80195DE0();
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

    TUINT8 m_aUnk00[0x4];                         // 0x0
    TUnk80195DE0Table<TUnk80195DE0Icon> m_oUnk04;  // 0x4
    TUnk80195DE0Table<TUnk80195DE0Icon2> m_oUnk14; // 0x14
    TUnkGUIElement *m_pUnk24;        // 0x24: the HUD's root
    TUnkGUIElement *m_pUnk28;        // 0x28
    TFLOAT m_fUnk2C;                 // 0x2C: time to the next flash
    TINT m_aiUnk30[4];               // 0x30: each player's energy bar is flashing

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195DE0 *GetSingleton() { return ms_pSingleton; }
    static TUnk80195DE0 *ms_pSingleton __asm__("lbl_80195DE0");
};

#endif
