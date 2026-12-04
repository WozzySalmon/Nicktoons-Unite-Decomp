// AAISteer (OpenToshi's PathFinding/AAISteer.cpp) and, before it, the AI
// network's node and node hash and a test game state. Only AAISteer is
// written so far; the other functions keep their addresses' names.
#include <new>
#include "game/AAISteer.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIMoveProbe.h"
#include "toshi/TMath.h"
#include "toshi/T2GlobalAllocator.h"

// The global allocator (OpenToshi's GetGlobalAllocator()).
extern T2GlobalAllocator lbl_80197624;

// The constraint vector's template functions are in the solver's unit.
template <> void AAIMoveSolver::ConstraintList::Clear();

TDEFINE_CLASS(AAISteer, ANTEntityComponent, 0x10000, 16);

AAISteer::AAISteer() : m_lSuggestions(&lbl_80197624, 4, 4)
{
    m_pBlocker = TNULL;
    m_pLastBlocker = TNULL;
    m_fLastSolution = -10000.0f;
    m_lMovingBlockers.Reset();
}

AAISteer::~AAISteer()
{
}

TBOOL AAISteer::IsSolveable(ANTWorldEntity *a_pBlocker, const AIMoveGoal_t &a_rcGoal)
{
    const TVector4 &rcPosition = a_pBlocker->m_vTranslation;
    const TVector4 &rcGoal = a_rcGoal.GetGoal();
    TFLOAT fX = rcGoal.x - rcPosition.x;
    TFLOAT fZ = rcGoal.z - rcPosition.z;
    TFLOAT fDistSq = fX * fX + fZ * fZ;

    // Solveable when the goal isn't inside both of us.
    const TVector4 &rcBlocker = *a_pBlocker->Unk7F084640();
    const TVector4 &rcBBox = *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640();
    TFLOAT fMinDist = TMath::Max(rcBlocker.x, rcBlocker.z) * 1.414f;
    fMinDist += TMath::Max(rcBBox.x, rcBBox.z) * 1.414f;

    return fDistSq >= fMinDist * fMinDist;
}

TBOOL AAISteer::ProbeYaw(TFLOAT a_fYaw, TFLOAT a_fSpan, const TVector4 &a_rcPosition, TFLOAT a_fDistance,
                         TFLOAT a_fWeight)
{
    TVector4 vGoal = a_rcPosition + AAIMoveSolver::YawToDirection(a_fYaw) * a_fDistance;

    switch (static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMoveProbe->CheckGroundMove(a_rcPosition, vGoal, 1)) {
    case 1:
    case 2:
        AddNPCConstraint(a_fYaw, a_fSpan, a_fDistance);
        break;
    case 0:
    case 3:
    case 4:
        AddWorldConstraint(a_fYaw, a_fSpan, a_fDistance);
        break;
    default:
        AAIMoveSolver::Constraint oSuggestion(a_fWeight, AAIMoveSolver::CONSTRAINTTYPE_Suggestion, a_fYaw, a_fSpan, 0,
                                              a_fDistance);
        m_lSuggestions.PushBack(oSuggestion);
        return TTRUE;
    }

    return TFALSE;
}

void AAISteer::AddWorldConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance)
{
    TUINT8 uiSide = 0;
    AAIMoveProbe *pProbe = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMoveProbe;

    if (pProbe->m_oObstruction.m_vNormal.IsEqual(TVector4::VEC_ZERO) != TTRUE) {
        TVector4 vCross;
        vCross.CrossProduct(static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMoveProbe->m_oObstruction.m_vNormal,
                            m_vToGoal);
        if (!(vCross.y >= 0.0f))
            uiSide = AAIMoveSolver::SIDE_Right;
        else if (!(vCross.y <= 0.0f))
            uiSide = AAIMoveSolver::SIDE_Left;
    }

    AAIMoveSolver::Constraint oConstraint(1.0f, AAIMoveSolver::CONSTRAINTTYPE_World, a_fYaw, a_fSpan, uiSide, a_fDistance);
    m_oSolver.AddConstraint(oConstraint);
}

void AAISteer::AddNPCConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance)
{
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pUnk0C);
    TUnk7F068444 *pObject = pEntity->m_oComponents.m_pMoveProbe->m_oObstruction.m_pObject;
    ANTWorldEntity &rBlocker = static_cast<ANTWorldEntity &>(*pObject->m_pUnk34);
    ANTWorldEntity *pBlocker = &rBlocker;

    TVector4 vToBlocker = rBlocker.m_vTranslation - pEntity->m_vTranslation;
    TVector4 vCross;
    vCross.CrossProduct(m_vToGoal, vToBlocker);

    TUINT8 uiSide = 0;
    if (!(vCross.y >= 0.0f))
        uiSide = AAIMoveSolver::SIDE_Right;
    else if (!(vCross.y <= 0.0f))
        uiSide = AAIMoveSolver::SIDE_Left;

    AAIMoveSolver::Constraint oConstraint(1.0f, AAIMoveSolver::CONSTRAINTTYPE_NPC, a_fYaw, a_fSpan, uiSide, a_fDistance);
    m_oSolver.AddConstraint(oConstraint);

    // Remember the ones that move (AdjustSuggestions).
    if (static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMoveProbe->m_oObstruction.m_pObject->m_iUnk3C == 2 &&
        !m_lMovingBlockers.IsFull())
        m_lMovingBlockers.Push(pBlocker);
}

void AAISteer::Unk8()
{
    m_pLastBlocker = TNULL;
    m_pBlocker = TNULL;
    m_fLastSolution = -10000.0f;
}

void AAISteer::RenderConstraints()
{
}
