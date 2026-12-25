#ifndef GAME_ABARHUDELEMENT_H
#define GAME_ABARHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/ALetterBoxHudElement.h"
#include "game/APlayerEntity.h"
#include "game/AFrontEndMovieState.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"
#include "toshi/TVector4.h"

// The health bar HUD element (0xB4 bytes). The parent is AHudElement; the
// listener at 0x24 watches the GUI redraw event, and the two rectangles and
// the four colours at 0x8C..0x9C are the bar and its background. Only the
// slots that differ from AHudElement's vtable are overridden. The code is in
// src/game/ABarHudElement.cpp (was game/TUnk7F015BD8.cpp).
class ABarHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    ABarHudElement();
    virtual ~ABarHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void SetCentreX(TFLOAT a_fValue);
    void SetY(TFLOAT a_fValue);
    void SetBarScaleX(TFLOAT a_fValue);
    void SetBarScaleY(TFLOAT a_fValue);
    void SetFrameScaleX(TFLOAT a_fValue);
    void SetFrameScaleY(TFLOAT a_fValue);
    void SetFrameColour(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4);
    void SetBarColour(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4);
    void ResetFrameColour();
    void ResetBarColour();
    void ResetColours();
    void SetFlashing(TINT a_iValue);
    void UpdateFlash();
    void UpdateFadeOut();
    void SetShown(TINT a_iValue);
    static TBOOL DrawCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL Draw(void *a_pOwner, TINT *a_pData);
    TFLOAT GetScreenX();
    TFLOAT GetScreenY();
    void UpdateScale();
    void CheckLowLife();

    TFLOAT m_fX;             // 0x18
    TFLOAT m_fY;             // 0x1C
    TINT m_iFlashing;               // 0x20
    TGenericListener m_oListener; // 0x24
    TUINT8 m_aUnk38[4];          // 0x38
    TGUIRectangle m_oFrameRect;     // 0x3C
    TGUIRectangle m_oFillRect;     // 0x4C
    TINT m_iFrameBaseHeight;               // 0x5C
    TINT m_iBarBaseHeight;               // 0x60
    TINT m_iFrameBaseWidth;               // 0x64
    TINT m_iBarBaseWidth;               // 0x68
    TINT m_iFrameHeight;               // 0x6C
    TINT m_iBarHeight;               // 0x70
    TINT m_iFrameWidth;               // 0x74
    TINT m_iBarWidth;               // 0x78
    TFLOAT m_fFrameWidthScale;             // 0x7C
    TFLOAT m_fBarWidthScale;             // 0x80
    TFLOAT m_fFrameHeightScale;             // 0x84
    TFLOAT m_fBarHeightScale;             // 0x88
    TGUIColour m_oFrameColour;      // 0x8C
    TGUIColour m_oFillColour;      // 0x90
    TGUIColour m_oFrameStartColour;      // 0x94
    TGUIColour m_oFillStartColour;      // 0x98
    TINT m_iFadingOut;               // 0x9C
    TFLOAT m_fFadeDelay;             // 0xA0
    TFLOAT m_fShownTime;             // 0xA4
    TINT m_iShown;               // 0xA8
    APlayerEntity *m_pPlayer;    // 0xAC
    TFLOAT m_fDistanceScale;             // 0xB0
};

// The flag at ABarHudOrder::ms_iValue (which bar is greater than the other).
class ABarHudOrder {
public:
    static TINT ms_iValue __asm__("_12ABarHudOrder.ms_iValue");
};

#endif
