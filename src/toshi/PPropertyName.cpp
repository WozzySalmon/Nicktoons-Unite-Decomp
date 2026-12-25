// Unit 0x7F2869F8-0x7F287130 (was toshi/PPropertyName.cpp): OpenBarnyard's
// PPropertyName.cpp without the comparison operators the game didn't keep.

#include <new>
#include "toshi/PPropertyName.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

PPropertyName::PPropertyName()
{
}

PPropertyName::PPropertyName(const TPString8 &a_rName)
{
    Split(a_rName);
}

PPropertyName::PPropertyName(const TPString8 &a_rName, const TPString8 &a_rSubName)
    : m_strName(a_rName), m_strSubName(a_rSubName)
{
}

PPropertyName::PPropertyName(const PPropertyName &a_rOther)
    : m_strName(a_rOther.m_strName), m_strSubName(a_rOther.m_strSubName)
{
}

void PPropertyName::Split(const TPString8 &a_rString)
{
    TINT iOpenPos = a_rString.GetString8().Find('[', 0);

    if (iOpenPos == -1) {
        m_strName = a_rString;
        return;
    }

    m_strName = TPString8::Create(TStringPools::GetTPString8Pool(), a_rString.GetString8().Mid(0, iOpenPos));

    TINT iClosePos = a_rString.GetString8().Find(']', iOpenPos);

    if (iClosePos != -1)
        m_strSubName = TPString8::Create(TStringPools::GetTPString8Pool(),
                                         a_rString.GetString8().Mid(iOpenPos + 1, iClosePos - iOpenPos - 1));
}

TPString8 PPropertyName::GetString() const
{
    TString8 strResult(m_strName.GetString8().m_pBuffer);

    if (m_strSubName.GetString8().Length() != 0)
        strResult += TString8("[") + m_strSubName + "]";

    return TPString8::Create(TStringPools::GetTPString8Pool(), strResult);
}

PPropertyName &PPropertyName::operator=(const PPropertyName &a_rOther)
{
    m_strName = a_rOther.m_strName;
    m_strSubName = a_rOther.m_strSubName;
    return *this;
}

TBOOL PPropertyName::operator==(const PPropertyName &a_rOther) const
{
    return m_strName.Compare(a_rOther.m_strName) == 0 && m_strSubName.Compare(a_rOther.m_strSubName) == 0;
}

TString8 operator+(const TString8 &a_rString, const PPropertyName &a_rName)
{
    TString8 strResult(a_rString);
    strResult += a_rName.GetName().GetString8().m_pBuffer;

    if (a_rName.GetSubName().GetString8().Length() != 0)
        strResult += TString8("[") + a_rName.GetSubName().GetString8().m_pBuffer + "]";

    return strResult;
}
