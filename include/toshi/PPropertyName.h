#ifndef TOSHI_PPROPERTYNAME_H
#define TOSHI_PPROPERTYNAME_H

#include "toshi/TPString8.h"

// A name with an optional sub name ("name[subname]"), as in OpenBarnyard
// (Plugins/PPropertyParser/PPropertyName.h). The code is in
// src/toshi/PPropertyName.cpp, but for the destructor: it is the
// compiler-written one at 0x7F0288D4 (renamed _._13PPropertyName).
class PPropertyName {
public:
    PPropertyName();
    PPropertyName(const TPString8 &a_rName);
    PPropertyName(const TPString8 &a_rName, const TPString8 &a_rSubName);
    PPropertyName(const PPropertyName &a_rOther);
    ~PPropertyName();
    // Splits "name[subname]" into the two names.
    void Split(const TPString8 &a_rString);
    PPropertyName &operator=(const PPropertyName &a_rOther);
    TBOOL operator==(const PPropertyName &a_rOther) const;
    // OpenBarnyard's GetString: "name[subname]" as a pooled string.
    TPString8 GetString() const;

    // Orders by the pooled name, then by the sub name; an empty sub name
    // sorts before a non-empty one. This comparison is only inlined here.
    TINT Compare(const PPropertyName &a_rOther) const
    {
        TINT iResult = m_strName.Compare(a_rOther.m_strName);
        if (iResult == 0) {
            if (m_strSubName.GetString8().Length() == 0)
                iResult = -1;
            else if (a_rOther.m_strSubName.GetString8().Length() == 0)
                iResult = 1;
            else
                iResult = m_strSubName.Compare(a_rOther.m_strSubName);
        }
        return iResult;
    }

    const TPString8 &GetName() const { return m_strName; }
    const TPString8 &GetSubName() const { return m_strSubName; }

    TPString8 m_strName;    // 0x0
    TPString8 m_strSubName; // 0x4
};

// The text of a property name, as OpenBarnyard's operator+.
TString8 operator+(const TString8 &a_rString, const PPropertyName &a_rName);

#endif
