// Unit 0x7F1AD1B8-0x7F1ADB7C: AAIMoveSolver (OpenToshi's
// PathFinding/AAIMoveSolver.cpp) and its constraint vector's template
// copies. In the original it was linked with the AI network code that
// follows it (game/AAINetworkCreationState.cpp).
#include <new>
#include "game/AAIMoveSolver.h"
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "toshi/TUtil.h"
#include "toshi/T2GlobalAllocator.h"

// The global allocator (OpenToshi's GetGlobalAllocator()).
extern T2GlobalAllocator lbl_80197624;

// sinf and cosf of the game's maths library.
TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

// The weight range of each constraint type: { weight 0, weight 1 }.
static const TFLOAT s_aContraintTypeWeights[3][2] = {
    { 0.2f, 0.8f },   // CONSTRAINTTYPE_Suggestion
    { -0.3f, -0.8f }, // CONSTRAINTTYPE_NPC
    { -1.0f, -1.0f }, // CONSTRAINTTYPE_World
};

// One bucket of Solve: 6 degrees of yaw.
struct SolveBucket {
    TFLOAT fSum;                            // 0x0
    TFLOAT fMax;                            // 0x4
    const AAIMoveSolver::Constraint *pBest; // 0x8: the heaviest contribution
};

AAIMoveSolver::AAIMoveSolver()
    : m_lConstraints(&lbl_80197624, 0x20, 0x20), m_lTempConstraints(&lbl_80197624, 0x20, 0x20)
{
}

AAIMoveSolver::~AAIMoveSolver()
{
}

void AAIMoveSolver::AddConstraint(const Constraint &a_rcConstraint)
{
    m_lConstraints.PushBack(a_rcConstraint);
}

void AAIMoveSolver::Reset()
{
    m_lConstraints.Clear();
}

TBOOL AAIMoveSolver::Solve(ConstraintList &a_rSuggestions, TFLOAT &a_rfSolution)
{
    // Only one way to go.
    if (m_lConstraints.Size() == 0 && a_rSuggestions.Size() == 1) {
        a_rfSolution = a_rSuggestions.Begin().Value().m_oArc.m_fCenter;
        return TTRUE;
    }

    if (a_rSuggestions.Size() == 0)
        return TFALSE;

    m_lTempConstraints.Clear();

    for (TINT i = 0; i < a_rSuggestions.Size(); i++)
        m_lTempConstraints.PushBack(a_rSuggestions[i]);

    for (TINT i = 0; i < m_lConstraints.Size(); i++)
        m_lTempConstraints.PushBack(m_lConstraints[i]);

    NormaliseContraints(m_lTempConstraints);

    SolveBucket aBuckets[60];
    TUtil::MemSet(aBuckets, 0, sizeof(aBuckets));

    ConstraintList::Iterator it = m_lTempConstraints.Begin();
    ConstraintList::Iterator itEnd = m_lTempConstraints.End();
    for (; it != itEnd; ++it) {
        const Constraint *pCur = &it.Value();

        TFLOAT fHalfSpan = pCur->m_oArc.m_fSpan * 0.5f;
        TINT iOffset = TINT(TFLOAT(TINT(fHalfSpan * (60.0f / 360.0f) + 0.5f)));
        TINT iNumSteps = TINT(pCur->m_oArc.m_fSpan * (60.0f / 360.0f));
        TFLOAT fStart = pCur->m_oArc.m_fCenter - fHalfSpan;

        if (!(fStart >= 0.0f))
            fStart += 360.0f;

        TINT iStart = TINT(fStart * (60.0f / 360.0f));

        for (TINT j = 0; j <= iNumSteps; j++, iOffset--) {
            TFLOAT fBaseWeight = pCur->m_fWeight;
            TFLOAT fWeight;

            if (!(fBaseWeight <= 0.0f)) {
                TFLOAT fFalloff = TFLOAT(iOffset < 0 ? -iOffset : iOffset) * 0.0016666668f;

                // Steering away from what blocks the move falls off slower.
                if ((iOffset > 0 && (pCur->m_uiSide & SIDE_Left)) || (iOffset < 0 && (pCur->m_uiSide & SIDE_Right)))
                    fFalloff *= 0.8f;

                fWeight = fBaseWeight - fBaseWeight * fFalloff;
            } else {
                fWeight = fBaseWeight;
            }

            TINT iBucket = (j + iStart) % 60;
            aBuckets[iBucket].fSum += fWeight;

            if (!(fWeight <= aBuckets[iBucket].fMax)) {
                aBuckets[iBucket].fMax = fWeight;
                aBuckets[iBucket].pBest = &it.Value();
            }
        }
    }

    TINT iBest = -1;
    TFLOAT fBest = 0.0f;

    for (TINT i = 0; i < 60; i++) {
        if (!(aBuckets[i].fSum <= fBest)) {
            fBest = aBuckets[i].fSum;
            iBest = i;
        }
    }

    if (iBest == -1)
        return TFALSE;

    TFLOAT fYaw = TFLOAT(iBest * 6);
    a_rfSolution = fYaw;

    // The exact center of the best constraint when it's inside the bucket.
    TFLOAT fCenter = aBuckets[iBest].pBest->m_oArc.m_fCenter;

    if (!(fCenter <= fYaw) && !(fCenter > fYaw + 6.0f))
        a_rfSolution = fCenter;

    return TTRUE;
}

