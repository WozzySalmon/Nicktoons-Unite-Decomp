#ifndef TOSHI_TGUIDESERIALISABLE_H
#define TOSHI_TGUIDESERIALISABLE_H

#include "toshi/PPropertyName.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TArray.h"
#include "toshi/TSortedArray.h"
#include "toshi/TPString8Static.h"
#include "toshi/TObject.h"

// The base of the GUI objects built from a "[type]" property, as in
// OpenBarnyard (TGUI/TGUIDeserialisable.h). The code is in
// src/toshi/TGUIDeserialisable.cpp; the TClass is registered as abstract
// (its create functions return TNULL). The first virtual slots are
// TObject's, then Deserialise and Serialise (OpenBarnyard's order).
class TGUIDeserialisable : public TObject {
public:
    typedef TArray<TGUIPropertySpec *> PropertySet;
    // The ordered set is the same array kept sorted by name.
    typedef TSortedArray<TGUIPropertySpec *, TGUIPropertySpec::SortResults> OrderedPropertySet;

    TDECLARE_CLASS();

    TGUIDeserialisable();
    virtual ~TGUIDeserialisable();

    virtual TBOOL Deserialise(const PProperties *a_pProperties);
    virtual TBOOL Serialise(PProperties *a_pProperties);

    virtual TINT GetPropertyCount() const;
    virtual const TGUIPropertySpec *FindPropertyInfo(const TPString8 &a_rName) const;
    virtual const TGUIPropertySpec *GetPropertyInfo(TINT a_iIndex) const;
    virtual TBOOL ValidatePropertyInfo(const TGUIPropertySpec *a_pSpec) const;

    virtual PropertySet *GetPropertyInfoSet() const = 0;
    virtual PropertySet *GetPropertyInfoOrderedSet() const = 0;

    TBOOL SetProperty(const TPString8 &a_rName, const PPropertyValue &a_rcValue);

    const PPropertyValue *GetRequiredProperty(const PProperties *a_pProperties, const PPropertyName &a_rName,
                                              const TClass *a_pType) const;
    const PPropertyValue *GetRequiredProperty(const PProperties *a_pProperties, const TPString8 &a_rName,
                                              const TClass *a_pType) const;
    const PPropertyValue *GetRequiredProperty(const PProperties *a_pProperties, const TPString8 &a_rName,
                                              const TPString8 &a_rSubName, const TClass *a_pType) const;

    const PPropertyValue *GetOptionalProperty(const PProperties *a_pProperties, const PPropertyName &a_rName,
                                              const TClass *a_pType) const;
    const PPropertyValue *GetOptionalProperty(const PProperties *a_pProperties, const TPString8 &a_rName,
                                              const TClass *a_pType) const;
    const PPropertyValue *GetOptionalProperty(const PProperties *a_pProperties, const TPString8 &a_rName,
                                              const TPString8 &a_rSubName, const TClass *a_pType) const;

    static TGUIDeserialisable *Create(const PProperties *a_pProperties);

    // OpenBarnyard's names (the game calls them from class static initialisers).
    static void CreatePropertySets(PropertySet *&a_rpSet, PropertySet *&a_rpOrderedSet, const PropertySet &a_rcSpecs);
    static void AddPropertySpec(PropertySet *&a_pSet, PropertySet *&a_pOrderedSet, TGUIPropertySpec *a_pSpec) TSTRIPPED;
    static void DestroyPropertySets(PropertySet *&a_rpSet, PropertySet *&a_rpOrderedSet) TSTRIPPED;

    // The class's own "type" string (a TPString8Static, created in the static
    // initialiser as OpenBarnyard notes for the PS2 game).
    static TPString8Static ms_strType;
};

// Unused: TGUIWidget and TGUIScreen write it out in DeinitialiseClass. Through
// this inline the loop doesn't keep the iterator's address in a register, as
// the original does. TSTRIPPED drops the copy GCC writes in
// toshi/TGUIDeserialisable.cpp (the class's vtable unit), which the original
// doesn't have.
inline void TGUIDeserialisable::DestroyPropertySets(PropertySet *&a_rpSet, PropertySet *&a_rpOrderedSet)
{
    PropertySet::Iterator it = a_rpSet->Begin();
    PropertySet::Iterator itEnd = a_rpSet->End();
    for (; it.Index() != itEnd.Index(); ++it) {
        if (*it)
            delete *it;
    }

    if (a_rpSet)
        delete a_rpSet;
    if (a_rpOrderedSet)
        delete a_rpOrderedSet;

    a_rpSet = TNULL;
    a_rpOrderedSet = TNULL;
}

inline void TGUIDeserialisable::AddPropertySpec(PropertySet *&a_pSet, PropertySet *&a_pOrderedSet, TGUIPropertySpec *a_pSpec)
{
    a_pSet->Push(a_pSpec);
    static_cast<OrderedPropertySet *>(a_pOrderedSet)->Push(a_pSpec);
}

#endif
