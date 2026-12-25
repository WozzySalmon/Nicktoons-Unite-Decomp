// Unit 0x7F284E8C-0x7F2867F0: PProperties and the property-value converter,
// from OpenBarnyard's Plugins/PPropertyParser/PProperties.cpp.
#include <new>
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"

PProperties *PRawPropertyReader::CreateProperties(void *a_pSymbol)
{
    PProperties *pProperties = new PProperties();
    PProperties::LoadFromSymbol(a_pSymbol, *pProperties);
    return pProperties;
}

PPropertyName *PRawPropertyReader::CreateName(const PRawPropertyName &a_rcName)
{
    return new PPropertyName(TPString8::Create(TStringPools::GetTPString8Pool(), a_rcName.m_szName),
                             TPString8::Create(TStringPools::GetTPString8Pool(), a_rcName.m_szSubName));
}

PPropertyValueArray *PRawPropertyReader::CreateArray(const PRawPropertyArray &a_rcValues)
{
    PPropertyValueArray *pArray = new PPropertyValueArray(a_rcValues.m_iCount);
    for (TUINT32 i = 0; i < (TUINT32)a_rcValues.m_iCount; i++) {
        PPropertyValue *pValue = CreateValue(a_rcValues.m_pValues[i]);
        pArray->Push(*pValue);
        delete pValue;
    }
    return pArray;
}

TPString8 PRawPropertyReader::CreateString(const PRawPropertyString &a_rcString)
{
    return TPString8::Create(TStringPools::GetTPString8Pool(), a_rcString.m_szString);
}

PPropertyValue *PRawPropertyReader::CreateValue(const PRawPropertyValue &a_rcValue)
{
    PPropertyValue *pResult = TNULL;
    switch ((TUINT)a_rcValue.m_sRaw.m_iType) {
    case 0:
        pResult = new PPropertyValue((TINT)a_rcValue.m_sRaw.m_uValue.m_iValue);
        break;
    case 1:
        pResult = new PPropertyValue((TUINT32)a_rcValue.m_sRaw.m_uValue.m_uiValue);
        break;
    case 2:
        pResult = new PPropertyValue(a_rcValue.m_sRaw.m_uValue.m_fValue);
        break;
    case 3: {
        TINT bValue = 1;
        if (a_rcValue.m_sRaw.m_uValue.m_iValue == 0)
            bValue = 0;
        pResult = new PPropertyValue((unsigned char)bValue);
        break;
    }
    case 4:
        pResult = new PPropertyValue(CreateProperties(a_rcValue.m_sRaw.m_uValue.m_pSymbol));
        break;
    case 5: {
        PPropertyName *pName = CreateName(*a_rcValue.m_sRaw.m_uValue.m_pName);
        pResult = new PPropertyValue(*pName);
        if (pName != TNULL)
            delete pName;
        break;
    }
    case 7:
        pResult = new PPropertyValue(CreateString(a_rcValue.m_oString));
        break;
    case 6:
        pResult = new PPropertyValue(CreateArray(*a_rcValue.m_sRaw.m_uValue.m_pArray));
        break;
    }
    return pResult;
}

TBOOL PProperties::LoadFromSymbol(void *a_pSymbol, PProperties &a_rOut)
{
    PRawPropertyReader &rSymbol = *static_cast<PRawPropertyReader *>(a_pSymbol);
    TQList<PProperty>::TNode &rRoot = a_rOut.m_llProperties.m_oRoot;
    TINT i = 0;
    while (i < rSymbol.m_iCount) {
        PPropertyValue *pValue = PRawPropertyReader::CreateValue(*rSymbol.m_pEntries[i].m_pValue);
        PPropertyName *pName = PRawPropertyReader::CreateName(*rSymbol.m_pEntries[i].m_pName);
        PProperty *pProperty = new PProperty(*pName, *pValue);
        pProperty->m_pNext = static_cast<PProperty *>(&rRoot);
        pProperty->m_pPrev = rRoot.m_pPrev;
        pProperty->m_pPrev->m_pNext = pProperty;
        rRoot.m_pPrev = pProperty;
        delete pValue;
        delete pName;
        i++;
    }
    return TTRUE;
}

TDEFINE_CLASS(PProperties, TObject, 0x10000, 4);

