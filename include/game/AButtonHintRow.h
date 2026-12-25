#ifndef GAME_ABUTTONHINTROW_H
#define GAME_ABUTTONHINTROW_H

#include "game/T2GUIElement.h"
#include "game/AButtonHintTexts.h"
#include "game/AButtonHint.h"
#include "toshi/T2Vector.h"

// A GUI element showing a text record (0x68 bytes, vtable _vt.14AButtonHintRow,
// code in game/AButtonHintRow.cpp): one menu line (AButtonHint) per record
// line, in a row, each line the child of the one before; the concept-art
// gallery puts its caption in one.
class AButtonHintRow : public T2GUIElement {
public:
    typedef T2Vector<AButtonHint *, 5> LineVector;

    AButtonHintRow(AButtonHintTexts a_oText, TFLOAT a_fSpacing);
    virtual ~AButtonHintRow();

    // Makes the lines and sizes the element round them.
    void Init(AButtonHintTexts a_oText);

    LineVector m_oLines; // 0x4C
    TFLOAT m_fSpacing;   // 0x64: added to each line's width
};

#endif
