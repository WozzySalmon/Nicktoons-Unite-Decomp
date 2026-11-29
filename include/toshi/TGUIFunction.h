#ifndef TOSHI_TGUIFUNCTION_H
#define TOSHI_TGUIFUNCTION_H

#include "toshi/TObject.h"
#include "toshi/Defines.h"

class PProperties;

// A GUI timing function, as in OpenJPOG's TGuiInterface: a frequency, phase,
// scale and offset, and a normalised value computed from a time. Its
// Deserialise and Serialise read and write the four properties; Clone and
// ComputeNormalised are pure here.
class TGUIFunction : public TObject {
    TDECLARE_CLASS();

public:
    TSTRIPPED TGUIFunction();
    TSTRIPPED TGUIFunction(const TGUIFunction &a_rOther);

    virtual ~TGUIFunction() {}

    virtual TGUIFunction *Clone() = 0;
    virtual TBOOL Deserialise(const PProperties *a_pProperties) __asm__("fn_7F261D08");
    virtual TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F261E08");
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue) = 0;

    TFLOAT m_fFrequency; // 0x4
    TFLOAT m_fPhase;     // 0x8
    TFLOAT m_fScale;     // 0xC
    TFLOAT m_fOffset;    // 0x10
};

// The three functions have the same layout and the same Deserialise and
// Serialise; their constructors and compute functions differ. Their implicit
// destructors store the base class's vtable (as the original's do).
inline TGUIFunction::TGUIFunction()
{
}

inline TGUIFunction::TGUIFunction(const TGUIFunction &a_rOther)
    : TObject(a_rOther)
{
    m_fPhase = a_rOther.m_fPhase;
    m_fFrequency = a_rOther.m_fFrequency;
    m_fOffset = a_rOther.m_fOffset;
    m_fScale = a_rOther.m_fScale;
}

class TGUIConstantFunction : public TGUIFunction {
    TDECLARE_CLASS();

public:
    TSTRIPPED TGUIConstantFunction();
    TSTRIPPED TGUIConstantFunction(const TGUIConstantFunction &a_rOther);

    virtual TGUIConstantFunction *Clone();
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue);
};

inline TGUIConstantFunction::TGUIConstantFunction()
    : TGUIFunction()
{
    m_fFrequency = 1.0f;
    m_fPhase = 0.0f;
    m_fScale = 1.0f;
    m_fOffset = 0.0f;
}

inline TGUIConstantFunction::TGUIConstantFunction(const TGUIConstantFunction &a_rOther)
    : TGUIFunction(a_rOther)
{
}

class TGUISineFunction : public TGUIFunction {
    TDECLARE_CLASS();

public:
    TSTRIPPED TGUISineFunction();
    TSTRIPPED TGUISineFunction(const TGUISineFunction &a_rOther);

    virtual TGUISineFunction *Clone();
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue);
};

inline TGUISineFunction::TGUISineFunction()
    : TGUIFunction()
{
    m_fFrequency = 1.0f;
    m_fPhase = 0.0f;
    m_fScale = 1.0f;
    m_fOffset = 0.0f;
}

inline TGUISineFunction::TGUISineFunction(const TGUISineFunction &a_rOther)
    : TGUIFunction(a_rOther)
{
}

class TGUISawtoothFunction : public TGUIFunction {
    TDECLARE_CLASS();

public:
    TSTRIPPED TGUISawtoothFunction();
    TSTRIPPED TGUISawtoothFunction(const TGUISawtoothFunction &a_rOther);

    virtual TGUISawtoothFunction *Clone();
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue);
};

inline TGUISawtoothFunction::TGUISawtoothFunction()
    : TGUIFunction()
{
    m_fFrequency = 1.0f;
    m_fPhase = 0.0f;
    m_fScale = 1.0f;
    m_fOffset = 0.0f;
}

inline TGUISawtoothFunction::TGUISawtoothFunction(const TGUISawtoothFunction &a_rOther)
    : TGUIFunction(a_rOther)
{
}

#endif
