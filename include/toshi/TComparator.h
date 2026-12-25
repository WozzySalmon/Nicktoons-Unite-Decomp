#ifndef TOSHI_TCOMPARATOR_H
#define TOSHI_TCOMPARATOR_H

#include "toshi/Defines.h"

// Compares two values of a type, by reference (the name is OpenBarnyard's).
// AModel::RemoveInstance shows the references: the pointer that comes out of a
// TRef gets a temporary of its own there.
template <class T>
struct TComparator {
    static TBOOL IsEqual(const T &a_rFirst, const T &a_rSecond) { return a_rFirst == a_rSecond; }
};

#endif
