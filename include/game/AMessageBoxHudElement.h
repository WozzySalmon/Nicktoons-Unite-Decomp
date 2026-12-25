#ifndef GAME_AMESSAGEBOXHUDELEMENT_H
#define GAME_AMESSAGEBOXHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUIPolygon.h"
#include "toshi/TColor.h"
#include "toshi/TEvent.h"
#include "toshi/TVector2.h"

class T2GUITextureSection;
class AMenuFont;

// One of the eight metal pieces of the message box's frame (0x48 bytes):
// a picture made from a texture section, its offset in the box, and the
// corners of the texture it shows (used when m_iUnk14 is 0).
// The 2D vectors are set and copied by assignment (word copies; TVector2's
// copy constructor would copy them as floats). The pieces are passed by
// value, and their copies are inlined: operator= comes before the copy
// constructor (GCC 2.95 doesn't inline a member into an inline function
// defined before it).
struct AMessageBoxPiece {
    AMessageBoxPiece() : m_pElement(TNULL), m_pSection(TNULL), m_fAngle(0.0f)
    {
        m_vOffset = TVector2::VEC_ZERO;
        m_iWholeSection = 1;
        m_vCorner = TVector2::VEC_ZERO;
        m_vUnk20 = TVector2::VEC_ZERO;
        m_vUnk28 = TVector2::VEC_ZERO;
        m_vUnk30 = TVector2::VEC_ZERO;
        m_vSize = TVector2::VEC_ZERO;
        m_fSectionWidth = 0.0f;
    }
    AMessageBoxPiece &operator=(const AMessageBoxPiece &a_rOther)
    {
        m_pElement = a_rOther.m_pElement;
        m_pSection = a_rOther.m_pSection;
        m_fAngle = a_rOther.m_fAngle;
        m_vOffset = a_rOther.m_vOffset;
        m_iWholeSection = a_rOther.m_iWholeSection;
        m_vCorner = a_rOther.m_vCorner;
        m_vUnk20 = a_rOther.m_vUnk20;
        m_vUnk28 = a_rOther.m_vUnk28;
        m_vUnk30 = a_rOther.m_vUnk30;
        m_uiColour = a_rOther.m_uiColour;
        m_vSize = a_rOther.m_vSize;
        m_fSectionWidth = a_rOther.m_fSectionWidth;
        return *this;
    }
    AMessageBoxPiece(const AMessageBoxPiece &a_rOther) { *this = a_rOther; }

    AGUIPicture *m_pElement;  // 0x00
    T2GUITextureSection *m_pSection;  // 0x04
    TFLOAT m_fAngle;           // 0x08: the angle (the layout sets it)
    TVector2 m_vOffset;         // 0x0C: the offset in the box
    TINT m_iWholeSection;             // 0x14: 1: the whole section; 0: the corners below
    TVector2 m_vCorner;         // 0x18: the texture's corners
    TVector2 m_vUnk20;         // 0x20
    TVector2 m_vUnk28;         // 0x28
    TVector2 m_vUnk30;         // 0x30
    TUINT32 m_uiColour;         // 0x38: a colour, not set here
    TVector2 m_vSize;         // 0x3C: the picture's size
    TFLOAT m_fSectionWidth;           // 0x44: the section's width
};

// The message box's background (0x54 bytes): the same fields for a plain
// GUI element ("textboxback"), and two more. Its copy constructor is
// defined after its users, so they call it (0x7F2180E8, written out of line
// after the unit's static initialiser).
struct AMessageBoxBack {
    AMessageBoxBack() : m_pElement(TNULL), m_pSection(TNULL), m_fRotation(0.0f)
    {
        m_vPosition = TVector2::VEC_ZERO;
        m_iUnk14 = 1;
        m_vUnk18 = TVector2::VEC_ZERO;
        m_vUnk20 = TVector2::VEC_ZERO;
        m_vUnk28 = TVector2::VEC_ZERO;
        m_vUnk30 = TVector2::VEC_ZERO;
        m_vUnk3C = TVector2::VEC_ZERO;
        m_fWidth = 0.0f;
        m_vUnk48 = TVector2::VEC_ZERO;
        m_fUnk50 = 0.0f;
    }
    AMessageBoxBack &operator=(const AMessageBoxBack &a_rOther)
    {
        m_pElement = a_rOther.m_pElement;
        m_pSection = a_rOther.m_pSection;
        m_fRotation = a_rOther.m_fRotation;
        m_vPosition = a_rOther.m_vPosition;
        m_iUnk14 = a_rOther.m_iUnk14;
        m_vUnk18 = a_rOther.m_vUnk18;
        m_vUnk20 = a_rOther.m_vUnk20;
        m_vUnk28 = a_rOther.m_vUnk28;
        m_vUnk30 = a_rOther.m_vUnk30;
        m_uiColour = a_rOther.m_uiColour;
        m_vUnk3C = a_rOther.m_vUnk3C;
        m_fWidth = a_rOther.m_fWidth;
        m_vUnk48 = a_rOther.m_vUnk48;
        m_fUnk50 = a_rOther.m_fUnk50;
        return *this;
    }
    // Defined at the end of game/AMessageBoxHudElement.cpp, after its users.
    AMessageBoxBack(const AMessageBoxBack &a_rOther);

