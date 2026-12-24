#ifndef GAME_TUNK7F2132F0_H
#define GAME_TUNK7F2132F0_H

#include "game/TUnk7F211480.h"
#include "game/TUnk7F038C88.h"
#include "game/T2GUITextBox.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F037D6C.h"

#include "game/T2GUIRectangle.h"

class T2GUITextureSection;

// Three menu entries whose small functions are written (code in
// game/TUnk7F211DF8.cpp); only the members those functions use are declared.

class TUnk7F2132F0;

// A save slot's menu entry (0xBC bytes): a frame, two texts, two
// TUnk7F2132F0 entries and pictures; it pulses while selected.
class TUnk7F21A4EC;
class TUnk7F211DF8 : public TUnk7F211480 {
public:
    TUnk7F211DF8();
    virtual ~TUnk7F211DF8();
    // Sets the entry up from a save slot's record.
    void Create(const struct TUnk7F1D7E78 *a_pRecord) __asm__("fn_7F2121AC");
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual TINT Unk14(const TUINT32 *a_puiFlags);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    // Sets the second text and sizes it.
    void SetSecondText(const TWCHAR *a_wszText);
    // Unless a_iUnk is 1, takes two pictures out and disables the two
    // TUnk7F2132F0 entries.
    void SetUsed(TINT a_iUnk);
    // Grows and shrinks the entry between the huddata's limits.
    void UpdatePulse(TFLOAT a_fDeltaTime);
    // Stops the pulse at the normal size.
    void StopPulse();
    // Scales the entry by a_fScale about its position.
    void SetEntryScale(TFLOAT a_fScale);

    T2GUIRectangle *m_pUnk64;    // 0x64
    T2GUIRectangle *m_pUnk68;    // 0x68
    T2GUIRectangle *m_pUnk6C;    // 0x6C
    T2GUIRectangle *m_pUnk70;    // 0x70
    T2GUIRectangle *m_pUnk74;    // 0x74
    T2GUIRectangle *m_pUnk78;    // 0x78
    TUnk7F2132F0 *m_pUnk7C;    // 0x7C
    TUnk7F2132F0 *m_pUnk80;    // 0x80
    TUnk7F21171C *m_pUnk84;    // 0x84
    TUnk7F21171C *m_pUnk88;    // 0x88
    TFLOAT m_fUnk8C;           // 0x8C
    TFLOAT m_fUnk90;           // 0x90
    TINT m_iUnk94;             // 0x94: selected
    TFLOAT m_fAlpha;           // 0x98: the alpha when not selected
    T2GUIRectangle *m_pUnk9C;    // 0x9C
    TUnk7F21A4EC *m_pUnkA0;    // 0xA0: the frame
    TWCHAR *m_wszUnkA4;        // 0xA4: text copies
    TWCHAR *m_wszUnkA8;        // 0xA8
    TFLOAT m_fScale;           // 0xAC: the pulse's scale
    TINT m_iGrowing;           // 0xB0
    TINT m_iPulsing;           // 0xB4
    TINT m_iUnkB8;             // 0xB8
};

// What TUnk7F2132F0::Init builds the entry from (0x30 bytes; the save slot
// entry fills two).
// Its constructor's colour default is a guess: the set-up that fills two
// records loads 255.0f there (see docs/unit_notes.md).
struct TUnk7F2132F0Record {
    TUnk7F2132F0Record()
    {
        m_pSection = TNULL;
        m_uiUnk0C = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
        m_fScale = 0.9f;
        m_fScaleSelected = 1.0f;
        m_fUnk20 = 0.0f;
    }

    const T2GUITextureSection *m_pSection; // 0x00: a picture beside the texts (or none)
    TUnk801956C0 *m_pFont;          // 0x04: the first text's font
    TUnk801956C0 *m_pFont2;         // 0x08: the second text's
    TUINT32 m_uiUnk0C;              // 0x0C: the texts' colours
    TUINT32 m_uiUnk10;              // 0x10
    const TWCHAR *m_wszText;        // 0x14
    const TWCHAR *m_wszText2;       // 0x18
    TFLOAT m_fWidth;                // 0x1C
    TFLOAT m_fUnk20;                // 0x20
    TFLOAT m_fAlpha;                // 0x24: the alpha when not selected
    TFLOAT m_fScale;                // 0x28: the texts' scales
    TFLOAT m_fScaleSelected;        // 0x2C
};

// A menu entry with two texts and a picture that turns while selected
// (0x88 bytes).
class TUnk7F2132F0 : public TUnk7F038B90 {
public:
    TUnk7F2132F0();
    virtual ~TUnk7F2132F0();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual TINT Unk14(const TUINT32 *a_puiFlags);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    void Init(const TUnk7F2132F0Record *a_pRecord);
    // Turns the picture by its speed (huddata) times a_fDeltaTime.
    void UpdateSpin(TFLOAT a_fDeltaTime);
    // Stops the picture turning and puts it back upright.
    void StopSpin();

