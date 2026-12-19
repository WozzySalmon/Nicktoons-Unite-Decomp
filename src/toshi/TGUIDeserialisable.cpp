// Unit 0x7F25FC98-0x7F261408: TGUIDeserialisable, as in OpenBarnyard
// (Toshi/Source/TGUI/TGUIDeserialisable.cpp).

#include <new>
#include "toshi/TGUIDeserialisable.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TGUIStyle.h"
#include "toshi/TStringManager.h"

// TDEFINE_CLASS_NORUNTIME written out: the original has the constructor and
// destructor between the create functions and InitialiseClass.
TClass *TGUIDeserialisable::GetClass() const { return &ms_oClass; }
TObject *TGUIDeserialisable::CreateTObject() { return TNULL; }
TObject *TGUIDeserialisable::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }

TGUIDeserialisable::TGUIDeserialisable() {}

TGUIDeserialisable::~TGUIDeserialisable() {}

void TGUIDeserialisable::InitialiseClass() {}
void TGUIDeserialisable::DeinitialiseClass() {}

TClass TGUIDeserialisable::ms_oClass("TGUIDeserialisable", &TObject::ms_oClass, TGUIDeserialisable::CreateTObject,
                                     TGUIDeserialisable::CreateTObjectInPlace, TGUIDeserialisable::InitialiseClass,
                                     TGUIDeserialisable::DeinitialiseClass, 0x10000, sizeof(TGUIDeserialisable), 1);

TPString8Static TGUIDeserialisable::ms_strType("type");

static const TClass *s_pDeserialisableClass;
static TBOOL s_bDeserialisableClassInitialised;

TBOOL TGUIDeserialisable::SetProperty(const TPString8 &a_rName, const PPropertyValue &a_rcValue)
{
    const TGUIPropertySpec *pSpec = FindPropertyInfo(a_rName);
    if (pSpec) {
        pSpec->set(this, a_rcValue);
        return TTRUE;
    }

    return TFALSE;
}

const TGUIPropertySpec *TGUIDeserialisable::FindPropertyInfo(const TPString8 &a_rName) const
{
    TGUIPropertySpecSimple oKey(a_rName);
    OrderedPropertySet::Iterator it =
        static_cast<OrderedPropertySet *>(GetPropertyInfoOrderedSet())->Find(&oKey);
    PropertySet::Iterator end = GetPropertyInfoSet()->End();
    if (it.Index() != end.Index())
        return *it;
    return TNULL;
}

const TGUIPropertySpec *TGUIDeserialisable::GetPropertyInfo(TINT a_iIndex) const
{
    return (*GetPropertyInfoSet())[a_iIndex];
}

TBOOL TGUIDeserialisable::ValidatePropertyInfo(const TGUIPropertySpec *a_pSpec) const
{
    TBOOL bValid = TFALSE;
    if (a_pSpec) {
        if (GetClass()->IsA(a_pSpec->GetSourceClass()))
            bValid = TTRUE;
    }

    return bValid;
}

TBOOL TGUIDeserialisable::Deserialise(const PProperties *a_pProperties)
{
    PropertySet::Iterator it = GetPropertyInfoSet()->Begin();
    PropertySet::Iterator end = GetPropertyInfoSet()->End();
    for (; it.Index() != end.Index(); ++it) {
        const TGUIPropertySpec *pSpec = *it;

        if (pSpec->AllowsAutoInstall() != TTRUE)
            continue;

        const PPropertyValue *pValue = a_pProperties->GetProperty(pSpec->GetName());
        if (!pValue)
            continue;

        // Compiled out, but TASSERT still evaluates its expression: IsEmpty's
        // test ends GCC's CSE path here, as in the original (the enum path's
        // SetProperty takes a copy of the name's address).
        TASSERT(!pSpec->GetName().IsEmpty());

        if (pSpec->GetEnumCount() > 0) {
            if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
                TGUIManager::Error(TString8("InstallProperties: Property '") + pSpec->GetName().GetString8() +
                                   "' of incorrect type " + TString8(PPropertyValue::ToString(pSpec->GetType())));
                return TFALSE;
            }

            TINT iValue = pSpec->GetEnumValue(pValue->GetTPString8());
            if (iValue < 0) {
                TGUIManager::Error(TString8("InstallProperties: Property '") + pSpec->GetName().GetString8() +
                                   "' has unknown enumeration value " + pValue->GetTPString8().GetString8());
                return TFALSE;
            }

            SetProperty(pSpec->GetName(), PPropertyValue(iValue));
        }
        else {
            if (!pValue->CanBeType(pSpec->GetType())) {
                TGUIManager::Error(TString8("InstallProperties: Property '") + pSpec->GetName().GetString8() +
                                   "' of incorrect type; expected " + TString8(PPropertyValue::ToString(pSpec->GetType())));
                return TFALSE;
            }

            SetProperty(pSpec->GetName(), *pValue);
        }
    }

    return TTRUE;
}

