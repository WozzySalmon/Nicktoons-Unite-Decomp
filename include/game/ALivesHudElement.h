#ifndef GAME_ALIVESHUDELEMENT_H
#define GAME_ALIVESHUDELEMENT_H

#include "game/AHudElement.h"
#include "toshi/TEvent.h"
#include "toshi/TVector2.h"

class AHudLivesCounter;

// The HUD element built by ALivesHudElement::ALivesHudElement, with a listener and one GUI element.
class ALivesHudElement : public AHudElement {
public:
    ALivesHudElement(TVector2 a_vPosition, TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~ALivesHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    static TBOOL Draw();
    static void DrawCallback();
    void StartFades();
    void SetFadesRunning(TINT a_iFlag);
    void SetTargetAlphas(TFLOAT a_fValue);

    TGenericListener m_oListener;   // 0x18
    AHudLivesCounter *m_pElement;       // 0x2C
};

#endif
