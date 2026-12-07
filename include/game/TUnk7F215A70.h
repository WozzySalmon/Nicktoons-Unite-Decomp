#ifndef GAME_TUNK7F215A70_H
#define GAME_TUNK7F215A70_H

#include "game/AHudElement.h"
#include "game/TUnk7F038C88.h"
#include "game/TUnk7F038DD8.h"
#include "game/TUnk7F2AE338.h"
#include "toshi/TColor.h"
#include "toshi/TEvent.h"
#include "toshi/TVector2.h"

class TUnk7F2AECAC;
class TUnk801956C0;

// One of the eight metal pieces of the message box's frame (0x48 bytes):
// a picture made from a texture section, its offset in the box, and the
// corners of the texture it shows (used when m_iUnk14 is 0).
// The 2D vectors are set and copied by assignment (word copies; TVector2's
// copy constructor would copy them as floats). The pieces are passed by
// value, and their copies are inlined: operator= comes before the copy
// constructor (GCC 2.95 doesn't inline a member into an inline function
// defined before it).
struct TUnk7F215A70Piece {
    TUnk7F215A70Piece() : m_pElement(TNULL), m_pSection(TNULL), m_fUnk08(0.0f)
    {
        m_vUnk0C = TVector2::VEC_ZERO;
        m_iUnk14 = 1;
        m_vUnk18 = TVector2::VEC_ZERO;
        m_vUnk20 = TVector2::VEC_ZERO;
        m_vUnk28 = TVector2::VEC_ZERO;
        m_vUnk30 = TVector2::VEC_ZERO;
        m_vUnk3C = TVector2::VEC_ZERO;
        m_fUnk44 = 0.0f;
    }
    TUnk7F215A70Piece &operator=(const TUnk7F215A70Piece &a_rOther)
    {
        m_pElement = a_rOther.m_pElement;
        m_pSection = a_rOther.m_pSection;
        m_fUnk08 = a_rOther.m_fUnk08;
        m_vUnk0C = a_rOther.m_vUnk0C;
        m_iUnk14 = a_rOther.m_iUnk14;
        m_vUnk18 = a_rOther.m_vUnk18;
        m_vUnk20 = a_rOther.m_vUnk20;
        m_vUnk28 = a_rOther.m_vUnk28;
        m_vUnk30 = a_rOther.m_vUnk30;
        m_uiUnk38 = a_rOther.m_uiUnk38;
        m_vUnk3C = a_rOther.m_vUnk3C;
        m_fUnk44 = a_rOther.m_fUnk44;
        return *this;
    }
    TUnk7F215A70Piece(const TUnk7F215A70Piece &a_rOther) { *this = a_rOther; }

    TUnk7F038C88 *m_pElement;  // 0x00
    TUnk7F2AECAC *m_pSection;  // 0x04
    TFLOAT m_fUnk08;           // 0x08: the depth given with the offset
    TVector2 m_vUnk0C;         // 0x0C: the offset in the box
    TINT m_iUnk14;             // 0x14: 1: the whole section; 0: the corners below
    TVector2 m_vUnk18;         // 0x18: the texture's corners
    TVector2 m_vUnk20;         // 0x20
    TVector2 m_vUnk28;         // 0x28
    TVector2 m_vUnk30;         // 0x30
    TUINT32 m_uiUnk38;         // 0x38: a colour, not set here
    TVector2 m_vUnk3C;         // 0x3C: the picture's size
    TFLOAT m_fUnk44;           // 0x44: the section's width
};

// The message box's background (0x54 bytes): the same fields for a plain
// GUI element ("textboxback"), and two more. Its operator= comes after the
// copy constructor, so the copies call it (fn_7F2180E8, written out of line
// after the unit's static initialiser).
struct TUnk7F215A70Back {
    TUnk7F215A70Back() : m_pElement(TNULL), m_pSection(TNULL), m_fUnk08(0.0f)
    {
        m_vUnk0C = TVector2::VEC_ZERO;
        m_iUnk14 = 1;
        m_vUnk18 = TVector2::VEC_ZERO;
        m_vUnk20 = TVector2::VEC_ZERO;
        m_vUnk28 = TVector2::VEC_ZERO;
        m_vUnk30 = TVector2::VEC_ZERO;
        m_vUnk3C = TVector2::VEC_ZERO;
        m_fUnk44 = 0.0f;
        m_vUnk48 = TVector2::VEC_ZERO;
        m_fUnk50 = 0.0f;
    }
    TUnk7F215A70Back(const TUnk7F215A70Back &a_rOther) { *this = a_rOther; }
    TUnk7F215A70Back &operator=(const TUnk7F215A70Back &a_rOther)
    {
        m_pElement = a_rOther.m_pElement;
        m_pSection = a_rOther.m_pSection;
        m_fUnk08 = a_rOther.m_fUnk08;
        m_vUnk0C = a_rOther.m_vUnk0C;
        m_iUnk14 = a_rOther.m_iUnk14;
        m_vUnk18 = a_rOther.m_vUnk18;
        m_vUnk20 = a_rOther.m_vUnk20;
        m_vUnk28 = a_rOther.m_vUnk28;
        m_vUnk30 = a_rOther.m_vUnk30;
        m_uiUnk38 = a_rOther.m_uiUnk38;
        m_vUnk3C = a_rOther.m_vUnk3C;
        m_fUnk44 = a_rOther.m_fUnk44;
        m_vUnk48 = a_rOther.m_vUnk48;
        m_fUnk50 = a_rOther.m_fUnk50;
        return *this;
    }

