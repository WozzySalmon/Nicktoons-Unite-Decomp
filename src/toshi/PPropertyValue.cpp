// Unit 0x7F28A998-0x7F28CCCC (was game/Unk7F28A998.cpp): the property
// parser's PPropertyValue and the parts of PPropertyValueArray kept with it
// (OpenBarnyard's Plugins/PPropertyParser/PPropertyValue.cpp and
// PPropertyValueArray.cpp), and the TClass objects that are the plain
// values' types.

#include <new>
#include "toshi/PPropertyReader.h"
#include "toshi/TPString16.h"
#include "toshi/TMemory.h"
#include "toshi/TVector4.h"
#include "toshi/TQuaternion.h"

class TManagedPtr {
public:
    static TClass ms_oClass;
};

TClass PPropertyValue::ms_oClassINT("INT", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TINT), 4);
TClass PPropertyValue::ms_oClassUINT32("UINT32", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TUINT32), 4);
TClass PPropertyValue::ms_oClassFLOAT("FLOAT", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TFLOAT), 4);
TClass PPropertyValue::ms_oClassBOOL("BOOL", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TBOOL), 4);
TClass PPropertyValue::ms_oClassTPString8("TPString8", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TPString8), 4);
TClass PPropertyValue::ms_oClassTPString16("TPString16", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TPString16), 4);
TClass PPropertyValue::ms_oClassString16("String16", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TWCHAR *), 4);
TClass PPropertyValue::ms_oClassString16A("String16A", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(TWCHAR *), 4);
TClass PPropertyValue::ms_oClassPPropertyName("PPropertyName", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(PPropertyName), 4);
TClass PPropertyValue::ms_oClassPPropertyValueArray("PPropertyValueArray", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, sizeof(PPropertyValueArray), 4);

const TClass *PPropertyValue::TYPE_UNDEF = TNULL;
const TClass *PPropertyValue::TYPE_INT = &PPropertyValue::ms_oClassINT;
const TClass *PPropertyValue::TYPE_UINT32 = &PPropertyValue::ms_oClassUINT32;
const TClass *PPropertyValue::TYPE_FLOAT = &PPropertyValue::ms_oClassFLOAT;
const TClass *PPropertyValue::TYPE_BOOL = &PPropertyValue::ms_oClassBOOL;
const TClass *PPropertyValue::TYPE_TPSTRING8 = &PPropertyValue::ms_oClassTPString8;
const TClass *PPropertyValue::TYPE_TPSTRING16 = &PPropertyValue::ms_oClassTPString16;
const TClass *PPropertyValue::TYPE_STRING16 = &PPropertyValue::ms_oClassString16;
const TClass *PPropertyValue::TYPE_STRING16A = &PPropertyValue::ms_oClassString16A;
const TClass *PPropertyValue::TYPE_PROPS = &PProperties::ms_oClass;
const TClass *PPropertyValue::TYPE_PROPNAME = &PPropertyValue::ms_oClassPPropertyName;
const TClass *PPropertyValue::TYPE_ARRAY = &PPropertyValue::ms_oClassPPropertyValueArray;
const TClass *PPropertyValue::TYPE_MANAGEDPTR = &TManagedPtr::ms_oClass;

PPropertyValue::PPropertyValue()
{
    m_pType = TYPE_UNDEF;
    m_uValue.m_iValue = 0;
}

PPropertyValue::PPropertyValue(TINT a_iValue)
{
    m_pType = TYPE_INT;
    m_uValue.m_iValue = a_iValue;
}

PPropertyValue::PPropertyValue(TUINT32 a_uiValue)
{
    m_pType = TYPE_UINT32;
    m_uValue.m_uiValue = a_uiValue;
}

PPropertyValue::PPropertyValue(TFLOAT a_fValue)
{
    m_pType = TYPE_FLOAT;
    m_uValue.m_fValue = a_fValue;
}

PPropertyValue::PPropertyValue(unsigned char a_bValue)
{
    m_pType = TYPE_BOOL;
    m_uValue.m_bValue = a_bValue;
}

PPropertyValue::PPropertyValue(const TPString8 &a_rcValue)
{
    m_pType = TYPE_TPSTRING8;
    new (&m_uValue) TPString8();
    GetTPString8() = a_rcValue;
}

