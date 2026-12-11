// Unit 0x7F26546C-0x7F266088: TGUIPropertySpec and TGUIPropertySpecSimple (OpenBarnyard's TGUIPropertySpec.cpp and TGUIPropertySpecSimple.cpp), split from game/TGUIScreen.cpp.
#include <new>
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIAudioContext.h"
#include "toshi/TGUISoundFactory.h"
#include "toshi/TGUIWindow.h"
#include "toshi/TGUIActionMap.h"
#include "toshi/TGUIInputContext.h"
#include "toshi/TStringManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"

// ---------------------------------------------------------------------------
// TGUIPropertySpec
// ---------------------------------------------------------------------------

extern TPString8 lbl_80197534 __asm__("lbl_80197534");

TGUIPropertySpec::TGUIPropertySpec(const TPString8 &a_rName)
    : TUnk7F26546C(PPropertyValue::TYPE_UNDEF)
{
    m_strName.m_pPtr = TNULL;
    m_strName = a_rName;
    m_strUnknown.m_pPtr = TNULL;
    m_strUnknown = lbl_80197534;
    m_bAutoInstall = TFALSE;
    m_pSourceClass = TNULL;
    m_iSortHint = 0;
    m_eKind = KIND_VALUE;
}

TGUIPropertySpec::TGUIPropertySpec(const TPString8 &a_rName, const TClass *a_pType,
                                   const TPString8 &a_rcUnknown, TBOOL a_bAutoInstall,
                                   const TClass *a_pSourceClass, TINT a_iSortHint)
    : TUnk7F26546C(a_pType)
{
    m_strName.m_pPtr = TNULL;
    m_strName = a_rName;
    m_strUnknown.m_pPtr = TNULL;
    m_strUnknown = a_rcUnknown;
    m_bAutoInstall = a_bAutoInstall;
    m_pSourceClass = a_pSourceClass;
    m_iSortHint = a_iSortHint;
    m_eKind = KIND_VALUE;
}

TGUIPropertySpec::TGUIPropertySpec(const TPString8 &a_rName, const TClass *a_pType,
                                   const TPString8 &a_rcUnknown, TBOOL a_bAutoInstall,
                                   const TClass *a_pSourceClass, TINT a_iSortHint,
                                   TINT a_iEnumCount, const TCHAR *const *a_ppEnumNames)
    : TUnk7F26546C(a_pType, a_rName, a_rcUnknown)
{
    m_bAutoInstall = a_bAutoInstall;
    m_pSourceClass = a_pSourceClass;
    m_iSortHint = a_iSortHint;
    m_eKind = KIND_ENUMERATED;
    m_iEnumCount = a_iEnumCount;
    m_pEnumNames = new TPString8[a_iEnumCount];
    for (TINT i = 0; i < m_iEnumCount; i++)
        m_pEnumNames[i] = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_ppEnumNames[i], TNULL);
}

TGUIPropertySpec::TGUIPropertySpec(const TGUIPropertySpec &a_rcOther)
    : TUnk7F26546C(a_rcOther)
{
    m_bAutoInstall = a_rcOther.m_bAutoInstall;
    m_pSourceClass = a_rcOther.m_pSourceClass;
    m_eKind = a_rcOther.m_eKind;
    switch (m_eKind) {
        case KIND_ENUMERATED:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            m_pEnumNames = new TPString8[m_iEnumCount];
            for (TINT i = 0; i < m_iEnumCount; i++)
                m_pEnumNames[i] = a_rcOther.m_pEnumNames[i];
            break;
        case KIND_CLASS_NAME:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            break;
    }
}

TGUIPropertySpec::~TGUIPropertySpec()
{
    if (m_eKind == KIND_ENUMERATED && m_pEnumNames)
        delete[] m_pEnumNames;
}

TGUIPropertySpec &TGUIPropertySpec::operator=(const TGUIPropertySpec &a_rcOther)
{
    m_pType = a_rcOther.m_pType;
    m_strName = a_rcOther.m_strName;
    m_strUnknown = a_rcOther.m_strUnknown;
    m_bAutoInstall = a_rcOther.m_bAutoInstall;
    m_pSourceClass = a_rcOther.m_pSourceClass;
    m_iSortHint = a_rcOther.m_iSortHint;
    switch (m_eKind) {
        case KIND_ENUMERATED:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            if (m_pEnumNames)
                delete[] m_pEnumNames;
            if (!a_rcOther.m_pEnumNames) {
                m_pEnumNames = TNULL;
            }
            else {
                m_pEnumNames = new TPString8[m_iEnumCount];
                for (TINT i = 0; i < m_iEnumCount; i++)
                    m_pEnumNames[i] = a_rcOther.m_pEnumNames[i];
            }
            break;
        case KIND_CLASS_NAME:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            break;
    }
    return *this;
}

TINT TGUIPropertySpec::GetEnumValue(const TPString8 &a_rName) const
{
    for (TINT i = 0; i < m_iEnumCount; i++) {
        if (m_pEnumNames[i] == a_rName)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// TGUIPropertySpecSimple
// ---------------------------------------------------------------------------

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPString8 &a_rName)
    : TGUIPropertySpec(a_rName), m_fnSet(TNULL), m_fnGet(TNULL)
{
}

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPString8 &a_rName, t_Setter a_pSetter,
                                               t_Getter a_pGetter, const TClass *a_pType,
                                               const TPString8 &a_rcCategory, TBOOL a_bAutoInstall,
                                               const TClass *a_pSourceClass, TINT a_iSortHint)
    : TGUIPropertySpec(a_rName, a_pType, a_rcCategory, a_bAutoInstall, a_pSourceClass, a_iSortHint),
      m_fnSet(a_pSetter), m_fnGet(a_pGetter)
{
}

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPString8 &a_rName, t_Setter a_pSetter,
                                               t_Getter a_pGetter, const TClass *a_pType,
                                               const TPString8 &a_rcCategory, TBOOL a_bAutoInstall,
                                               const TClass *a_pSourceClass, TINT a_iSortHint,
                                               TINT a_iEnumCount, const TCHAR *const *a_ppEnumNames)
    : TGUIPropertySpec(a_rName, a_pType, a_rcCategory, a_bAutoInstall, a_pSourceClass, a_iSortHint,
                       a_iEnumCount, a_ppEnumNames),
      m_fnSet(a_pSetter), m_fnGet(a_pGetter)
{
}

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TGUIPropertySpecSimple &a_rcOther)
    : TGUIPropertySpec(a_rcOther), m_fnSet(a_rcOther.m_fnSet), m_fnGet(a_rcOther.m_fnGet),
      m_fnValidate(a_rcOther.m_fnValidate)
{
}

TGUIPropertySpecSimple::~TGUIPropertySpecSimple() {}

TGUIPropertySpec *TGUIPropertySpecSimple::Clone() const
{
    return new TGUIPropertySpecSimple(*this);
}

void TGUIPropertySpecSimple::set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const
{
    (a_pObject->*m_fnSet)(a_rcValue);
}

PPropertyValue TGUIPropertySpecSimple::get(const TGUIDeserialisable *a_pObject) const
{
    return (a_pObject->*m_fnGet)();
}

TBOOL TGUIPropertySpecSimple::validate(const TGUIDeserialisable *a_pObject,
                                       const PPropertyValue &a_rcValue) const
{
    return (const_cast<TGUIDeserialisable *>(a_pObject)->*m_fnValidate)(a_rcValue);
}
