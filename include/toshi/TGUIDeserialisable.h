#ifndef TOSHI_TGUIDESERIALISABLE_H
#define TOSHI_TGUIDESERIALISABLE_H

#include "toshi/PPropertyReader.h"
#include "toshi/TArray.h"
#include "toshi/TObject.h"
#include "toshi/TPString8.h"

class PProperties;
class TGUIPropertySpec;

// The base of the GUI objects built from a "[type]" property, as in
// OpenBarnyard (TGUI/TGUIDeserialisable.h). Not decompiled yet: Create keeps
// its address. The first virtual slots are TObject's, then Deserialise and
// Serialise (OpenBarnyard's order).
class TGUIDeserialisable : public TObject {
public:
    typedef TArray<TGUIPropertySpec *> PropertySet;

    virtual ~TGUIDeserialisable();

    virtual TBOOL Deserialise(const PProperties *a_pProperties) __asm__("fn_7F260014");
    virtual TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F260438");

    // OpenBarnyard's TGUIDeserialisable: these four slots follow Serialise.
    virtual TINT GetPropertyCount() const __asm__("fn_7F260DB8");
    virtual const TGUIPropertySpec *FindPropertyInfo(const TPString8 &a_rName) const __asm__("fn_7F25FDA0");
    virtual const TGUIPropertySpec *GetPropertyInfo(TINT a_iIndex) const __asm__("fn_7F25FF64");
    virtual TBOOL ValidatePropertyInfo(const TGUIPropertySpec *a_pSpec) const __asm__("fn_7F25FFB0");

    virtual PropertySet *GetPropertyInfoSet() const = 0;
    virtual PropertySet *GetPropertyInfoOrderedSet() const = 0;

    static TGUIDeserialisable *Create(const PProperties *a_pProperties) __asm__("fn_7F260728");
    static TClass ms_oClass;
};

#endif
