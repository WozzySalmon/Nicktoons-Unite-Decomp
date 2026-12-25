#ifndef GAME_AGUISPINENTRY_H
#define GAME_AGUISPINENTRY_H

#include "game/AGUIPictureEntry.h"
#include "game/AGUIPicture.h"
#include "game/T2GUITextBox.h"
#include "game/AFonts.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUIAnimatedPicture.h"

#include "game/T2GUIRectangle.h"

class T2GUIFont;

class T2GUITextureSection;

// Three menu entries whose small functions are written (code in
// game/AGUISaveSlot.cpp); only the members those functions use are declared.

class AGUISpinEntry;

// A save slot's menu entry (0xBC bytes): a frame, two texts, two
// AGUISpinEntry entries and pictures; it pulses while selected.
class AGUIFrame;
class AGUISaveSlot : public AGUIPictureEntry {
public:
    AGUISaveSlot();
    virtual ~AGUISaveSlot();
    // Sets the entry up from a save slot's record.
    void Create(const struct AGUISaveSlotRecord *a_pRecord);
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual TINT HandleButtons(const TUINT32 *a_puiFlags);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();

    // Sets the second text and sizes it.
    void SetSecondText(const TWCHAR *a_wszText);
    // Unless a_iUnk is 1, takes two pictures out and disables the two
    // AGUISpinEntry entries.
    void SetUsed(TINT a_iUsed);
    // Grows and shrinks the entry between the huddata's limits.
    void UpdatePulse(TFLOAT a_fDeltaTime);
    // Stops the pulse at the normal size.
    void StopPulse();
    // Scales the entry by a_fScale about its position.
    void SetEntryScale(TFLOAT a_fScale);

    T2GUIRectangle *m_pLeftFrame;    // 0x64
    T2GUIRectangle *m_pLeftHalf;    // 0x68
    T2GUIRectangle *m_pIcon;    // 0x6C
    T2GUIRectangle *m_pRightHalf;    // 0x70
    T2GUIRectangle *m_pRightTop;    // 0x74
    T2GUIRectangle *m_pRightBottom;    // 0x78
    AGUISpinEntry *m_pLeftEntry;    // 0x7C
    AGUISpinEntry *m_pRightEntry;    // 0x80
    AGUIMenuButton *m_pName;    // 0x84
    AGUIMenuButton *m_pTitle;    // 0x88
    TFLOAT m_fMarginTop;           // 0x8C
    TFLOAT m_fMarginBottom;           // 0x90
    TINT m_iSelected;             // 0x94: selected
    TFLOAT m_fAlpha;           // 0x98: the alpha when not selected
    T2GUIRectangle *m_pBackPicture;    // 0x9C
    AGUIFrame *m_pFrame;    // 0xA0: the frame
    TWCHAR *m_wszNameText;        // 0xA4: text copies
    TWCHAR *m_wszTitleText;        // 0xA8
    TFLOAT m_fScale;           // 0xAC: the pulse's scale
    TINT m_iGrowing;           // 0xB0
    TINT m_iPulsing;           // 0xB4
    TINT m_iShouldPulse;             // 0xB8
};

// What AGUISpinEntry::Init builds the entry from (0x30 bytes; the save slot
// entry fills two).
// Its constructor's colour default is a guess: the set-up that fills two
// records loads 255.0f there (see docs/unit_notes.md).
struct AGUISpinEntryRecord {
    AGUISpinEntryRecord()
    {
        m_pSection = TNULL;
        m_uiColour = MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f);
        m_fScale = 0.9f;
        m_fScaleSelected = 1.0f;
        m_fMargin = 0.0f;
    }

    const T2GUITextureSection *m_pSection; // 0x00: a picture beside the texts (or none)
    T2GUIFont *m_pFont;          // 0x04: the first text's font
    T2GUIFont *m_pFont2;         // 0x08: the second text's
    TUINT32 m_uiColour;              // 0x0C: the texts' colours
    TUINT32 m_uiSelectedColour;              // 0x10
    const TWCHAR *m_wszText;        // 0x14
    const TWCHAR *m_wszText2;       // 0x18
    TFLOAT m_fWidth;                // 0x1C
    TFLOAT m_fMargin;                // 0x20
    TFLOAT m_fAlpha;                // 0x24: the alpha when not selected
    TFLOAT m_fScale;                // 0x28: the texts' scales
    TFLOAT m_fScaleSelected;        // 0x2C
};

// A menu entry with two texts and a picture that turns while selected
// (0x88 bytes).
class AGUISpinEntry : public AGUIMenuEntry {
public:
    AGUISpinEntry();
    virtual ~AGUISpinEntry();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual TINT HandleButtons(const TUINT32 *a_puiFlags);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();

    void Init(const AGUISpinEntryRecord *a_pRecord);
    // Turns the picture by its speed (huddata) times a_fDeltaTime.
    void UpdateSpin(TFLOAT a_fDeltaTime);
    // Stops the picture turning and puts it back upright.
    void StopSpin();