PPropertyValue::PPropertyValue(TWCHAR *a_wszValue, TBOOL a_bOwned)
{
    m_pType = a_bOwned ? TYPE_STRING16A : TYPE_STRING16;
    m_uValue.m_wszValue = a_wszValue;
}

PPropertyValue::PPropertyValue(PProperties *a_pProperties)
{
    m_pType = TYPE_PROPS;
    new (&m_uValue) TRef<PProperties>();
    GetPropertiesMP() = a_pProperties;
}

PPropertyValue::PPropertyValue(PPropertyValueArray *a_pArray)
{
    m_pType = TYPE_ARRAY;
    new (&m_uValue) TRef<PPropertyValueArray>();
    GetPropArrayMP() = a_pArray;
}

PPropertyValue::PPropertyValue(const PPropertyName &a_rcName)
{
    m_pType = TYPE_PROPNAME;
    m_uValue.m_pName = new PPropertyName(a_rcName);
}

PPropertyValue::PPropertyValue(TObject *a_pObject)
{
    if (a_pObject)
        m_pType = a_pObject->GetClass();
    else
        m_pType = TYPE_UNDEF;

    m_uValue.m_pValue = a_pObject;
}

PPropertyValue::PPropertyValue(const PPropertyValue &a_rcOther)
{
    m_pType = TYPE_UNDEF;
    Assign(a_rcOther);
}

// Releases the value of a type that holds a reference: a pooled string, a
// counted pointer, a property name or a TManagedPtr type's counted block.
inline void PPropertyValue::ReleaseReference()
{
    const TClass *pType = m_pType;

    if (pType == TYPE_TPSTRING8) {
        GetTPString8().Decrement();
    } else if (pType == TYPE_TPSTRING16) {
        GetTPString16().Decrement();
    } else if (pType == TYPE_PROPS) {
        GetPropertiesMP().Release();
    } else if (pType == TYPE_ARRAY) {
        GetPropArrayMP() = (PPropertyValueArray *)TNULL;
    } else if (pType == TYPE_PROPNAME) {
        if (m_uValue.m_pName)
            delete m_uValue.m_pName;
    } else if (pType->IsA(TYPE_MANAGEDPTR)) {
        if (m_uValue.m_pManaged && m_uValue.m_pManaged->DecRefCount() == 0)
            delete m_uValue.m_pManaged;
    }
}

PPropertyValue::~PPropertyValue()
{
    const TClass *pType = m_pType;

    if (pType == TYPE_UNDEF || pType == TYPE_INT || pType == TYPE_UINT32 || pType == TYPE_FLOAT ||
        pType == TYPE_BOOL || pType == TYPE_STRING16)
        return;

    if (pType == TYPE_STRING16A)
        TFree(m_uValue.m_pValue);
    else
        ReleaseReference();
}

PPropertyValue &PPropertyValue::operator=(TINT a_iValue)
{
    SetInteger(a_iValue);
    return *this;
}

PPropertyValue &PPropertyValue::operator=(const TWCHAR *a_wszValue)
{
    SetString16(const_cast<TWCHAR *>(a_wszValue));
    return *this;
}

PPropertyValue &PPropertyValue::operator=(const PPropertyValue &a_rcOther)
{
    Assign(a_rcOther);
    return *this;
}

PPropertyValue &PPropertyValue::operator=(PPropertyValueArray *a_pArray)
{
    SetArray(a_pArray);
    return *this;
}

TBOOL PPropertyValue::IsDefined() const
{
    return m_pType != TYPE_UNDEF;
}

