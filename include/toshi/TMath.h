#ifndef TOSHI_TMATH_H
#define TOSHI_TMATH_H

#include "toshi/Defines.h"

// Toshi's maths helpers, as in OpenBarnyard's TMathInline.h, with only what
// the decompiled code uses so far.
namespace TMath {

// Returns a when both are equal. OpenBarnyard has (b < a) ? b : a; the
// compare and the branches in AParticleDrag::Apply (a <= b jumps to a)
// need this form.
template <class T>
inline const T &Min(const T &a, const T &b)
{
    if (!(a <= b))
        return b;
    return a;
}

} // namespace TMath

#endif