PProperty::PProperty(const PPropertyName &a_rcName, const PPropertyValue &a_rcValue)
    : m_oName(a_rcName), m_oValue(a_rcValue)
{
}

PProperties::PProperties()
    : m_pParent(TNULL), m_iNumProperties(0)
{
}

PProperties::PProperties(PProperties *a_pParent)
    : m_pParent(a_pParent), m_iNumProperties(0)
{
}

PProperties::~PProperties()
{
    Clear();
}

void PProperties::Clear()
{
    TQList<PProperty>::Iterator it = m_llProperties.Begin();
    TQList<PProperty>::Iterator end = m_llProperties.End();
    while (it != end) {
        PProperty *pCurrent = it++;
        if (pCurrent) {
            pCurrent->~PProperty();
            pCurrent->Remove();
            TFree(pCurrent);
        }
    }
    m_iNumProperties = 0;
}

const PPropertyValue *PProperties::GetProperty(const TPString8 &a_rcName) const
{
    PPropertyName oName(a_rcName);
    return GetProperty(oName);
}

const PPropertyValue *PProperties::GetProperty(const TPString8 &a_rcName,
                                                const TPString8 &a_rcSubName) const
{
    PPropertyName oName(a_rcName, a_rcSubName);
    return GetProperty(oName);
}

const PPropertyValue *PProperties::GetProperty(const PPropertyName &a_rcName) const
{
    TQList<PProperty> &rList = const_cast<TQList<PProperty> &>(m_llProperties);
    TQList<PProperty>::Iterator it = rList.Begin();
    TQList<PProperty>::Iterator end = rList.End();
    while (it != end) {
        if (it->GetName() == a_rcName)
            return &it->GetValue();
        ++it;
    }
    return TNULL;
}

void PProperties::AddCommentedProperty(const PPropertyName &a_rcName,
                                       const PPropertyValue &a_rcValue,
                                       const TPString8 &a_rcComment, TINT a_iLine)
{
    PProperty *pProperty = new PProperty(a_rcName, a_rcValue);
    m_llProperties.Push(pProperty);
    m_iNumProperties++;
}

void PProperties::AddProperty(const TPString8 &a_rcName, const PPropertyValue &a_rcValue)
{
    AddProperty(PPropertyName(a_rcName), a_rcValue);
}

void PProperties::AddProperty(const TPString8 &a_rcName, const TPString8 &a_rcSubName,
                              const PPropertyValue &a_rcValue)
{
    AddProperty(PPropertyName(a_rcName, a_rcSubName), a_rcValue);
}

void PProperties::AddProperty(const PPropertyName &a_rcName, const PPropertyValue &a_rcValue)
{
    PProperty *pProperty = new PProperty(a_rcName, a_rcValue);
    m_llProperties.Push(pProperty);
    m_iNumProperties++;
}

const PPropertyValue *PProperties::GetOptionalProperty(const TPString8 &a_rcName,
                                                        const TClass *a_pType) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue == TNULL)
        return TNULL;
    return pValue->GetType() == a_pType ? pValue : TNULL;
}

const PPropertyValue *PProperties::GetRequiredProperty(const TPString8 &a_rcName,
                                                        const TClass *a_pType) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue == TNULL)
        return TNULL;
    return pValue->GetType() == a_pType ? pValue : TNULL;
}

const PPropertyValue *PProperties::GetOptionalProperty(const TPString8 &a_rcName,
                                                        const TPString8 &a_rcSubName,
                                                        const TClass *a_pType) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName, a_rcSubName);
    if (pValue == TNULL)
        return TNULL;
    return pValue->GetType() == a_pType ? pValue : TNULL;
}

const PProperty *PProperties::FindProperty(const TPString8 &a_rcName,
                                           TQList<PProperty>::Iterator &a_rIt) const
{
    TQList<PProperty> &rList = const_cast<TQList<PProperty> &>(m_llProperties);
    TQList<PProperty>::Iterator end = rList.End();
    while (a_rIt != end) {
        PProperty *pProperty = a_rIt.m_pPtr;
        if (pProperty->m_oName.m_strName.GetPtr() == a_rcName.GetPtr()) {
            if (pProperty)
                ++a_rIt;
            return pProperty;
        }
        ++a_rIt;
    }
    a_rIt = end;
    return TNULL;
}