TBOOL PPropertyValue::IsEmpty() const
{
    if (m_pType == TYPE_TPSTRING8)
        return GetTPString8().GetString8().Length() == 0;

    if (m_pType == TYPE_TPSTRING16)
        return GetTPString16().GetString16().Length() == 0;

    if (m_pType == TYPE_STRING16)
        return GetString16() == TNULL || *GetString16() == L'\0';

    if (m_pType == TYPE_STRING16A)
        return GetString16() == TNULL || *GetString16() == L'\0';

    if (m_pType == TYPE_INT)
        return TFALSE;

    if (m_pType == TYPE_UINT32)
        return TFALSE;

    if (m_pType == TYPE_FLOAT)
        return TFALSE;

    if (m_pType == TYPE_BOOL)
        return TFALSE;

    if (m_pType == TYPE_PROPS)
        return GetProperties() == TNULL;

    if (m_pType == TYPE_PROPNAME)
        return m_uValue.m_pName == TNULL || m_uValue.m_pName->GetName().GetString8().Length() == 0;

    if (m_pType == TYPE_ARRAY)
        return GetArray() == TNULL || GetArray()->Size() == 0;

    if (m_pType == TYPE_UNDEF)
        return TTRUE;

    return m_uValue.m_pValue == TNULL;
}

TBOOL PPropertyValue::IsType(const TClass *a_pType) const
{
    return m_pType == a_pType;
}

TBOOL PPropertyValue::CanBeType(const TClass *a_pType) const
{
    if (a_pType == TYPE_UNDEF)
        return TTRUE;

    const TClass *pType = m_pType;

    if (pType == TYPE_INT)
        return a_pType == TYPE_INT || a_pType == TYPE_UINT32 ||
               (a_pType == TYPE_FLOAT && !(TFLOAT(m_uValue.m_iValue) >= 1e+08f));

    if (pType == TYPE_UINT32)
        return a_pType == TYPE_INT || a_pType == TYPE_UINT32 ||
               (a_pType == TYPE_FLOAT && !(TFLOAT(m_uValue.m_iValue) >= 1e+08f));

    if (pType == TYPE_FLOAT)
        return a_pType == TYPE_FLOAT ||
               (a_pType == TYPE_INT && TFLOAT(TINT(m_uValue.m_fValue)) == m_uValue.m_fValue);

    if (pType == TYPE_BOOL)
        return a_pType == TYPE_BOOL || a_pType == TYPE_INT || a_pType == TYPE_FLOAT;

    if (pType == TYPE_TPSTRING8)
        return a_pType == TYPE_TPSTRING8;

    if (pType == TYPE_STRING16)
        return a_pType == TYPE_STRING16 || a_pType == TYPE_STRING16A;

    // Empty values can be of any type.
    return a_pType == pType || pType->IsA(a_pType) || m_uValue.m_pValue == TNULL;
}

const TClass *PPropertyValue::GetType() const
{
    return m_pType;
}

TINT PPropertyValue::GetInteger() const
{
    if (m_pType == TYPE_INT || m_pType == TYPE_UINT32)
        return m_uValue.m_iValue;

    if (m_pType == TYPE_FLOAT)
        return TINT(m_uValue.m_fValue);

    return 0;
}

TUINT PPropertyValue::GetUINT32() const
{
    if (m_pType == TYPE_INT || m_pType == TYPE_UINT32)
        return m_uValue.m_uiValue;

    if (m_pType == TYPE_FLOAT)
        return TUINT32(m_uValue.m_fValue);

    return 0;
}

TFLOAT PPropertyValue::GetFloat() const
{
    if (m_pType == TYPE_INT)
        return TFLOAT(m_uValue.m_iValue);

    if (m_pType == TYPE_UINT32)
        return TFLOAT(m_uValue.m_uiValue);

    if (m_pType == TYPE_FLOAT)
        return m_uValue.m_fValue;

    return 0.0f;
}

TBOOL PPropertyValue::GetBoolean() const
{
    if (m_pType == TYPE_INT)
        return m_uValue.m_iValue != 0;

    if (m_pType == TYPE_UINT32)
        return m_uValue.m_iValue != 0;

    if (m_pType == TYPE_FLOAT)
        return m_uValue.m_fValue != 0.0f;

    if (m_pType == TYPE_BOOL)
        return m_uValue.m_bValue;

    return TFALSE;
}

TPString8 &PPropertyValue::GetTPString8()
{
    static TPString8 s_strEmpty(TNULL);

    if (m_pType == TYPE_TPSTRING8)
        return *reinterpret_cast<TPString8 *>(&m_uValue);

    return s_strEmpty;
}

