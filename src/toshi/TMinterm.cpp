// Unit 0x7F293CE8-0x7F293F68 (was toshi/Unk7F293CE8.cpp): OpenBarnyard's
// TMinterm.cpp and the part of TSumOfMinterms.cpp the game kept, in one file
// (one "bad_alloc" in .rodata).

#include <new>
#include "toshi/TSumOfMinterms.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

const TCHAR *TMinterm::ms_aEnglishOpNames[OpName_NUMOF] = {"true", "false", " and ", " or ",
                                                                  "not ",  "(",     ")"};

const TCHAR *TMinterm::ms_aMathOpNames[OpName_NUMOF] = {"1", "0", " & ", " + ", "~", "(", ")"};

void TMinterm::MakeFunctionString(TString8 &a_rOutString, const TCHAR *const *a_ppOpNames,
                                  const TArray<TPString8> &a_rcVarNames) const
{
    if (m_uiMask == 0) {
        a_rOutString += a_ppOpNames[OpName_True];
        return;
    }

    if (m_uiMask == TUINT(-1) && m_uiValue == 0) {
        a_rOutString += a_ppOpNames[OpName_False];
        return;
    }

    TBOOL bAppended = TFALSE;
    for (TINT i = 0; i < a_rcVarNames.Size(); i++) {
        TUINT uiBit = 1 << i;
        if (uiBit & m_uiMask) {
            if (bAppended == TTRUE)
                a_rOutString += a_ppOpNames[OpName_And];
            if (!(uiBit & m_uiValue))
                a_rOutString += a_ppOpNames[OpName_Not];
            a_rOutString += a_rcVarNames[i].GetString();
            bAppended = TTRUE;
        }
    }
}

TPString8 TSumOfMinterms::MakeFunctionString(const TCHAR *const *a_ppOpNames,
                                             const TArray<TPString8> &a_rcVarNames) const
{
    TString8 strFunction;
    MakeFunctionString(strFunction, a_ppOpNames, a_rcVarNames);
    return TPString8::Create(TStringPools::GetTPString8Pool(), strFunction);
}

void TSumOfMinterms::MakeFunctionString(TString8 &a_rOutString, const TCHAR *const *a_ppOpNames,
                                        const TArray<TPString8> &a_rcVarNames) const
{
    if (Size() == 0) {
        a_rOutString += a_ppOpNames[TMinterm::OpName_True];
        return;
    }

    if (Size() == 1) {
        (*this)[0].MakeFunctionString(a_rOutString, a_ppOpNames, a_rcVarNames);
        return;
    }

    a_rOutString += a_ppOpNames[TMinterm::OpName_Open];
    (*this)[0].MakeFunctionString(a_rOutString, a_ppOpNames, a_rcVarNames);
    a_rOutString += a_ppOpNames[TMinterm::OpName_Close];

    for (TINT i = 1; i < Size(); i++) {
        a_rOutString += a_ppOpNames[TMinterm::OpName_Or];
        a_rOutString += a_ppOpNames[TMinterm::OpName_Open];
        (*this)[i].MakeFunctionString(a_rOutString, a_ppOpNames, a_rcVarNames);
        a_rOutString += a_ppOpNames[TMinterm::OpName_Close];
    }
}
