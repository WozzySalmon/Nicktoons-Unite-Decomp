#ifndef GAME_ACAMERA_H
#define GAME_ACAMERA_H

#include "game/AHudElement.h"
#include "game/ASandyHudBar.h"
#include "game/AWalkerBossBar.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "game/T2GUIElement.h"
#include "game/AGameplayData.h"
#include "toshi/TEvent.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"
#include "toshi/TVector2.h"
#include "toshi/TPlane.h"
#include "toshi/TMath.h"
#include "game/ArcCosine.h"
#include "game/T2GUITransformFunctions.h"
#include "game/T2GUIElementAlpha.h"
#include "game/T2GUITextBoxFixedSize.h"
#include "game/AScreenConversion.h"
#include "game/ACameraCollisionEdge.h"

extern TFLOAT g_fDefaultFOV;

// A camera: its view (CameraMatrix at 0x10: the matrix, the shake matrix
// and the projection settings, as in de Blob's ACamera) and the six planes
// of the frustum it was last rendered with (0xB0).
class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    ACamera();
    virtual ~ACamera();

    void LookAtPoint(const TVector4 &a_rcEye, const TVector4 &a_rcTarget);
    void LookAtDirection(const TVector4 &a_rcVec);
    // The rotations of the look direction, as in de Blob's ACamera.
    void RotateAroundWorldUp(TFLOAT a_fRotation);
    void RotateAroundRight(TFLOAT a_fRotation, TFLOAT a_fLimit);
    void RotateAroundAxis(const TVector4 &a_rcAxis, TFLOAT a_fRotation);
    void SetMatrix(const TMatrix44 &a_rcMatrix);
    void SetShakeMatrix(const TMatrix44 &a_rcShakeMatrix);
    // Copies (at most 6 of) the world planes the camera was rendered with.
    void SetViewPlanes(const TPlane *a_pPlanes, TINT a_iNumPlanes);
    // TRUE when the point is on the inner side of all six view planes.
    TBOOL IsPointInsideFrustum(const TVector4 &a_rcPoint);
    // Stand-ins for stripped members: one whose 0.0f follows the
    // constructor's constants, and four whose constants (1.0f; 1.0f; 1.0f and
    // 0.5f; 1.0f and 0.5f) sit between RotateAroundAxis's and
    // IsPointInsideFrustum's.
    static TFLOAT UnkStripped0() TSTRIPPED;
    static TFLOAT UnkStripped1() TSTRIPPED;
    static TFLOAT UnkStripped2() TSTRIPPED;
    static TFLOAT UnkStripped3(TFLOAT a_fValue) TSTRIPPED;
    static TFLOAT UnkStripped4(TFLOAT a_fValue) TSTRIPPED;

    // The camera's view (0x94 bytes). The matrix rows are right, up,
    // forward and translation.
    struct CameraMatrix {
        // Inlined into ACamera's constructor before the planes are built
        // (de Blob does this in ACamera::ResetCameraMatrix instead).
        CameraMatrix()
        {
            m_mMatrix = TMatrix44::IDENTITY;
            m_mShakeMatrix = TMatrix44::IDENTITY;
            m_fNear = 1.0f;
            m_fFar = 200.0f;
            m_fFOV = g_fDefaultFOV;
            m_fProjectionCentreX = 0.5f;
            m_fProjectionCentreY = 0.5f;
        }

        TMatrix44 m_mMatrix;          // 0x00
        TMatrix44 m_mShakeMatrix;     // 0x40
        TFLOAT m_fNear;               // 0x80
        TFLOAT m_fFar;                // 0x84
        TFLOAT m_fFOV;                // 0x88
        TFLOAT m_fProjectionCentreX;  // 0x8C
        TFLOAT m_fProjectionCentreY;  // 0x90
    };

    // Inline (TSTRIPPED: ACamera's unit has no out-of-line copy).
    TMatrix44 &GetMatrix() TSTRIPPED;
    // The translation row (the AI network editor moves its camera with it).
    void SetTranslation(const TVector4 &a_rcTranslation) TSTRIPPED;

    TUINT8 m_aUnk04[0xC];   // 0x4..0xF
    CameraMatrix m_oMatrix; // 0x10
    TUINT8 m_aUnkA4[0xC];   // 0xA4..0xAF
    TPlane m_aViewPlanes[6]; // 0xB0: the frustum planes (SetViewPlanes)
};