TPString16 &PPropertyValue::GetTPString16()
{
    static TPString16 s_strEmpty(TNULL);

    if (m_pType == TYPE_TPSTRING16)
        return *reinterpret_cast<TPString16 *>(&m_uValue);

    return s_strEmpty;
}

TWCHAR *PPropertyValue::GetString16()
{
    if (m_pType == TYPE_STRING16 || m_pType == TYPE_STRING16A)
        return m_uValue.m_wszValue;

    return TNULL;
}

const TPString8 &PPropertyValue::GetTPString8() const
{
    static TPString8 s_strEmpty(TNULL);

    if (m_pType == TYPE_TPSTRING8)
        return *reinterpret_cast<const TPString8 *>(&m_uValue);

    return s_strEmpty;
}

const TPString16 &PPropertyValue::GetTPString16() const
{
    static TPString16 s_strEmpty(TNULL);

    if (m_pType == TYPE_TPSTRING16)
        return *reinterpret_cast<const TPString16 *>(&m_uValue);

    return s_strEmpty;
}

const TWCHAR *PPropertyValue::GetString16() const
{
    if (m_pType == TYPE_STRING16 || m_pType == TYPE_STRING16A)
        return m_uValue.m_wszValue;

    return TNULL;
}

PProperties *PPropertyValue::GetProperties() const
{
    if (m_pType == TYPE_PROPS)
        return static_cast<PProperties *>(m_uValue.m_pValue);

    return TNULL;
}

const PPropertyName *PPropertyValue::GetPropertyName() const
{
    return m_uValue.m_pName;
}

PPropertyValueArray *PPropertyValue::GetArray() const
{
    return static_cast<PPropertyValueArray *>(m_uValue.m_pValue);
}

TObject *PPropertyValue::GetTObject() const
{
    if (m_pType == TYPE_UNDEF)
        return TNULL;

    return static_cast<TObject *>(m_uValue.m_pValue);
}

TRef<PProperties> &PPropertyValue::GetPropertiesMP()
{
    return *reinterpret_cast<TRef<PProperties> *>(&m_uValue);
}

TRef<PPropertyValueArray> &PPropertyValue::GetPropArrayMP()
{
    return *reinterpret_cast<TRef<PPropertyValueArray> *>(&m_uValue);
}

TBOOL PPropertyValue::GetValue(TINT &a_rOut) const
{
    if (!CanBeType(TYPE_INT))
        return TFALSE;

    a_rOut = GetInteger();
    return TTRUE;
}

TBOOL PPropertyValue::GetValue(TUINT32 &a_rOut) const
{
    if (!CanBeType(TYPE_UINT32))
        return TFALSE;

    a_rOut = GetUINT32();
    return TTRUE;
}

TBOOL PPropertyValue::GetValue(TFLOAT &a_rOut) const
{
    if (!CanBeType(TYPE_FLOAT))
        return TFALSE;

    a_rOut = GetFloat();
    return TTRUE;
}

TBOOL PPropertyValue::GetBooleanValue(TBOOL &a_rOut) const
{
    if (!CanBeType(TYPE_BOOL))
        return TFALSE;

    a_rOut = GetBoolean();
    return TTRUE;
}

TBOOL PPropertyValue::GetValue(TPString8 &a_rOut) const
{
    if (CanBeType(TYPE_TPSTRING8)) {
        a_rOut = GetTPString8();
        return TTRUE;
    }

    return TFALSE;
}

TBOOL PPropertyValue::GetTVector3(TVector4 &a_rOut) const
{
    if (!IsType(TYPE_ARRAY))
        return TFALSE;

    return GetArray()->GetTVector3(a_rOut);
}

TBOOL PPropertyValue::GetTQuaternion(TQuaternion &a_rOut) const
{
    if (!IsType(TYPE_ARRAY))
        return TFALSE;

    return GetArray()->GetTQuaternion(a_rOut);
}

void PPropertyValue::SetUndef()
{
    ChangeType(TYPE_UNDEF);
}

void PPropertyValue::SetInteger(TINT a_iValue)
{
    ChangeType(TYPE_INT);
    m_uValue.m_iValue = a_iValue;
}