    T2GUIRectangle *m_pHolder;   // 0x58: holds the rest
    T2GUIRectangle *m_pPicture;   // 0x5C: the picture
    T2GUIRectangle *m_pPictureBox;   // 0x60: a clear box of its size
    AGUIMenuButton *m_pText1;   // 0x64: the first text
    AGUIMenuButton *m_pText2;   // 0x68: the second
    TFLOAT m_fMargin;          // 0x6C
    TINT m_iSelected;            // 0x70: selected
    TFLOAT m_fAlpha;          // 0x74: the alpha when not selected
    TUINT32 m_uiColour;       // 0x78: the picture's colour when not selected
    TWCHAR *m_wszText;        // 0x7C: copies of the texts
    TWCHAR *m_wszText2;       // 0x80
    TINT m_iTurning;            // 0x84: the picture is turning
};

// The slider entry (0x138 bytes, vtable _vt.14AGUIMenuSlider, destructor
// AGUIMenuSlider::~AGUIMenuSlider, constructor AGUIMenuSlider::AGUIMenuSlider;
// AGUIMenu::AddSliderEntry makes one): a label, a knob on a track, and the value as a percentage.
struct AGUIMenuSliderRecord;
class AGUIMenuSlider : public AGUIPictureEntry {
public:
    AGUIMenuSlider();
    virtual ~AGUIMenuSlider();
    virtual void Render();
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual TINT HandleButtons(const TUINT32 *a_puiFlags);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();

    // Sets the entry up from a record.
    void Init(const AGUIMenuSliderRecord *a_pRecord);
    // Moves the value one step down (0) or up (1).
    void Step(TINT a_iDirection);
    // Puts the knob where a_fValue (0 to 1) is.
    void PlaceKnob(TFLOAT a_fValue);
    // Sets the value (0 to 1).
    void SetValue(TFLOAT a_fValue);
    // Writes the value as a percentage into the value text.
    void UpdateValueText();

    T2GUIRectangle *m_pHolder;    // 0x64: holds 0x68 and 0x6C
    T2GUIRectangle *m_pLabelHolder;    // 0x68: holds the label
    T2GUIRectangle *m_pValueHolder;    // 0x6C: holds the track and the value
    AGUIMenuButton *m_pLabel;    // 0x70: the label
    AGUIMenuButton *m_pValueText;    // 0x74: the value text
    T2GUIRectangle *m_pTrackHolder;    // 0x78: holds the track
    AGUIPicture *m_pKnob;    // 0x7C: the knob
    AGUIPicture *m_pTrack;    // 0x80: the track
    AGUIPicture *m_pTrackEnds;    // 0x84: the track's ends
    AGUIPicture *m_pTrackRightEnd;    // 0x88
    TFLOAT m_fEntryMargin; // 0x8C
    TINT m_iSelected;             // 0x90: selected
    TFLOAT m_fTrackLength;           // 0x94: the track's length
    TFLOAT m_fKnobHeight;           // 0x98
    TFLOAT m_fKnobMin;           // 0x9C: the knob's left end
    TFLOAT m_fKnobMax;           // 0xA0: its right end
    TFLOAT m_fValue;           // 0xA4
    T2GUIFont *m_pFont;     // 0xA8
    TINT m_iKnobSelectedColour;             // 0xAC: the knob's colour when selected
    TINT m_iKnobColour;             // 0xB0: and when not
    TWCHAR *m_wszLabel;          // 0xB4: the label (a copy)
    TWCHAR m_wszValue[0x40];   // 0xB8
};

// The menu's text box (0xEC bytes, constructor AGUIFramedText::AGUIFramedText, destructor
// AGUIFramedText::~AGUIFramedText; vtable _vt.14AGUIFramedText): a text over a frame of three
// pieces and two knob pictures.
class AGUIFramedText : public AGUIMenuEntry {
public:
    AGUIFramedText();
    virtual ~AGUIFramedText();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TINT HasText();
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();
    virtual void SetEntryWidth(TFLOAT a_fWidth);

    // Sets the font and the text, and builds the frame and knobs.
    void SetText(T2GUIFont *a_pFont, TFLOAT a_fWidth, const TWCHAR *a_wszText, TFLOAT a_fMargin,
                 TFLOAT a_fScale, TFLOAT a_fScaleSelected);
    // Sets the colour and whether it is fixed (then it is not dimmed).
    void SetTextColour(TUINT32 a_uiColour, TINT a_iFixed);

    T2GUIFont *m_pFont;            // 0x58
    T2GUIRectangle *m_apKnob[2];        // 0x5C
    T2GUITextBox m_oText;             // 0x64
    AGUIAnimatedPicture *m_pFrame;           // 0xC8
    TINT m_iSelected;                    // 0xCC: selected
    TFLOAT m_fMargin;                  // 0xD0
    TWCHAR *m_pwszCopy;               // 0xD4
    TINT m_iFixedColour;                    // 0xD8: the colour is fixed
    TFLOAT m_fTextWidth;                  // 0xDC
    TFLOAT m_fTextScale;                  // 0xE0
    TFLOAT m_fSelectedScale;                  // 0xE4
    TINT m_iFixedHeight;                    // 0xE8
};

#endif