    T2GUIRectangle *m_pUnk58;   // 0x58: holds the rest
    T2GUIRectangle *m_pUnk5C;   // 0x5C: the picture
    T2GUIRectangle *m_pUnk60;   // 0x60: a clear box of its size
    TUnk7F21171C *m_pUnk64;   // 0x64: the first text
    TUnk7F21171C *m_pUnk68;   // 0x68: the second
    TFLOAT m_fUnk6C;          // 0x6C
    TINT m_iUnk70;            // 0x70: selected
    TFLOAT m_fAlpha;          // 0x74: the alpha when not selected
    TUINT32 m_uiColour;       // 0x78: the picture's colour when not selected
    TWCHAR *m_wszText;        // 0x7C: copies of the texts
    TWCHAR *m_wszText2;       // 0x80
    TINT m_iUnk84;            // 0x84: the picture is turning
};

// The slider entry (0x138 bytes, vtable lbl_800A48F8, destructor
// fn_7F213EE8, constructor fn_7F213E64; TUnk7F20EFA4::AddSliderEntry makes one):
// a label, a knob on a track, and the value as a percentage.
struct TUnk7F213EE8Record;
class TUnk7F213EE8 : public TUnk7F211480 {
public:
    TUnk7F213EE8();
    virtual ~TUnk7F213EE8();
    virtual void Render();
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void UpdateEntry(TFLOAT a_fUnk);
    virtual TINT Unk14(const TUINT32 *a_puiFlags);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    // Sets the entry up from a record.
    void Init(const TUnk7F213EE8Record *a_pRecord);
    // Moves the value one step down (0) or up (1).
    void Step(TINT a_iDirection);
    // Puts the knob where a_fValue (0 to 1) is.
    void PlaceKnob(TFLOAT a_fValue);
    // Sets the value (0 to 1).
    void SetValue(TFLOAT a_fValue);
    // Writes the value as a percentage into the value text.
    void UpdateValueText();

    T2GUIRectangle *m_pUnk64;    // 0x64: holds 0x68 and 0x6C
    T2GUIRectangle *m_pUnk68;    // 0x68: holds the label
    T2GUIRectangle *m_pUnk6C;    // 0x6C: holds the track and the value
    TUnk7F21171C *m_pUnk70;    // 0x70: the label
    TUnk7F21171C *m_pUnk74;    // 0x74: the value text
    T2GUIRectangle *m_pUnk78;    // 0x78: holds the track
    TUnk7F038C88 *m_pUnk7C;    // 0x7C: the knob
    TUnk7F038C88 *m_pUnk80;    // 0x80: the track
    TUnk7F038C88 *m_pUnk84;    // 0x84: the track's ends
    TUnk7F038C88 *m_pUnk88;    // 0x88
    TFLOAT m_fUnk8C; // 0x8C
    TINT m_iUnk90;             // 0x90: selected
    TFLOAT m_fUnk94;           // 0x94: the track's length
    TFLOAT m_fUnk98;           // 0x98
    TFLOAT m_fUnk9C;           // 0x9C: the knob's left end
    TFLOAT m_fUnkA0;           // 0xA0: its right end
    TFLOAT m_fValue;           // 0xA4
    TUnk801956C0 *m_pFont;     // 0xA8
    TINT m_iUnkAC;             // 0xAC: the knob's colour when selected
    TINT m_iUnkB0;             // 0xB0: and when not
    TWCHAR *m_pUnkB4;          // 0xB4: the label (a copy)
    TWCHAR m_wszValue[0x40];   // 0xB8
};

// The menu's text box (0xEC bytes, constructor fn_7F214FF0, destructor
// fn_7F215070; vtable lbl_800A4A50): a text over a frame of three pieces and
// two knob pictures.
class TUnk7F214FF0 : public TUnk7F038B90 {
public:
    TUnk7F214FF0();
    virtual ~TUnk7F214FF0();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight() __asm__("fn_7F215554");
    virtual void UpdateEntry(TFLOAT a_fUnk);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TINT HasText();
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();
    virtual void SetEntryWidth(TFLOAT a_fWidth);

    // Sets the font and the text, and builds the frame and knobs.
    void SetText(TUnk801956C0 *a_pFont, TFLOAT a_fWidth, const TWCHAR *a_wszText, TFLOAT a_fMargin,
                 TFLOAT a_fScale, TFLOAT a_fScaleSelected);
    // Sets the colour and whether it is fixed (then it is not dimmed).
    void SetTextColour(TUINT32 a_uiColour, TINT a_iFixed);

    TUnk801956C0 *m_pFont;            // 0x58
    T2GUIRectangle *m_apKnob[2];        // 0x5C
    T2GUITextBox m_oText;             // 0x64
    TUnk7F037D6C *m_pFrame;           // 0xC8
    TINT m_iUnkCC;                    // 0xCC: selected
    TFLOAT m_fUnkD0;                  // 0xD0
    TWCHAR *m_pwszCopy;               // 0xD4
    TINT m_iUnkD8;                    // 0xD8: the colour is fixed
    TFLOAT m_fUnkDC;                  // 0xDC
    TFLOAT m_fUnkE0;                  // 0xE0
    TFLOAT m_fUnkE4;                  // 0xE4
    TINT m_iUnkE8;                    // 0xE8
};

#endif
