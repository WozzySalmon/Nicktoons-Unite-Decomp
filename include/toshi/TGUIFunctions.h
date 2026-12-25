#ifndef TOSHI_TGUIFUNCTIONS_H
#define TOSHI_TGUIFUNCTIONS_H

#include "toshi/TGUIFunction.h"

// The math functions of the C runtime, as in src/toshi/TGUITextureAnimation.cpp
// and src/toshi/TVector4.cpp: sinf and fmodf.
TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf");
TFLOAT fmodf(TFLOAT a_fA, TFLOAT a_fB) __asm__("__ieee754_fmodf");
extern const TFLOAT g_fPi; // pi (0x40490FDB), as in src/toshi/TVector4.cpp

// The three functions have the same layout and the same Deserialise and
// Serialise; their compute functions differ and they have implicit
// constructors. The members are defined in the classes so that each class's
// inline functions are emitted together, as in the original.
class TGUIConstantFunction : public TGUIFunction {
    TDECLARE_CLASS();

public:
    virtual ~TGUIConstantFunction() {}

    virtual TGUIConstantFunction *Clone() { return new TGUIConstantFunction(*this); }
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue) { return 0.0f; }
};

class TGUISineFunction : public TGUIFunction {
    TDECLARE_CLASS();

public:
    virtual ~TGUISineFunction() {}

    virtual TGUISineFunction *Clone() { return new TGUISineFunction(*this); }
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue) { return sinf(a_fValue * g_fPi); }
};

class TGUISawtoothFunction : public TGUIFunction {
    TDECLARE_CLASS();

public:
    virtual ~TGUISawtoothFunction() {}

    virtual TGUISawtoothFunction *Clone() { return new TGUISawtoothFunction(*this); }
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue)
    {
        // The 1.0f stays in a saved register across the call (f31).
        TFLOAT fOne = 1.0f;
        TFLOAT fValue = fmodf(a_fValue, fOne);
        return fValue + fValue - fOne;
    }
};

#endif