    T2GUIPolygon *m_pElement;  // 0x00
    T2GUITextureSection *m_pSection;  // 0x04
    TFLOAT m_fRotation;           // 0x08
    TVector2 m_vPosition;         // 0x0C
    TINT m_iUnk14;             // 0x14
    TVector2 m_vUnk18;         // 0x18
    TVector2 m_vUnk20;         // 0x20
    TVector2 m_vUnk28;         // 0x28
    TVector2 m_vUnk30;         // 0x30
    TUINT32 m_uiColour;         // 0x38: the background's colour
    TVector2 m_vUnk3C;         // 0x3C
    TFLOAT m_fWidth;           // 0x44
    TVector2 m_vUnk48;         // 0x48
    TFLOAT m_fUnk50;           // 0x50
};

// The background and the frame of the message box (0x294 bytes): four
// "metalbar" pieces and four "metalcorner" pieces.
struct TUnk7F215A70Frame {
    // Defined at the end of game/AMessageBoxHudElement.cpp, after the background's
    // copy constructor: the message box's constructor calls it, and it is
    // written out of line after that copy constructor (0x7F218198).
    TUnk7F215A70Frame();

    AMessageBoxBack m_oBack;      // 0x000
    AMessageBoxPiece m_oBar0;     // 0x054
    AMessageBoxPiece m_oBar1;     // 0x09C
    AMessageBoxPiece m_oBar2;     // 0x0E4
    AMessageBoxPiece m_oBar3;     // 0x12C
    AMessageBoxPiece m_oCorner0;  // 0x174
    AMessageBoxPiece m_oCorner1;  // 0x1BC
    AMessageBoxPiece m_oCorner2;  // 0x204
    AMessageBoxPiece m_oCorner3;  // 0x24C
};

// The message box (0x2F8 bytes, vtable at 0x800A4BD0; code in
// game/AMessageBoxHudElement.cpp): a HUD element that shows a title and a text over
// a framed background. AGameState makes one and shows its messages in it.
class AMessageBoxHudElement : public AHudElement {
public:
    AMessageBoxHudElement();
    virtual ~AMessageBoxHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    // Gets the frame's texture sections.
    void FindSections();
    // Builds the box: the title, the text, the background and the frame.
    void Create(const TWCHAR *a_wszTitle, const TWCHAR *a_wszText, TINT a_iUnk);
    // The text's and the background's colours (inline; the unit that has
    // the vtable would otherwise write a copy of it).
    void SetColours(TColor a_oText, TColor a_oBack) TSTRIPPED;
    void SetVisible(TBOOL a_bVisible);
    void ShowBox(TBOOL a_bVisible);
    void CreatePiece(AMessageBoxPiece *a_pPiece);
    void CreateBack(AMessageBoxBack *a_pBack);
    void LayOutFrame();
    void ScalePiece(AMessageBoxPiece *a_pPiece, TFLOAT a_fScale);
    void AttachPiece(AMessageBoxPiece a_oPiece);
    void AttachBack(AMessageBoxBack a_oBack);
    void PlacePiece(AMessageBoxPiece a_oPiece);
    void PlaceBack(AMessageBoxBack a_oBack);
    void SetBoxText(const TWCHAR *a_wszText);
    void SetText(const TWCHAR *a_wszText, TINT a_iPriority);
    void SetPieceUVs(AMessageBoxPiece &a_rPiece);
    void UpdateTitleSize();

    static TBOOL EventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL OnEvent(void *a_pOwner, void *a_pData);
    // Attaches an element to the frame's first corner piece (the world
    // state's 0xB4 element).
    void AttachToCorner(T2GUIElement *a_pElement);

    TGenericListener m_oListener;   // 0x18
    TINT m_iShown;                  // 0x2C: what SetVisible was last given
    TUnk7F215A70Frame m_oFrame;     // 0x30
    AMenuFont *m_pFont2C4;       // 0x2C4: the title's font
    AMenuFont *m_pFont2C8;       // 0x2C8: the text's font
    TINT m_iUnk2CC;                 // 0x2CC
    AGUIText *m_pTitle;         // 0x2D0
    AGUIText *m_pText;          // 0x2D4
    TFLOAT m_fTitleWidth;           // 0x2D8
    TFLOAT m_fTitleHeight;          // 0x2DC
    TFLOAT m_fTitleX;               // 0x2E0
    TFLOAT m_fTitleY;               // 0x2E4
    TINT m_iUnk2E8;                 // 0x2E8
    TUINT32 m_uiTextColour;         // 0x2EC
    TFLOAT m_fWidth;                // 0x2F0
    TFLOAT m_fTextY;               // 0x2F4
};

inline void AMessageBoxHudElement::SetColours(TColor a_oText, TColor a_oBack)
{
    m_uiTextColour = a_oText.m_uiValue;
    m_oFrame.m_oBack.m_uiColour = a_oBack.m_uiValue;
}

#endif
