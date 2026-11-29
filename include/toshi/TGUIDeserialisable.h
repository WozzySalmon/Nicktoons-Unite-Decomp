#ifndef TOSHI_TGUIDESERIALISABLE_H
#define TOSHI_TGUIDESERIALISABLE_H

#include "toshi/PPropertyReader.h"
#include "toshi/TObject.h"

class PProperties;

// The base of the GUI objects built from a "[type]" property, as in
// OpenBarnyard (TGUI/TGUIDeserialisable.h). Not decompiled yet: Create keeps
// its address. The first virtual slots are TObject's, then Deserialise and
// Serialise (OpenBarnyard's order).
class TGUIDeserialisable : public TObject {
public:
    virtual TBOOL Deserialise(const PProperties *a_pProperties) __asm__("fn_7F260014");
    virtual TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F260438");

    static TGUIDeserialisable *Create(const PProperties *a_pProperties) __asm__("fn_7F260728");
};

#endif
