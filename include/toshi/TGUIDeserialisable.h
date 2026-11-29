#ifndef TOSHI_TGUIDESERIALISABLE_H
#define TOSHI_TGUIDESERIALISABLE_H

#include "toshi/TObject.h"

class PProperties;

// Base of the GUI objects built from a "[block]" of a .gui file, as in
// OpenBarnyard (TGUI/TGUIDeserialisable.h). The parts this unit uses are
// still the original's code: Create is fn_7F260728.
class TGUIDeserialisable : public TObject {
public:
    static TGUIDeserialisable *Create(const PProperties *a_pProperties) __asm__("fn_7F260728");

    virtual TBOOL Deserialise(const PProperties *a_pProperties) __asm__("fn_7F260014");
    virtual TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F260438");
};

#endif
