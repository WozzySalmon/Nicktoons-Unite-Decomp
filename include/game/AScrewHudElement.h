#ifndef GAME_ASCREWHUDELEMENT_H
#define GAME_ASCREWHUDELEMENT_H

#include "game/AHudElement.h"
#include "toshi/TEvent.h"

class AGUIMaterialPicture;

// "ScrewBit"/"WireBit": the HUD element with seven GUI elements and a
// listener, whose constructor is AScrewHudElement::AScrewHudElement.
class AScrewHudElement : public AHudElement {
public:
    AScrewHudElement();
    virtual ~AScrewHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    static TBOOL Draw();
    static void DrawCallback();
    void AttachElements();
    void AttachText();
    void StartFades();
    void SetFadesRunning(TINT a_iRunning);
    void SetTargetAlphas(TFLOAT a_fAlpha);
    void SetAlphaSpeeds(TFLOAT a_fAlphaSpeeds);
    void SetAlphaDelays(TFLOAT a_fAlphaDelays);

    TGenericListener m_oListener;   // 0x18
    AGUIMaterialPicture *m_apScrews[6]; // 0x2C..0x40
    AGUIMaterialPicture *m_pWire;      // 0x44
};

#endif