PProperties *PProperties::GetNextProperties(const TPString8 &a_rcName, void **a_ppState) const
{
    TQList<PProperty>::Iterator &rIt = *static_cast<TQList<PProperty>::Iterator *>(static_cast<void *>(a_ppState));
    const PProperty *pProperty = FindProperty(a_rcName, rIt);
    return pProperty ? pProperty->GetValue().GetProperties() : TNULL;
}

void PProperties::Sort()
{
    PPropertySortedArray oSorted(m_iNumProperties);
    while (!m_llProperties.IsEmpty()) {
        PProperty *pProperty = m_llProperties.RemoveHead();
        oSorted.Insert(pProperty->GetName(), pProperty);
    }
    TArray<PPropertySortEntry>::Iterator it = oSorted.Begin();
    TArray<PPropertySortEntry>::Iterator end = oSorted.End();
    for (; it != end; ++it)
        m_llProperties.Push(it->pProperty);
}

PProperties *PProperties::GetPropertiesNamed(const TPString8 &a_rcName)
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->IsType(PPropertyValue::TYPE_PROPS))
        return pValue->GetProperties();
    return TNULL;
}

TBOOL PProperties::GetOptionalPropertyBool(TBOOL &a_rOut, const TPString8 &a_rcName) const
{
    return GetBoolValueOrFalse(a_rOut, a_rcName, TFALSE);
}

TBOOL PProperties::GetOptionalPropertyValue(TINT &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TFALSE);
}

TBOOL PProperties::GetOptionalPropertyValue(TUINT32 &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TFALSE);
}

TBOOL PProperties::GetOptionalPropertyValue(TFLOAT &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TFALSE);
}

TBOOL PProperties::GetOptionalPropertyValue(TPString8 &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TFALSE);
}

TBOOL PProperties::GetOptionalPropertyValue(TVector4 &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TFALSE);
}

TBOOL PProperties::GetOptionalPropertyValue(TQuaternion &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TFALSE);
}

TBOOL PProperties::GetRequiredPropertyBool(TBOOL &a_rOut, const TPString8 &a_rcName) const
{
    return GetBoolValueOrFalse(a_rOut, a_rcName, TTRUE);
}

TBOOL PProperties::GetRequiredPropertyValue(TINT &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TTRUE);
}

TBOOL PProperties::GetRequiredPropertyValue(TFLOAT &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TTRUE);
}

TBOOL PProperties::GetRequiredPropertyValue(TPString8 &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TTRUE);
}

TBOOL PProperties::GetRequiredPropertyValue(TVector4 &a_rOut, const TPString8 &a_rcName) const
{
    return GetPropertyValueOrFalse(a_rOut, a_rcName, TTRUE);
}

TBOOL PProperties::GetBoolValueOrFalse(TBOOL &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->GetBooleanValue(a_rOut))
        return TTRUE;
    return TFALSE;
}

TBOOL PProperties::GetPropertyValueOrFalse(TINT &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->GetValue(a_rOut))
        return TTRUE;
    return TFALSE;
}

TBOOL PProperties::GetPropertyValueOrFalse(TUINT32 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->GetValue(a_rOut))
        return TTRUE;
    return TFALSE;
}

TBOOL PProperties::GetPropertyValueOrFalse(TFLOAT &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->GetValue(a_rOut))
        return TTRUE;
    return TFALSE;
}

TBOOL PProperties::GetPropertyValueOrFalse(TPString8 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->GetValue(a_rOut))
        return TTRUE;
    return TFALSE;
}

TBOOL PProperties::GetPropertyValueOrFalse(TVector4 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->GetTVector3(a_rOut))
        return TTRUE;
    return TFALSE;
}

TBOOL PProperties::GetPropertyValueOrFalse(TQuaternion &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const
{
    const PPropertyValue *pValue = GetProperty(a_rcName);
    if (pValue && pValue->GetTQuaternion(a_rOut))
        return TTRUE;
    return TFALSE;
}

// The original's "%i" belongs to no function left in the file (a stripped
// one that formatted an integer property).
static TSTRIPPED const TCHAR *PProperties_StrippedIntFormat() { return "%i"; }
