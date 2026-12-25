#ifndef GAME_AGUIHIGHLIGHTBAR_H
#define GAME_AGUIHIGHLIGHTBAR_H

#include "game/T2GUIElement.h"
#include "game/AGUIFrame.h"

// The menu's highlight-bar object (AGUIHighlightBar::AGUIHighlightBar, code in
// game/AGUIHighlightBar.cpp), a GUI element: the
// movies screen scales it through its transform at 0xC.
class AGUIHighlightBar : public AGUIFrame {
public:
    AGUIHighlightBar(TUINT32 a_uiColour, TINT a_iUnk);
    virtual ~AGUIHighlightBar();

    // Ticks the entries and gives the selected one the buttons pressed
    // (a_piButtons: the bits, then the pointer's position as two floats);
    // returns what the entry did with them (0: nothing). Bit 0x40 selects
    // the entry under the pointer, bits 1 and 2 move to the next or the
    // previous enabled entry.
    TINT Update(TFLOAT a_fDeltaTime, TINT *a_piButtons);
    // Adds an entry at the end of the ring.
    void AddEntry(AGUIMenuEntry *a_pEntry);
    // Stacks the entries downwards from a_fTop (each takes its height and
    // its Unk17/Unk18 margins), sizes the bar to them (its width a_fWidth
    // unless that is -1; its height the stack plus a_fUnk and a_fTop) and
    // selects the first.
    void LayOut(TFLOAT a_fUnk, TFLOAT a_fTop, TFLOAT a_fWidth);
    // Selects an entry (TNULL: none).
    void SelectEntry(AGUIMenuEntry *a_pEntry);
    // The selected entry's number (-1: none).
    TINT GetSelectedIndex();
    void SetShown(TINT a_bOn) __asm__("SetShown__9AGUIFramei");
    void SetGlowAlpha(TFLOAT a_fUnk) __asm__("SetGlowAlpha__9AGUIFramef");
    void SetTextAlpha(TFLOAT a_fUnk) __asm__("SetTextAlpha__9AGUIFramef");

    AGUIMenuEntry *m_pFirst; // 0xB4: the first entry
    AGUIMenuEntry *m_pSelected; // 0xB8: the selected entry
    TINT m_iMoveToTop;          // 0xBC: 1: the selected entry is moved to the top
};

#endif
