#ifndef GAME_AAIMOVESOLVER_H
#define GAME_AAIMOVESOLVER_H

#include "toshi/T2DynamicVector.h"

#include "toshi/TVector4.h"

// OpenToshi's AAIMoveSolver (0x30 bytes): picks the yaw an AI character
// steers to. The constraints (arcs of yaw with a weight) are spread over 60
// buckets of 6 degrees and the heaviest bucket wins. Its code is the start
// of game/AAIMoveSolver.cpp.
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

    void AddConstraint(const Constraint &a_rcConstraint);
    void Reset();
    TBOOL Solve(ConstraintList &a_rSuggestions, TFLOAT &a_rfSolution);
    // A member here (OpenToshi's is static): the original passes this.
    void NormaliseContraints(ConstraintList &a_rConstraints);

    static TINT DirectionToYaw(const TVector4 &a_rcDirection);
    // The unit vector on the XZ plane for a yaw in degrees.
    static TVector4 YawToDirection(TINT a_iYaw);
    static TVector4 YawToDirection(TFLOAT a_fYaw);
    static TFLOAT YawDelta(TFLOAT a_fYaw1, TFLOAT a_fYaw2);

    static void WrapYaw(TINT &a_riYaw)
    {
        if (a_riYaw < 0)
            a_riYaw += 360;
        // As in OpenToshi: 360 itself is let through.
        if (a_riYaw > 360)
            a_riYaw -= 360;
    }

    ConstraintList m_lConstraints; // 0x00
    ConstraintList m_lTempConstraints; // 0x18: Solve's copy of every constraint
};

#endif