void PPropertyValue::SetTPString8(const TPString8 &a_rcValue)
{
    ChangeType(TYPE_TPSTRING8);
    GetTPString8() = a_rcValue;
}

void PPropertyValue::SetString16(TWCHAR *a_wszValue)
{
    ChangeType(TYPE_STRING16);
    m_uValue.m_wszValue = a_wszValue;
}

void PPropertyValue::SetString16A(TWCHAR *a_wszValue)
{
    ChangeType(TYPE_STRING16A);
    m_uValue.m_wszValue = a_wszValue;
}

void PPropertyValue::SetArray(PPropertyValueArray *a_pArray)
{
    ChangeType(TYPE_ARRAY);
    GetPropArrayMP() = a_pArray;
}

void PPropertyValue::SetTObject(TObject *a_pObject)
{
    if (!a_pObject)
        ChangeType(&TObject::ms_oClass);
    else
        ChangeType(a_pObject->GetClass());

    m_uValue.m_pValue = a_pObject;
}

TBOOL PPropertyValue::ChangeType(const TClass *a_pType)
{
    if (m_pType == TYPE_STRING16A) {
        TFree(m_uValue.m_pValue);
        m_uValue.m_pValue = TNULL;
    }

    if (m_pType != a_pType) {
        const TClass *pType = m_pType;
        if (!(pType == TYPE_UNDEF || pType == TYPE_INT || pType == TYPE_UINT32 || pType == TYPE_FLOAT ||
              pType == TYPE_BOOL || pType == TYPE_STRING16 || pType == TYPE_STRING16A))
            ReleaseReference();

        if (a_pType == TYPE_UNDEF || a_pType == TYPE_INT || a_pType == TYPE_UINT32 || a_pType == TYPE_FLOAT ||
            a_pType == TYPE_BOOL || a_pType == TYPE_STRING16) {
        } else if (a_pType == TYPE_STRING16A) {
            m_uValue.m_pValue = TNULL;
        } else if (a_pType == TYPE_TPSTRING8) {
            new (&m_uValue) TPString8();
        } else if (a_pType == TYPE_TPSTRING16) {
            new (&m_uValue) TPString16();
        } else if (a_pType == TYPE_PROPS) {
            new (&m_uValue) TRef<PProperties>();
        } else if (a_pType == TYPE_ARRAY) {
            new (&m_uValue) TRef<PPropertyValueArray>();
        } else if (a_pType == TYPE_PROPNAME || m_pType->IsA(TYPE_MANAGEDPTR)) {
            m_uValue.m_pValue = TNULL;
        }

        m_pType = a_pType;
        return TTRUE;
    }

    return TFALSE;
}

void PPropertyValue::Assign(const PPropertyValue &a_rcOther)
{
    ChangeType(a_rcOther.m_pType);

    if (m_pType == TYPE_TPSTRING8) {
        GetTPString8() = a_rcOther.GetTPString8();
    } else if (m_pType == TYPE_TPSTRING16) {
        GetTPString16() = a_rcOther.GetTPString16();
    } else if (m_pType == TYPE_STRING16) {
        m_uValue.m_wszValue = const_cast<TWCHAR *>(a_rcOther.GetString16());
    } else if (m_pType == TYPE_STRING16A) {
        // The copy doesn't own the string.
        m_pType = TYPE_STRING16;
        m_uValue.m_wszValue = const_cast<TWCHAR *>(a_rcOther.GetString16());
    } else if (m_pType == TYPE_INT || m_pType == TYPE_UINT32) {
        m_uValue.m_iValue = a_rcOther.m_uValue.m_iValue;
    } else if (m_pType == TYPE_FLOAT) {
        m_uValue.m_fValue = a_rcOther.m_uValue.m_fValue;
    } else if (m_pType == TYPE_BOOL) {
        m_uValue.m_bValue = a_rcOther.m_uValue.m_bValue;
    } else if (m_pType == TYPE_PROPS) {
        GetPropertiesMP() = a_rcOther.GetProperties();
    } else if (m_pType == TYPE_PROPNAME) {
        m_uValue.m_pName = new PPropertyName(*a_rcOther.m_uValue.m_pName);
    } else if (m_pType == TYPE_ARRAY) {
        GetPropArrayMP() = a_rcOther.GetArray();
    } else if (m_pType != TYPE_UNDEF) {
        if (m_pType->IsA(TYPE_MANAGEDPTR)) {
            m_uValue.m_pManaged = a_rcOther.m_uValue.m_pManaged;
            if (m_uValue.m_pManaged)
                m_uValue.m_pManaged->IncRefCount();
        } else {
            m_uValue.m_pValue = a_rcOther.m_uValue.m_pValue;
        }
    }
}