inline TMatrix44 &ACamera::GetMatrix()
{
    return m_oMatrix.m_mMatrix;
}

inline void ACamera::SetTranslation(const TVector4 &a_rcTranslation)
{
    GetMatrix().GetTranslation() = a_rcTranslation;
}

extern TVector4 s_oCameraDirection;
extern TVector4 s_afCameraTuning;

// The GUI elements the HUD elements below allocate. Their constructors are
// in other units; the sizes are the ones those constructors allocate.
class AGUIMaterialPicture : public AGUIFaderView {
public:
    AGUIMaterialPicture(const TCHAR *a_szName) __asm__("__19AGUIMaterialPicturePCc");
    void StartFade() __asm__("StartFade__9AGUIFader");
    TUINT8 m_aUnk98[0x124 - 0x98];
};
// Two floats passed by value to the HUD element constructors below (a
// position and a size; the callers copy it word by word, so it has no
// constructors of its own).
struct AHudPair {
    AHudPair() {}
    AHudPair(TFLOAT a_fX, TFLOAT a_fY) : x(a_fX), y(a_fY) {}
    AHudPair(const AHudPair &a_rcOther) { *this = a_rcOther; }
    TFLOAT x;
    TFLOAT y;
};

class ACharacterHud : public T2GUIElement {
public:
    ACharacterHud(TINT a_i0, AHudPair a_oSize, TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2,
                 TINT a_i4, TINT a_i5, TINT a_i6) __asm__("__13ACharacterHudP13APlayerEntityG8TVector2fffiii");
    void ShowWeapon() __asm__("ShowWeapon__13ACharacterHud");
    void ShowWeaponHeld() __asm__("ShowWeaponHeld__13ACharacterHud");
    void ReleaseWeapon() __asm__("ReleaseWeapon__13ACharacterHud");
    void ShowCharacter() __asm__("ShowCharacter__13ACharacterHud");
    void StartFades() __asm__("StartFades__13ACharacterHud");
    void SetFadesRunning(TINT a_iFlag) __asm__("SetFadesRunning__13ACharacterHudi");
    void SetTargetAlphas(TFLOAT a_fValue) __asm__("SetTargetAlphas__13ACharacterHudf");
    void SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot) __asm__("SetWeaponAttachment__13ACharacterHudii");
    void SetWeaponScale(TFLOAT a_fScale) __asm__("SetWeaponScale__13ACharacterHudf");
    // Refreshes the element from its player's id (0x4C->0x314).
    void UpdateName() __asm__("UpdateName__13ACharacterHud");
    TUINT8 m_aUnk4C[0xC];  // 0x4C..0x57
    TINT m_iHealthIcon;     // 0x58
    TUINT8 m_aUnk5C[0x8];  // 0x5C..0x63
    TINT m_iWeaponIcon;     // 0x64
    TUINT8 m_aUnk68[0x80 - 0x68]; // 0x68..0x7F
};
class AHudLivesCounter : public AGUIFaderView {
public:
    AHudLivesCounter();
    void StartFades() __asm__("StartFades__16AHudLivesCounter");
    void SetTextColour(TUINT32 a_uiColour) __asm__("SetTextColour__16AHudLivesCounterUl");
    void SetFadesRunning(TINT a_iFlag) __asm__("SetFadesRunning__16AHudLivesCounteri");
    void SetTargetAlpha(TFLOAT a_fValue) __asm__("SetTargetAlpha__16AHudLivesCounterf");
    TUINT8 m_aUnk98[0x118 - 0x98];
};
// The text object embedded at the overlay-shadow element's 0xB8 (0x64
// bytes, T2GUITextBox in game/AGUIFadingText.h); only the fields this unit
// writes are declared.
class T2GUITextBoxView {
public:
    TUINT8 m_aUnk00[0x3C];
    TUINT32 m_uiColour; // 0x3C
    TUINT8 m_aUnk40[0xC];
    const TWCHAR *m_wszText; // 0x4C
    TUINT8 m_aUnk50[0xC];
    TINT m_iUnk5C;      // 0x5C
    TUINT8 m_aUnk60[0x4];
};

