#ifndef TOSHI_TGUIFONT_H
#define TOSHI_TGUIFONT_H

#include "toshi/Defines.h"

// Only the getter the display context uses is known: it reads the signed
// byte at 0x8, which DrawFormattedText adds to each line's height (the font's
// line spacing). The other members are unknown.
class TGUIFont {
public:
    TINT GetLineSpacing() const __asm__("fn_7F262550");

    TUINT8 m_aUnk[0x8]; // 0x0
    TINT8 m_iLineSpacing; // 0x8
};

#endif
