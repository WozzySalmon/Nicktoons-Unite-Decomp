#ifndef GAME_TUNK7F2034D0_H
#define GAME_TUNK7F2034D0_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F2103A4.h"
#include "game/TUnk7F203B2C.h"
#include "toshi/T2Vector.h"

// A GUI element showing a text record (0x68 bytes, vtable lbl_800A31F0,
// code in game/TUnk7F2034D0.cpp): one menu line (TUnk7F203B2C) per record
// line, in a row, each line the child of the one before; the concept-art
// gallery puts its caption in one.
class TUnk7F2034D0 : public TUnkGUIElement {
public:
    typedef T2Vector<TUnk7F203B2C *, 5> LineVector;

    TUnk7F2034D0(TUnk7F2103A4 a_oText, TFLOAT a_fSpacing);
    virtual ~TUnk7F2034D0();

    // Makes the lines and sizes the element round them.
    void Init(TUnk7F2103A4 a_oText);

    LineVector m_oLines; // 0x4C
    TFLOAT m_fSpacing;   // 0x64: added to each line's width
};

#endif