void AAIMoveSolver::NormaliseContraints(ConstraintList &a_rConstraints)
{
    ConstraintList::Iterator it = a_rConstraints.Begin();
    ConstraintList::Iterator itEnd = a_rConstraints.End();
    for (; it != itEnd; ++it) {
        Constraint *pCur = &it.Value();

        TFLOAT fWeight0 = s_aContraintTypeWeights[pCur->m_eType][0];
        TFLOAT fWeight1 = s_aContraintTypeWeights[pCur->m_eType][1];

        if (!(pCur->m_fWeight <= 0.0f))
            pCur->m_fWeight = pCur->m_fWeight * (fWeight1 - fWeight0) + fWeight0;

        if (!(pCur->m_oArc.m_fCenter >= 0.0f))
            pCur->m_oArc.m_fCenter += 360.0f;

        if (!(pCur->m_oArc.m_fCenter < 360.0f))
            pCur->m_oArc.m_fCenter -= 360.0f;
    }
}

// Stands in for a function the original linker stripped: its constants (0.0f,
// the int-to-float double and the degrees-to-radians factor) sit here in the
// original's .rodata.
static TSTRIPPED TFLOAT AAIMoveSolver_StrippedYawToRadians(TINT a_iYaw)
{
    if (a_iYaw < 0)
        return 0.0f;
    return TFLOAT(a_iYaw) * 0.017453294f;
}

TINT AAIMoveSolver::DirectionToYaw(const TVector4 &a_rcDirection)
{
    TINT iYaw = TMath::Round(TMath::AngleBetweenXZ(TVector4::VEC_POSZ, a_rcDirection) * 57.295776f);
    WrapYaw(iYaw);
    return iYaw;
}

TVector4 AAIMoveSolver::YawToDirection(TINT a_iYaw)
{
    TFLOAT fAngle = TFLOAT(a_iYaw) * 0.017453294f;
    return TVector4(Unk7F312518(fAngle), 0.0f, Unk7F312390(fAngle), 1.0f);
}

TVector4 AAIMoveSolver::YawToDirection(TFLOAT a_fYaw)
{
    TFLOAT fAngle = a_fYaw * 0.017453294f;
    return TVector4(Unk7F312518(fAngle), 0.0f, Unk7F312390(fAngle), 1.0f);
}

TFLOAT AAIMoveSolver::YawDelta(TFLOAT a_fYaw1, TFLOAT a_fYaw2)
{
    TFLOAT fMax = TMath::Max(a_fYaw1, a_fYaw2);
    TFLOAT fMin = TMath::Min(a_fYaw1, a_fYaw2);
    TFLOAT fDelta = fMax - fMin;

    if (fDelta <= 180.0f)
        return fDelta;

    return 360.0f - fDelta;
}
