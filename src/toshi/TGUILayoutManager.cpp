// Unit 0x7F2631C8-0x7F263650: TGUILayoutManager (and TGUILayoutInfo), as in
// OpenBarnyard's Toshi/Source/TGUI/TGUILayoutManager.cpp.

#include <new>
#include "toshi/TGUILayoutManager.h"
#include "toshi/TGUIPropertySpec.h"

TGUILayoutManager::PropertySet *g_poPropertySet = TNULL;
TGUILayoutManager::PropertySet *g_poPropertySetOrdered = TNULL;

TClass *TGUILayoutManager::GetClass() const { return &ms_oClass; }
TObject *TGUILayoutManager::CreateTObject() { return TNULL; }
TObject *TGUILayoutManager::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }

TGUILayoutInfo::~TGUILayoutInfo()
{
    if (IsLinked() == TTRUE)
        Remove();
}

TGUILayoutManager::~TGUILayoutManager() {}

void TGUILayoutManager::InitialiseClass()
{
    g_poPropertySet = new PropertySet(4, 0);
    g_poPropertySetOrdered = new PropertySet(4, 0);
}

void TGUILayoutManager::DeinitialiseClass()
{
    PropertySet::Iterator it = g_poPropertySet->Begin();
    PropertySet::Iterator itEnd = g_poPropertySet->End();
    for (; it.Index() != itEnd.Index(); ++it) {
        if (*it)
            delete *it;
    }

    if (g_poPropertySet)
        delete g_poPropertySet;

    if (g_poPropertySetOrdered)
        delete g_poPropertySetOrdered;

    g_poPropertySet = TNULL;
    g_poPropertySetOrdered = TNULL;
}

TBOOL TGUILayoutManager::Deserialise(const PProperties *a_pProperties)
{
    if (TGUIDeserialisable::Deserialise(a_pProperties) == TFALSE)
        return TFALSE;
    return TTRUE;
}

TBOOL TGUILayoutManager::Serialise(PProperties *a_pProperties)
{
    if (TGUIDeserialisable::Serialise(a_pProperties) == TFALSE)
        return TFALSE;
    return TTRUE;
}

TGUILayoutManager::PropertySet *TGUILayoutManager::GetPropertyInfoSet() const
{
    return g_poPropertySet;
}

TGUILayoutManager::PropertySet *TGUILayoutManager::GetPropertyInfoOrderedSet() const
{
    return g_poPropertySetOrdered;
}

TClass TGUILayoutManager::ms_oClass("TGUILayoutManager", &TGUIDeserialisable::ms_oClass,
                                    TGUILayoutManager::CreateTObject, TGUILayoutManager::CreateTObjectInPlace,
                                    TGUILayoutManager::InitialiseClass, TGUILayoutManager::DeinitialiseClass,
                                    0x10000, sizeof(TGUILayoutManager), 1);
