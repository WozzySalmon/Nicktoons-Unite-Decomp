#ifndef GAME_TUNK7F16B0DC_H
#define GAME_TUNK7F16B0DC_H

#include "game/TUnk7F069A64.h"
#include "toshi/TPString8.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

// The 0x40-byte record fn_7F16B0DC copies into the vector: a target type,
// two vectors, three flag bytes, a pooled name and the entity found by that
// name.
class TUnk7F16B0DC {
public:
    TUnk7F16B0DC() {}
    TUnk7F16B0DC(const TUnk7F16B0DC &a_rOther)
        : m_iUnk0(a_rOther.m_iUnk0), m_vUnk10(a_rOther.m_vUnk10), m_qUnk20(a_rOther.m_qUnk20),
          m_ucUnk30(a_rOther.m_ucUnk30), m_ucUnk31(a_rOther.m_ucUnk31), m_ucUnk32(a_rOther.m_ucUnk32)
    {
        m_strUnk34 = a_rOther.m_strUnk34;
        m_pUnk38 = a_rOther.m_pUnk38;
    }
    // Plain member-by-member copy: fn_7F16B0DC stores a 0 at +0x34 before
    // copying the pooled string. Defining it inline keeps GCC from emitting
    // a separate __as__12TUnk7F16B0DC... for main's PushBack(const T&).
    void operator=(const TUnk7F16B0DC &a_rOther)
    {
        m_iUnk0 = a_rOther.m_iUnk0;
        m_vUnk10 = a_rOther.m_vUnk10;
        m_qUnk20 = a_rOther.m_qUnk20;
        m_ucUnk30 = a_rOther.m_ucUnk30;
        m_ucUnk31 = a_rOther.m_ucUnk31;
        m_ucUnk32 = a_rOther.m_ucUnk32;
        m_strUnk34.m_pPtr = TNULL;
        m_strUnk34 = a_rOther.m_strUnk34;
        m_pUnk38 = a_rOther.m_pUnk38;
    }

    TINT m_iUnk0;               // 0x0: from the target entry
    TINT m_aUnk4;               // 0x4
    TINT m_iUnk8;               // 0x8: the class's type number
    TINT m_aUnkC;               // 0xC
    TVector4 m_vUnk10;          // 0x10
    TQuaternion m_qUnk20;       // 0x20
    TUINT8 m_ucUnk30;           // 0x30: 1
    TUINT8 m_ucUnk31;           // 0x31: 1
    TUINT8 m_ucUnk32;           // 0x32: from the prop's byte at 0x1C3
    TUINT8 m_aUnk33;            // 0x33
    TPString8 m_strUnk34;       // 0x34: "Target"
    void *m_pUnk38;             // 0x38: the entity found by name
    TUINT8 m_aUnk3C[4];         // 0x3C..0x3F
};

#endif
