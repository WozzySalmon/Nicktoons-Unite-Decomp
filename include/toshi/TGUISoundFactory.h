#ifndef TOSHI_TGUISOUNDFACTORY_H
#define TOSHI_TGUISOUNDFACTORY_H

#include "toshi/TObject.h"

class PPropertyName;

// Gives the IDs of the GUI's sounds; the game implements it
// (AGUISoundFactory). As in OpenBarnyard (TGUI/TGUISoundFactory.h); the code
// is in src/toshi/TGUISoundFactory.cpp.
class TGUISoundFactory : public TObject {
    TDECLARE_CLASS();

public:
    TGUISoundFactory();
    virtual ~TGUISoundFactory();

    // Gives the ID of a named sound; the name is OpenBarnyard's guess.
    // AGUISoundFactory's code shows that all three slots are used with a
    // PPropertyName: the second returns a sound ID too, and the third
    // returns a PPropertyName by value (hidden result pointer in r3).
    virtual TINT16 GetSoundID(const PPropertyName &a_rcName) = 0;
    virtual TINT16 Unknown_0x18(const PPropertyName &a_rcName) = 0;
    virtual PPropertyName Unknown_0x1C() = 0;
};

#endif
