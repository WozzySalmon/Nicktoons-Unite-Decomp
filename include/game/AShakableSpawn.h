#ifndef GAME_ASHAKABLESPAWN_H
#define GAME_ASHAKABLESPAWN_H

#include "game/AEntityParamList.h"
#include "toshi/TPString8.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

// The 0x40-byte record T2DynamicVector<AShakableSpawn>::PushBack copies into the vector: a target
// type, two vectors, three flag bytes, a pooled name and the entity found by that
// name.
// The quaternion a new record starts with (in .bss).
extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

class AShakableSpawn {
public:
    // A new record. The string is built from a null pointer: that test of the
    // pointer, folded away, keeps the destructor's null apart from this one
    // (see TPString8(TPooledString8 *)).
    AShakableSpawn()
        : m_iEnemyType(-1), m_vPosition(TVector4::VEC_ZERO), m_qRotation(g_oIdentityQuat), m_ucMinPickups(1), m_ucMaxPickups(1), m_ucPickupType(2),
          m_strTargetName(TNULL), m_pTarget(TNULL)
    {
    }
    AShakableSpawn(const AShakableSpawn &a_rOther)
        : m_iEnemyType(a_rOther.m_iEnemyType), m_vPosition(a_rOther.m_vPosition), m_qRotation(a_rOther.m_qRotation),
          m_ucMinPickups(a_rOther.m_ucMinPickups), m_ucMaxPickups(a_rOther.m_ucMaxPickups), m_ucPickupType(a_rOther.m_ucPickupType)
    {
        m_strTargetName = a_rOther.m_strTargetName;
        m_pTarget = a_rOther.m_pTarget;
    }
    // Plain member-by-member copy: T2DynamicVector<AShakableSpawn>::PushBack stores a 0 at +0x34
    // before copying the pooled string. Defining it inline keeps GCC from emitting
    // a separate __as__14AShakableSpawn... for PushBack(const T&).
    void operator=(const AShakableSpawn &a_rOther)
    {
        m_iEnemyType = a_rOther.m_iEnemyType;
        m_vPosition = a_rOther.m_vPosition;
        m_qRotation = a_rOther.m_qRotation;
        m_ucMinPickups = a_rOther.m_ucMinPickups;
        m_ucMaxPickups = a_rOther.m_ucMaxPickups;
        m_ucPickupType = a_rOther.m_ucPickupType;
        m_strTargetName.m_oRef.m_pPtr = TNULL;
        m_strTargetName = a_rOther.m_strTargetName;
        m_pTarget = a_rOther.m_pTarget;
    }

    TINT m_iEnemyType;               // 0x0: from the target entry
    TINT m_aUnk4;               // 0x4
    TINT m_iUnk8;               // 0x8: the class's type number
    TINT m_aUnkC;               // 0xC
    TVector4 m_vPosition;          // 0x10
    TQuaternion m_qRotation;       // 0x20
    TUINT8 m_ucMinPickups;           // 0x30: 1
    TUINT8 m_ucMaxPickups;           // 0x31: 1
    TUINT8 m_ucPickupType;           // 0x32: from the prop's byte at 0x1C3
    TUINT8 m_aUnk33;            // 0x33
    TPString8 m_strTargetName;       // 0x34: "Target"
    void *m_pTarget;             // 0x38: the entity found by name
    TUINT8 m_aUnk3C[4];         // 0x3C..0x3F
};

#endif
