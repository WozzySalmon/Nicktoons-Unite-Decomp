#ifndef TOSHI_TGUIDESERIALISABLE_H
#define TOSHI_TGUIDESERIALISABLE_H

#include "toshi/PPropertyName.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TArray.h"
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
    static void AddPropertySpec(PropertySet *a_pSet, PropertySet *a_pOrderedSet, TGUIPropertySpec *a_pSpec) TSTRIPPED;
    static void DestroyPropertySets(PropertySet *&a_rpSet, PropertySet *&a_rpOrderedSet);

    // The class's own "type" string (a TPString8Static, created in the static
    // initialiser as OpenBarnyard notes for the PS2 game).
    static TPString8Static ms_strType;
};

inline void TGUIDeserialisable::DestroyPropertySets(PropertySet *&a_rpSet, PropertySet *&a_rpOrderedSet)
{
    PropertySet *pSet = a_rpSet;
    PropertySet::Iterator itEnd = pSet->End();
    PropertySet::Iterator it = pSet->Begin();
    for (; it != itEnd; ++it) {
        TGUIPropertySpec *pSpec = *it;
        if (pSpec)
            delete pSpec;
    }
    if (pSet->m_pData)
        TFree(pSet->m_pData);
    TFree(pSet);

    pSet = a_rpOrderedSet;
    if (pSet->m_pData)
        TFree(pSet->m_pData);
    TFree(pSet);

    a_rpOrderedSet = TNULL;
    a_rpSet = TNULL;
}

inline void TGUIDeserialisable::AddPropertySpec(PropertySet *a_pSet, PropertySet *a_pOrderedSet, TGUIPropertySpec *a_pSpec)
{
    a_pSet->Push(a_pSpec);

    TGUIPropertySpec::Comparator oComparator;
    TINT iLow = 0;
    TINT iHigh = a_pOrderedSet->Size() - 1;

    while (iLow <= iHigh) {
        TINT iMiddle = (iLow + iHigh) / 2;
        TINT iCompare = oComparator((*a_pOrderedSet)[iMiddle], a_pSpec);

        if (iCompare < 0) {
            iHigh = iMiddle - 1;
        }
        else if (iCompare > 0) {
            iLow = iMiddle + 1;
        }
        else {
            iLow = iMiddle + 1;
            while (iLow <= iHigh && oComparator((*a_pOrderedSet)[iLow], a_pSpec) == 0)
                iLow++;
            break;
        }
    }

    a_pOrderedSet->InsertBefore(PropertySet::Iterator(iLow, a_pOrderedSet), a_pSpec);
}

#endif
