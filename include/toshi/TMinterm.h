#ifndef TOSHI_TMINTERM_H
#define TOSHI_TMINTERM_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TArray.h"

class TString8;

// One product term of the boolean function of a dialog's SKU condition, as in
// OpenBarnyard (Toshi/TMinterm.h): the variables in m_uiMask must have the
// values in m_uiValue. The code is in src/toshi/TMinterm.cpp.
class TMinterm {
public:
    enum OpName {
        OpName_True,
        OpName_False,
        OpName_And,
        OpName_Or,
        OpName_Not,
        OpName_Open,
        OpName_Close,
        OpName_NUMOF
    };

    // OpenBarnyard's constructor initialises both words (the game's new[]
    // zeroing loop in TGUIDialogBlock::Load confirms it).
    TMinterm() : m_uiMask(0), m_uiValue(0) {}

    // Copies one word after the other (the copies of TSumOfMinterms in
    // TGUIManager load and store each word in turn).
    TMinterm &operator=(const TMinterm &a_rOther)
    {
        m_uiMask = a_rOther.m_uiMask;
        m_uiValue = a_rOther.m_uiValue;
        return *this;
    }

    // Appends the term as text ("true", or the variables joined by "and").
    void MakeFunctionString(TString8 &a_rOutString, const TCHAR *const *a_ppOpNames,
                            const TArray<TPString8> &a_rcVarNames) const;

    // Not const: the arrays are in .data.
    static const TCHAR *ms_aEnglishOpNames[OpName_NUMOF];
    static const TCHAR *ms_aMathOpNames[OpName_NUMOF];

    TUINT m_uiMask;  // 0x0
    TUINT m_uiValue; // 0x4
};

#endif