class AGUIFadingText : public T2GUIElement {
public:
    AGUIFadingText() __asm__("__14AGUIFadingText");
    virtual void GetDimensions(TFLOAT &a_rX, TFLOAT &a_rY) __asm__("GetDimensions__14AGUIFadingTextRfT1");
    // Sets the font, the text and the scale.
    void SetUpText(TINT a_iFont, const TWCHAR *a_wszText, TFLOAT a_fScale);

    TUINT8 m_aUnk4C[0x14];      // 0x4C..0x5F
    T2GUIElement *m_pUnk60;   // 0x60
    TUINT8 m_aUnk64[0xC];       // 0x64..0x6F
    TVector4 m_vUnk70;          // 0x70
    TVector4 m_vUnk80;          // 0x80
    TUINT8 m_aUnk90[0x28];      // 0x90..0xB7
    T2GUITextBoxView m_oText;   // 0xB8..0x11B
};
// A stand-in of the menu picture (game/AGUIPicture.h has the real class);
// left out when that header came first.
#ifndef GAME_AGUIPICTURE_H
class AGUIPicture : public AGUIFaderView {
public:
    AGUIPicture() __asm__("__11AGUIPicture");
    // Set the size and the texture section of the picture (AGUIPicture::SetSize,
    // AGUIPicture::SetSection); the picture is the T2GUIRectangle member at 0x58.
    void SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("SetSize__11AGUIPictureff");
    void SetSection(class T2GUITextureSection *a_pSection) __asm__("SetSection__11AGUIPictureP19T2GUITextureSection");
    class T2GUIRectangle *GetPicture() { return (class T2GUIRectangle *)((TUINT8 *)this + 0x58); }
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void UpdateEntry();
    virtual void HandleButtons();
    // Slot 16: AGUIMenuEntry::SetEnabled.
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void HasText(TINT a_iUnk);
    TUINT8 m_aUnk98[0xC8 - 0x98];
};
#endif

// The GUI manager whose root element is at 0x24.
#include "game/AInGameHud.h"

// "Plankton" (the string in this unit): the walk-bar derived class whose
// constructor is APlanktonWalkBar::APlanktonWalkBar. It changes only its destructor.
class APlanktonWalkBar : public AWalkBarHudElement {
public:
    APlanktonWalkBar(void *a_pUnk);
    virtual ~APlanktonWalkBar();
};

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
    void SetFadesRunning(TINT a_iUnk);
    void SetTargetAlphas(TFLOAT a_fUnk);
    void SetAlphaSpeeds(TFLOAT a_fUnk);
    void SetAlphaDelays(TFLOAT a_fUnk);

    TGenericListener m_oListener;   // 0x18
    AGUIMaterialPicture *m_apScrews[6]; // 0x2C..0x40
    AGUIMaterialPicture *m_pWire;      // 0x44
};

// The single-GUI-element HUD element built by ACharacterHudElement::ACharacterHudElement.
class ACharacterHudElement : public AHudElement {
public:
    ACharacterHudElement(TINT a_i0, AHudPair a_oPos, AHudPair a_oSize,
                 TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6);
    virtual ~ACharacterHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void ShowWeaponPicture();
    void ShowWeaponPictureHeld();
    void ReleaseWeaponPicture();
    void ShowCharacterPicture();
    void StartFades();
    // These wrappers leave r4/f1 for the GUI call (ANickToonsWorldState
    // passes a flag or a float).
    void SetFadesRunning(TINT a_iFlag);
    void SetTargetAlphas(TFLOAT a_fValue);
    void SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot);
    void SetWeaponScale(TFLOAT a_fScale);
    TINT GetWeaponIcon();
    TINT GetHealthIcon();

    ACharacterHud *m_pElement; // 0x18
};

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

