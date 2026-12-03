#ifndef GAME_TUNK7F018898_H
#define GAME_TUNK7F018898_H

#include "game/AHudElement.h"
#include "game/TUnk24.h"
#include "game/TUnkGUIElement.h"

class ANTCharEntity;

// A growable array of pointers, as in OpenBarnyard's T2Vector: the grow
// size, the number of elements, the capacity and the pointer. These copies
// are written by the HUD elements' own functions (fn_7F0192B0 etc.).
class TUnk7F018898Vector {
public:
    TINT m_iGrowSize;  // 0x0
    TINT m_iNum;       // 0x4
    TINT m_iCapacity;  // 0x8
    void **m_apItems;  // 0xC
};

// The HUD element showing floating scores and health bars over the four
// playable characters (fn_7F018898, vtable lbl_80046700). The base is
// TUnk7F017890; the derived class's data begins at 0x18.
class TUnk7F018898 : public AHudElement {
public:
    TUnk7F018898(TUINT32 a_uiUnk);
    virtual ~TUnk7F018898();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    virtual void Unk7F0181B0(TINT a_iUnk);
    // Shared with TUnk7F017890 and TUnk7F016E88, which call it by label.
    virtual void *Unk7F019BCC() __asm__("fn_7F019BCC");

    void Unk7F018998(TUnk24 a_oRecord) __asm__("fn_7F018998");
    void Unk7F019540(TINT a_iIndex);
    void Unk7F019610(const TWCHAR *a_wszText, const TCHAR *a_szFont, TINT a_iX, TINT a_iY,
                     TINT a_iZ, TINT a_iW);
    void Unk7F0199BC(TINT a_iIndex);
    void Unk7F0192B0(const TCHAR *a_szName, TINT a_iX, TINT a_iY);

    TINT m_iUnk18;                    // 0x18
    ANTCharEntity *m_pUnk1C;          // 0x1C
    TUnkGUIElement *m_pUnk20;         // 0x20
    TUnk7F018898Vector m_oVector24;   // 0x24
    TUnkGUIElement **m_apPair34;      // 0x34
    TUnk7F018898Vector m_oVector38;   // 0x38
    TINT m_iUnk48;                    // 0x48
    TUINT8 m_aUnk4C[0x24];            // 0x4C
    TINT m_iUnk70;                    // 0x70
    TINT m_iUnk74;                    // 0x74
    TINT m_iUnk78;                    // 0x78
};

#endif
