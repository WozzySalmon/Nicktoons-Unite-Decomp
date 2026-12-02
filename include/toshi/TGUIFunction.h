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
    // The four values are two small structs with their defaults and the copy
    // order of the original. TGUIFunction has no constructor of its own: an
    // explicit one is emitted out of line under -fno-weak (dead-stripped in
    // the original) and leaves its float constants in .rodata, while the
    // implicit constructors are inlined into the create and Clone functions.
    struct Timing {
        Timing() : m_fFrequency(1.0f), m_fPhase(0.0f) {}
        Timing(const Timing &a_rOther)
        {
            m_fPhase = a_rOther.m_fPhase;
            m_fFrequency = a_rOther.m_fFrequency;
        }
        TFLOAT m_fFrequency; // 0x4
        TFLOAT m_fPhase;     // 0x8
    };

    struct Range {
        Range() : m_fScale(1.0f), m_fOffset(0.0f) {}
        Range(const Range &a_rOther)
        {
            m_fOffset = a_rOther.m_fOffset;
            m_fScale = a_rOther.m_fScale;
        }
        TFLOAT m_fScale;  // 0xC
        TFLOAT m_fOffset; // 0x10
    };

    virtual ~TGUIFunction() {}

    virtual TGUIFunction *Clone() = 0;
    virtual TBOOL Deserialise(const PProperties *a_pProperties) __asm__("fn_7F261D08");
    virtual TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F261E08");
    virtual TFLOAT ComputeNormalised(TFLOAT a_fValue) = 0;

    // OpenBarnyard's TGUIFunction::Compute, inlined into the components'
    // Paint functions in this game.
    TSTRIPPED TFLOAT Compute(TFLOAT a_fX);

    Timing m_oTiming; // 0x4
    Range m_oRange;   // 0xC
};

inline TFLOAT TGUIFunction::Compute(TFLOAT a_fX)
{
    return ComputeNormalised(a_fX * m_oTiming.m_fFrequency + m_oTiming.m_fPhase) * m_oRange.m_fScale + m_oRange.m_fOffset;
}

#endif