// The rectangles the overlay-shadow element keeps its two parts inside
// (ints at 0x8..0x14; PlaceArrow passes their widths and heights).
class AMarkerBounds {
public:
    TFLOAT GetWidth() const { return m_iRight - m_iLeft; }
    TFLOAT GetHeight() const { return m_iBottom - m_iTop; }

    TUINT8 m_aUnk00[8]; // 0x0
    TINT m_iLeft;      // 0x8
    TINT m_iTop;      // 0xC
    TINT m_iRight;      // 0x10
    TINT m_iBottom;      // 0x14
};

// The overlay-shadow HUD element built by APlayerMarkerHudElement::APlayerMarkerHudElement.
class APlayerMarkerHudElement : public AHudElement {
public:
    APlayerMarkerHudElement(TINT a_iUnk);
    virtual ~APlayerMarkerHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void ShowMarker(TINT a_iUnk);
    void StartFadeOut(TINT a_iUnk, TFLOAT a_fUnk);
    void UpdateFadeOut(TFLOAT a_fDeltaTime);
    void SetTextX(TINT a_iUnk);
    void SetTextY(TINT a_iUnk);
    TINT IsMarkerShown();
    // Shows a_wszText, sized to the font at 0x58.
    void SetMarkerText(const TWCHAR *a_wszText);
    // The character's head position on screen, scaled to the GUI's size
    // (returned by value: r3 is the result, r4 this).
    AHudPair GetHeadScreenPosition();
    void FlashText();
    // Stand-in for a stripped member whose two element names and int-to-float
    // conversion constant stay in .rodata after FlashText's constants.
    static TFLOAT UnkStripped(const TCHAR **a_ppTop, const TCHAR **a_ppBottom, TINT a_iValue) TSTRIPPED;
    void ShowText(TINT a_iUnk);
    void ShowArrow(TINT a_iUnk);
    void PlaceArrow(TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2);
    void SetArrowOpacity(TFLOAT a_fUnk);
    void UpdateBob(TINT &a_rValue, TFLOAT a_fUnk);
    TBOOL ClampToScreenX(TINT *a_pValue, TINT a_iUnk);
    TBOOL ClampToScreenY(TINT *a_pValue, TINT a_iUnk);

    TINT m_iFadingOut;                // 0x18
    TFLOAT m_fFadeOutDelay;              // 0x1C
    TFLOAT m_fHeightScale;              // 0x20
    TINT m_iCharacter;                // 0x24
    AGUIFadingText *m_pText;   // 0x28
    TINT m_iMarkerShown;                // 0x2C
    TINT m_iTextShown;                // 0x30
    TINT m_iArrowShown;                // 0x34
    TINT m_iUnk38;                // 0x38
    AMarkerBounds *m_pArrowRect;   // 0x3C: set by the owner
    AMarkerBounds *m_pSecondArrowRect;   // 0x40
    AGUIPicture *m_pPicture1;  // 0x44
    AGUIPicture *m_pPicture2;  // 0x48
    const TINT *m_piArrowLayout;        // 0x4C: [0] an offset, [2] the scroll limit
    TINT m_iBobDirection;                // 0x50
    TINT m_iBobOffset;                // 0x54
    class ALargeFont *m_pFont; // 0x58
};

// "Vlad": the walk-bar derived class built by AVladWalkBar::AVladWalkBar.
class AVladWalkBar : public AWalkBarHudElement {
public:
    AVladWalkBar(void *a_pUnk);
    virtual ~AVladWalkBar();
};


#endif
