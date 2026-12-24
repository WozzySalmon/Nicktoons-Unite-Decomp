#ifndef GAME_ADIALOGHUDELEMENT_H
#define GAME_ADIALOGHUDELEMENT_H

#include "game/AHudElement.h"

class TGUIWidget;

// A HUD element that shows a GUI dialog widget (0x1C bytes,
// game/ADialogHudElement.cpp): attaching it shows the dialog through the GUI
// system, and showing or hiding it sets the dialog's visible state (4).
// Nothing in the game makes one (its constructor was stripped).
class ADialogHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    // Stripped; the mask and the widget are guesses.
    TSTRIPPED ADialogHudElement(Mask a_eMask, TGUIWidget *a_pDialog);
    virtual ~ADialogHudElement();

    virtual void SetScreenPosition(TINT a_iX, TINT a_iY);
    virtual void GetDimensions(TINT &a_rWidth, TINT &a_rHeight);
    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();

    TGUIWidget *m_pDialog; // 0x18
};

#endif
