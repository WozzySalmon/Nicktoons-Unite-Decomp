#ifndef TOSHI_TSUMOFMINTERMS_H
#define TOSHI_TSUMOFMINTERMS_H

#include "toshi/TMinterm.h"

// A sum (OR) of TMinterms: the SKU condition of a top-level dialog, as in
// OpenBarnyard (Toshi/TSumOfMinterms.h). MakeFunctionString isn't decompiled
// yet: it keeps its address.
class TSumOfMinterms : public TArray<TMinterm> {
public:
    TSumOfMinterms() : TArray<TMinterm>(4, 1) {}

    TPString8 MakeFunctionString(const TCHAR *const *a_ppOpNames,
                                 const TArray<TPString8> &a_rcVarNames) const
        __asm__("fn_7F293DEC");
};

#endif
