#ifndef TOSHI_TSUMOFMINTERMS_H
#define TOSHI_TSUMOFMINTERMS_H

#include "toshi/TMinterm.h"

// A sum (OR) of TMinterms: the SKU condition of a top-level dialog, as in
// OpenBarnyard (Toshi/TSumOfMinterms.h). The code is in src/toshi/TMinterm.cpp.
class TSumOfMinterms : public TArray<TMinterm> {
public:
    TSumOfMinterms() : TArray<TMinterm>(4, 1) {}

    // The function as text: "(term) or (term)...".
    TPString8 MakeFunctionString(const TCHAR *const *a_ppOpNames, const TArray<TPString8> &a_rcVarNames) const;
    void MakeFunctionString(TString8 &a_rOutString, const TCHAR *const *a_ppOpNames,
                            const TArray<TPString8> &a_rcVarNames) const;
};

#endif