// Dead-stripped: only its strings are left in .rodata.
TString8 PPropertyValue::ToString() const
{
    TString8 strResult;
    const TClass *pType = m_pType;

    if (pType == TYPE_TPSTRING8)
        strResult = GetTPString8().GetString8();
    else if (pType == TYPE_TPSTRING16)
        strResult = TString8(GetTPString16().GetString16().GetString());
    else if (pType == TYPE_STRING16 || pType == TYPE_STRING16A)
        strResult = TString8(GetString16());
    else if (pType == TYPE_INT || pType == TYPE_UINT32)
        strResult.Format("%i", m_uValue.m_iValue);
    else if (pType == TYPE_FLOAT)
        strResult.Format("%f", m_uValue.m_fValue);
    else if (pType == TYPE_BOOL)
        strResult = m_uValue.m_bValue ? "true" : "false";
    else if (pType == TYPE_PROPS)
        strResult.Format("(Properties)%x", GetProperties());
    else if (pType == TYPE_PROPNAME)
        strResult.Format("(PropName)%x", m_uValue.m_pName);
    else if (pType == TYPE_ARRAY)
        strResult.Format("(PropArray size %i)", GetArray()->Size());
    else if (pType == TYPE_UNDEF)
        strResult = "null";
    else
        strResult.Format("(%s)%x", m_uValue.m_pValue ? pType->GetName() : "TNULL", m_uValue.m_pValue);

    return strResult;
}

const TCHAR *PPropertyValue::ToString(const TClass *a_pType)
{
    if (a_pType == TYPE_UNDEF)
        return "TNULL";

    return a_pType->GetName();
}

TBOOL PPropertyValueArray::GetTVector3(TVector4 &a_rOut) const
{
    if (CanBeTypeArray(PPropertyValue::TYPE_FLOAT, 3)) {
        a_rOut.x = (*this)[0].GetFloat();
        a_rOut.y = (*this)[1].GetFloat();
        a_rOut.z = (*this)[2].GetFloat();
        return TTRUE;
    }

    // The w of a 4 number array is ignored.
    if (CanBeTypeArray(PPropertyValue::TYPE_FLOAT, 4)) {
        a_rOut.x = (*this)[0].GetFloat();
        a_rOut.y = (*this)[1].GetFloat();
        a_rOut.z = (*this)[2].GetFloat();
        return TTRUE;
    }

    return TFALSE;
}

TBOOL PPropertyValueArray::GetTQuaternion(TQuaternion &a_rOut) const
{
    if (CanBeTypeArray(PPropertyValue::TYPE_FLOAT, 3)) {
        a_rOut.x = (*this)[0].GetFloat();
        a_rOut.y = (*this)[1].GetFloat();
        a_rOut.z = (*this)[2].GetFloat();
        a_rOut.w = 1.0f;
        return TTRUE;
    }

    if (CanBeTypeArray(PPropertyValue::TYPE_FLOAT, 4)) {
        a_rOut.x = (*this)[0].GetFloat();
        a_rOut.y = (*this)[1].GetFloat();
        a_rOut.z = (*this)[2].GetFloat();
        a_rOut.w = (*this)[3].GetFloat();
        return TTRUE;
    }

    return TFALSE;
}

TBOOL PPropertyValueArray::CanBeTypeArray(const TClass *a_pType, TINT a_iSize) const
{
    TINT iSize = Size();

    if (a_iSize != -1 && iSize != a_iSize)
        return TFALSE;

    for (TINT i = 0; i < iSize; i++) {
        if (!(*this)[i].CanBeType(a_pType))
            return TFALSE;
    }

    return TTRUE;
}
