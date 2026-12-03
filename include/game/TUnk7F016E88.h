#ifndef GAME_TUNK7F016E88_H
#define GAME_TUNK7F016E88_H

#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F018898.h"
#include "game/TUnk7F20DA24.h"
#include "toshi/Defines.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TVector2.h"

class ANTCharEntity;
class TUnk7F038C88;

// The rectangle the bar sits in (16 bytes): TGUIRectangle's fields, but the
// original copies it as a plain structure.
struct TUnk7F016E88Rect {
    TUnk7F016E88Rect() : m_iX(0), m_iY(0), m_iWidth(0), m_iHeight(0) {}
    TINT m_iX;
    TINT m_iY;
    TINT m_iWidth;
    TINT m_iHeight;
};

// The two-bar boss walk-bar (0xB8 bytes, constructor fn_7F016E88, vtable
// lbl_800464F8; code in game/Unk7F016E88.cpp). It derives from
// TUnk7F018898 (0x7C bytes, the score-label element) and shows a
// background picture ("WalkerBackground") and a bar ("WalkerBar") that it
// scales by the boss's health. Its child classes only change the destructor.
class TUnk7F016E88 : public TUnk7F018898 {
public:
    TUnk7F016E88(void *a_pUnk) __asm__("fn_7F016E88");
    virtual ~TUnk7F016E88();

    virtual TBOOL OnAttach() __asm__("fn_7F016F84");                   // slot 6
    virtual void OnDetach() __asm__("fn_7F017338");                    // slot 7
    virtual TBOOL Show() __asm__("fn_7F0173F8");                       // slot 8
    virtual void Hide() __asm__("fn_7F017418");                        // slot 9
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0175A8");   // slot 10
    // Slot 12 (the parent's Unk7F0181B0): shows or hides both pictures.
    virtual void Unk7F0181B0(TINT a_iUnk) __asm__("fn_7F017438");
    // Slot 13 is the parent's Unk7F019BCC.
    // Slot 14: the parent's record setter, by value.
    virtual void Unk14(TUnk24 a_oRecord) __asm__("fn_7F0177E0");
    // Slots 15 and 16 set the colour index of the bar and the background.
    virtual void Unk15(TINT a_iColour) __asm__("fn_7F016F5C");
    virtual void Unk16(TINT a_iColour) __asm__("fn_7F016F70");
    // Slot 17 sets the rectangle the bar sits in.
    virtual void Unk17(const TUnk7F016E88Rect &a_rRect) __asm__("fn_7F017868");

    // The old name of slot 12 (AFriendEntity calls it).
    void Unk7F017438(TINT a_iUnk) TSTRIPPED;

    // Scales the bar to a_fFraction of its length (fn_7F017674).
    void Unk7F017674(TFLOAT a_fFraction) __asm__("fn_7F017674");

    ANTCharEntity *m_pUnk7C;     // 0x7C
    TUnk7F038C88 *m_pUnk80;      // 0x80: the bar
    TUnk7F038C88 *m_pUnk84;      // 0x84: the background
    TUINT32 m_uiUnk88;           // 0x88: the bar's colour index
    TINT m_iUnk8C;              // 0x8C: the background's colour index
    TVector2 m_vUnk90;           // 0x90
    TFLOAT m_fUnk98;             // 0x98
    TFLOAT m_fUnk9C;             // 0x9C
    TFLOAT m_fUnkA0;             // 0xA0
    TINT m_iUnkA4;               // 0xA4: not used here
    TUnk7F016E88Rect m_oRectA8;     // 0xA8
};

inline void TUnk7F016E88::Unk7F017438(TINT a_iUnk) { Unk7F0181B0(a_iUnk); }

#endif