TBOOL TGUIDeserialisable::Serialise(PProperties *a_pProperties)
{
    a_pProperties->AddProperty(ms_strType.m_oString,
                               PPropertyValue(TPString8::Create(TUnk80196050::GetTPString8Pool(), GetClass()->GetName())));

    PropertySet::Iterator it = GetPropertyInfoOrderedSet()->Begin();
    PropertySet::Iterator end = GetPropertyInfoOrderedSet()->End();
    for (; it.Index() != end.Index(); ++it) {
        const TGUIPropertySpec *pSpec = *it;
        if (!pSpec->AllowsAutoInstall())
            continue;

        PPropertyValue oValue = pSpec->get(this);
        if (pSpec->IsEnumerated()) {
            a_pProperties->AddProperty(pSpec->GetName(), PPropertyValue(pSpec->GetEnumName(oValue.GetInteger())));
        }
        else if (pSpec->GetType() == &TGUITextureSection::ms_oClass) {
            TGUITextureSection *pSection = static_cast<TGUITextureSection *>(oValue.Unk7F2612B4());
            a_pProperties->AddProperty(pSpec->GetName(), PPropertyValue(pSection->GetName()));
        }
        else if (pSpec->GetType() == &TGUIStyle::ms_oClass) {
            TGUIStyle *pStyle = static_cast<TGUIStyle *>(oValue.Unk7F2612D4());
            a_pProperties->AddProperty(pSpec->GetName(), PPropertyValue(pStyle->GetName()));
        }
        else if (oValue.IsDefined() && !oValue.IsEmpty()) {
            a_pProperties->AddProperty(pSpec->GetName(), oValue);
        }
    }

    return TTRUE;
}

TGUIDeserialisable *TGUIDeserialisable::Create(const PProperties *a_pProperties)
{
    if (!s_bDeserialisableClassInitialised) {
        s_pDeserialisableClass = TClass::Find("TGUIDeserialisable", TNULL);
        s_bDeserialisableClassInitialised = TTRUE;
    }

    const PPropertyValue *pType = a_pProperties->GetProperty(ms_strType.m_oString);
    if (!pType) {
        TGUIManager::Error("Deserialise: Object has no 'type' property specified");
        return TNULL;
    }

    if (!pType->IsType(PPropertyValue::TYPE_TPSTRING8)) {
        TGUIManager::Error("Deserialise: Incorrect type for 'type' property");
        return TNULL;
    }

    TPString8 strType = pType->GetTPString8();
    const TClass *pClass = TClass::Find(strType.GetString(), TNULL);
    if (!pClass) {
        TGUIManager::Error(TString8("Deserialise: Object has unknown type ") + strType.GetString8());
        return TNULL;
    }

    if (!pClass->IsA(s_pDeserialisableClass)) {
        TGUIManager::Error("Deserialise: Type specified for object is not allowed");
        return TNULL;
    }

    TObject *pObject = pClass->CreateObject();
    if (!pObject) {
        TGUIManager::Error("Deserialise: Could not create object");
        return TNULL;
    }

    return static_cast<TGUIDeserialisable *>(pObject);
}

const PPropertyValue *TGUIDeserialisable::GetRequiredProperty(const PProperties *a_pProperties,
                                                              const TPString8 &a_rName,
                                                              const TClass *a_pType) const
{
    return GetRequiredProperty(a_pProperties, PPropertyName(a_rName), a_pType);
}

const PPropertyValue *TGUIDeserialisable::GetRequiredProperty(const PProperties *a_pProperties,
                                                              const PPropertyName &a_rName,
                                                              const TClass *a_pType) const
{
    const PPropertyValue *pValue = a_pProperties->GetProperty(a_rName);
    if (!pValue) {
        TGUIManager::Error(GetClass()->GetName(), TString8("Required property '") + a_rName + "' not specified");
        return TNULL;
    }

    if (!pValue->CanBeType(a_pType)) {
        TGUIManager::Error(GetClass()->GetName(), TString8("Incorrect type of '") + a_rName + "' property");
        return TNULL;
    }

    return pValue;
}

const PPropertyValue *TGUIDeserialisable::GetOptionalProperty(const PProperties *a_pProperties,
                                                              const TPString8 &a_rName,
                                                              const TClass *a_pType) const
{
    return GetOptionalProperty(a_pProperties, PPropertyName(a_rName), a_pType);
}

const PPropertyValue *TGUIDeserialisable::GetOptionalProperty(const PProperties *a_pProperties,
                                                              const TPString8 &a_rName,
                                                              const TPString8 &a_rSubName,
                                                              const TClass *a_pType) const
{
    return GetOptionalProperty(a_pProperties, PPropertyName(a_rName, a_rSubName), a_pType);
}

const PPropertyValue *TGUIDeserialisable::GetOptionalProperty(const PProperties *a_pProperties,
                                                              const PPropertyName &a_rName,
                                                              const TClass *a_pType) const
{
    const PPropertyValue *pValue = a_pProperties->GetProperty(a_rName);
    if (!pValue)
        return TNULL;

    if (!pValue->CanBeType(a_pType)) {
        TGUIManager::Error(GetClass()->GetName(), TString8("Incorrect type of '") + a_rName + "' property");
        return TNULL;
    }

    return pValue;
}

TINT TGUIDeserialisable::GetPropertyCount() const
{
    return GetPropertyInfoSet()->Size();
}

void TGUIDeserialisable::CreatePropertySets(PropertySet *&a_rpSet, PropertySet *&a_rpOrderedSet,
                                            const PropertySet &a_rcSpecs)
{
    a_rpSet = new PropertySet(4, 0);
    a_rpOrderedSet = new PropertySet(4, 0);

    PropertySet::Iterator it = a_rcSpecs.Begin();
    PropertySet::Iterator end = a_rcSpecs.End();
    for (; it.Index() != end.Index(); ++it)
        AddPropertySpec(a_rpSet, a_rpOrderedSet, (*it)->Clone());
}

TObject *PPropertyValue::Unk7F2612B4() const
{
    return GetTObject();
}

TObject *PPropertyValue::Unk7F2612D4() const
{
    return GetTObject();
}