    TUnk7F2AE338 *m_pElement;  // 0x00
    TUnk7F2AECAC *m_pSection;  // 0x04
    TFLOAT m_fUnk08;           // 0x08
    TVector2 m_vUnk0C;         // 0x0C
    TINT m_iUnk14;             // 0x14
    TVector2 m_vUnk18;         // 0x18
    TVector2 m_vUnk20;         // 0x20
    TVector2 m_vUnk28;         // 0x28
    TVector2 m_vUnk30;         // 0x30
    TUINT32 m_uiUnk38;         // 0x38: the background's colour
    TVector2 m_vUnk3C;         // 0x3C
    TFLOAT m_fUnk44;           // 0x44
    TVector2 m_vUnk48;         // 0x48
    TFLOAT m_fUnk50;           // 0x50
};

// The background and the frame of the message box (0x294 bytes): four
// "metalbar" pieces and four "metalcorner" pieces.
struct TUnk7F215A70Frame {
    TUnk7F215A70Back m_oBack;      // 0x000
    TUnk7F215A70Piece m_oBar0;     // 0x054
    TUnk7F215A70Piece m_oBar1;     // 0x09C
    TUnk7F215A70Piece m_oBar2;     // 0x0E4
    TUnk7F215A70Piece m_oBar3;     // 0x12C
    TUnk7F215A70Piece m_oCorner0;  // 0x174
    TUnk7F215A70Piece m_oCorner1;  // 0x1BC
    TUnk7F215A70Piece m_oCorner2;  // 0x204
    TUnk7F215A70Piece m_oCorner3;  // 0x24C
};

// The message box (0x2F8 bytes, vtable lbl_800A4BD0; code at the end of
// game/Unk7F202744.cpp): a HUD element that shows a title and a text over
// a framed background. AGameState makes one and shows its messages in it.
class TUnk7F215A70 : public AHudElement {
public:
    TUnk7F215A70() __asm__("fn_7F215A70");
    virtual ~TUnk7F215A70();

    virtual TBOOL OnAttach() __asm__("fn_7F217C80");
    virtual void OnDetach() __asm__("fn_7F217C88");
    virtual TBOOL Show() __asm__("fn_7F217FC8");
    virtual void Hide() __asm__("fn_7F218020");
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F217C7C");

    // Gets the frame's texture sections.
    void Unk7F215B94() __asm__("fn_7F215B94");
    // Builds the box: the title, the text, the background and the frame.
    void Unk7F215C34(const TWCHAR *a_wszTitle, const TWCHAR *a_wszText, TINT a_iUnk) __asm__("fn_7F215C34");
    void SetVisible(TBOOL a_bVisible) __asm__("fn_7F216390");
    void Unk7F216430(TBOOL a_bVisible) __asm__("fn_7F216430");
    void Unk7F216604(TUnk7F215A70Piece *a_pPiece) __asm__("fn_7F216604");
    void Unk7F2167FC(TUnk7F215A70Back *a_pBack) __asm__("fn_7F2167FC");
    void Unk7F2168E8() __asm__("fn_7F2168E8");
    void Unk7F21712C(TUnk7F215A70Piece *a_pPiece, TFLOAT a_fScale) __asm__("fn_7F21712C");
    void Unk7F2171B4(TUnk7F215A70Piece a_oPiece) __asm__("fn_7F2171B4");
    void Unk7F217220(TUnk7F215A70Back a_oBack) __asm__("fn_7F217220");
    void Unk7F21728C(TUnk7F215A70Piece a_oPiece) __asm__("fn_7F21728C");
    void Unk7F2172EC(TUnk7F215A70Back a_oBack) __asm__("fn_7F2172EC");
    void Unk7F217324(const TWCHAR *a_wszText) __asm__("fn_7F217324");
    void SetText(const TWCHAR *a_wszText, TINT a_iPriority) __asm__("fn_7F2173A8");
    void Unk7F217B1C(TUnk7F215A70Piece &a_rPiece) __asm__("fn_7F217B1C");
    void Unk7F217B64() __asm__("fn_7F217B64");

    static TBOOL Unk7F218058(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("fn_7F218058");
    TBOOL Unk7F218078(void *a_pOwner, void *a_pData) __asm__("fn_7F218078");

    TGenericListener m_oListener;   // 0x18
    TINT m_iUnk2C;                  // 0x2C: what SetVisible was last given
    TUnk7F215A70Frame m_oFrame;     // 0x30
    TUnk801956C0 *m_pFont2C4;       // 0x2C4: the title's font
    TUnk801956C0 *m_pFont2C8;       // 0x2C8: the text's font
    TINT m_iUnk2CC;                 // 0x2CC
    TUnk7F038DD8 *m_pTitle;         // 0x2D0
    TUnk7F038DD8 *m_pText;          // 0x2D4
    TFLOAT m_fTitleWidth;           // 0x2D8
    TFLOAT m_fTitleHeight;          // 0x2DC
    TFLOAT m_fTitleX;               // 0x2E0
    TFLOAT m_fTitleY;               // 0x2E4
    TINT m_iUnk2E8;                 // 0x2E8
    TUINT32 m_uiTextColour;         // 0x2EC
    TFLOAT m_fWidth;                // 0x2F0
    TFLOAT m_fUnk2F4;               // 0x2F4
};

#endif
