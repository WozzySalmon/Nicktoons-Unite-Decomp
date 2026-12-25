#ifndef GAME_AGUIPICTUREENTRY_H
#define GAME_AGUIPICTUREENTRY_H

#include "game/T2GUIElement.h"
#include "toshi/TColor.h"

class T2GUIRectangle;


// What AGUIPictureEntry::CreatePicture builds a picture entry from (0x14 bytes). The default
// colour is built with the colour helper (opaque black, 0xFF): it names
// 1.0 and 255.0 in the constant pool, and AGUIMenuToggle::Create keeps that 255.0 load
// for its own colours.
struct AGUIPictureEntryRecord {
    AGUIPictureEntryRecord()
    {
        m_pMaterial = TNULL;
        m_fWidth = 0.0f;
        m_fHeight = 0.0f;
        m_fMargin = 0.0f;
        m_uiColour = MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f);
    }

    class T2GUITextureSection *m_pMaterial;   // 0x0
    TFLOAT m_fWidth;     // 0x4
    TFLOAT m_fHeight;    // 0x8
    TFLOAT m_fMargin;      // 0xC
    TUINT32 m_uiColour;  // 0x10
};

// A menu entry with a picture (0x64 bytes, constructor AGUIPictureEntry::AGUIPictureEntry, code in
// game/AGUIPictureEntry.cpp; vtable _vt.16AGUIPictureEntry). The on/off entry
// AGUIMenuToggle derives from it.
class AGUIPictureEntry : public AGUIMenuEntry {
public:
    AGUIPictureEntry();
    virtual ~AGUIPictureEntry();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    // Puts the picture in the entry, and takes it out (Unhighlight).
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TINT HasText();
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();

    void CreatePicture(const AGUIPictureEntryRecord *a_pRecord);

    T2GUIRectangle *m_pPicture; // 0x58
    TINT m_iHighlighted;            // 0x5C
    TFLOAT m_fMargin;          // 0x60
};

#endif
