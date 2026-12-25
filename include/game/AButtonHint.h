#ifndef GAME_ABUTTONHINT_H
#define GAME_ABUTTONHINT_H

#include "game/T2GUITextBox.h"
#include "toshi/TString16.h"

// A line of a menu: a label and a key or a fixed text (0x74 bytes, code in
// game/AButtonHint.cpp; vtable _vt.11AButtonHint). The first constructor shows the
// first key of an input command, the second a fixed text.
class AButtonHint : public T2GUIElement {
public:
    AButtonHint(TINT a_iCommand, const TWCHAR *a_wszLabel, TFLOAT a_fScale);
    AButtonHint(const TWCHAR *a_wszText, const TWCHAR *a_wszLabel, TFLOAT a_fScale);
    virtual ~AButtonHint();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void UpdateIcon();

    TFLOAT m_fScale;           // 0x4C
    TString16 m_strLabel;      // 0x50
    TString16 m_strText;       // 0x5C
    TINT m_iCommand;           // 0x68
    T2GUITextBox *m_pText;     // 0x6C
    TINT m_iFixed;             // 0x70
};

#endif
