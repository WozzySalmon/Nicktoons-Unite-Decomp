#ifndef GAME_AAIMOVESOLVER_H
#define GAME_AAIMOVESOLVER_H

#include "toshi/T2DynamicVector.h"

#include "toshi/TVector4.h"

// OpenToshi's AAIMoveSolver (0x30 bytes): the constraints around an AI
// character's facing and a second list, both T2DynamicVectors. Its code is
// in game/Unk7F1AD1B8.cpp (with the AI network), not decompiled yet: the
// functions keep their addresses' names, except the constructor and
// destructor and the constraint vector's template functions, which
// AAISteer's code shows.
class AAIMoveSolver {
public:
    enum CONSTRAINTTYPE {
        CONSTRAINTTYPE_Suggestion = 0,
        CONSTRAINTTYPE_NPC = 1,
        CONSTRAINTTYPE_World = 2,
    };

    enum SIDE {
        SIDE_Left = 1,
        SIDE_Right = 2,
    };

    struct Arc {
        TFLOAT m_fCenter; // 0x0: yaw in degrees
        TFLOAT m_fSpan;   // 0x4
    };

    struct Constraint {
        Constraint() {}
        Constraint(TFLOAT a_fWeight, TINT a_eType, TFLOAT a_fCenter, TFLOAT a_fSpan, TUINT8 a_uiSide,
                   TFLOAT a_fDistance)
            : m_fWeight(a_fWeight), m_eType(a_eType), m_uiSide(a_uiSide), m_fDistance(a_fDistance)
        {
            m_oArc.m_fCenter = a_fCenter;
            m_oArc.m_fSpan = a_fSpan;
        }

        TFLOAT m_fWeight;  // 0x0
        TINT m_eType;      // 0x4: CONSTRAINTTYPE
        Arc m_oArc;        // 0x8
        TUINT8 m_uiSide;   // 0x10: SIDE
        TFLOAT m_fDistance; // 0x14
    };

    typedef T2DynamicVector<Constraint> ConstraintList;

    AAIMoveSolver();
    ~AAIMoveSolver();

    void AddConstraint(const Constraint &a_rcConstraint) __asm__("fn_7F1AD2D4");
    // The unit vector on the XZ plane for a yaw in degrees.
    static TVector4 YawToDirection(TFLOAT a_fYaw) __asm__("fn_7F1AD944");

    ConstraintList m_lConstraints; // 0x00
    ConstraintList m_lUnk18;       // 0x18
};

#endif
