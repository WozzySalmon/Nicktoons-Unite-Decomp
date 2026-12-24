#ifndef TOSHI_HELPERS_H
#define TOSHI_HELPERS_H

// OpenBarnyard's Toshi/Helpers.h.

// Swaps two values. The temporary is assigned, not copy-constructed: for
// TVector2 (whose copy constructor goes through Set) that keeps the copies as
// word moves, as in the glow picture's TUnk7F21A4EC::PlaceCorner.
template <class T>
inline void TSwapValues(T &a_rA, T &a_rB)
{
    T temp;
    temp = a_rA;
    a_rA = a_rB;
    a_rB = temp;
}

#endif
