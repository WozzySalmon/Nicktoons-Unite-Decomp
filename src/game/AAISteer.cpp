// Unit 0x7F1B5CA8-END: AAISteer.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AAISteer.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINode.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TMath.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/AGameState.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGUISystem.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ALoadingScreenState.h"
#include "game/AMultiViewportManager.h"
#include "game/ANTEntityManager.h"
#include "game/ATerrainInterface.h"
#include "game/AModelInstance.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelManager.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "toshi/TFile.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"

TDEFINE_CLASS(AAISteer, ANTEntityComponent, 0x10000, 16);

// Which side of a_rcDirection a_rcOther is on (AAIMoveSolver::SIDE, 0 when
// straight ahead).
// The diagonal factors of AttemptSteer's bounding boxes (1.414, in .sdata:
// statics the original could change).
extern T2GlobalAllocator g_oGlobalAllocator;
extern TFLOAT g_fSteerClearance;

extern TFLOAT g_fBlockerRadiusScale;

// The weight kept by a suggestion that turns back on the last solution
// (0.1, in .sdata: a static the original could change).
extern TFLOAT g_fSteerRepeatWeight;

AAISteer::AAISteer()
    : m_lSuggestions(&g_oGlobalAllocator, 4, 4), m_pBlocker(TNULL), m_pLastBlocker(TNULL), m_fLastSolution(-10000.0f)
{
}

AAISteer::~AAISteer()
{
}

AAIWaypoint *AAISteer::AttemptSteer(TFLOAT a_fDeltaTime, const AIMoveGoal_t &a_rcGoal)
{
    m_oSolver.Reset();
    m_lSuggestions.Clear();

    // The XZ direction to the goal is normalised and never used.
    TVector4 vDirection = a_rcGoal.GetGoal() - static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;
    TFLOAT fLength = vDirection.MagnitudeXZ();
    vDirection.x /= fLength;
    vDirection.z /= fLength;

    m_vToGoal = a_rcGoal.GetGoal() - static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;

    AMotorComponentView *pMotor = static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor;
    TFLOAT fDistance = TMath::Max(static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->x,
                                  static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->z) *
                       g_fSteerClearance;
    AAIObstruction &rObstruction = static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMoveProbe->m_oObstruction;

    m_uiBlockerSide = 0;
    m_pBlocker = TNULL;

    ACollisionObject *pObject = rObstruction.m_pObject;

    if (pObject != TNULL && (pObject->m_iOwnerKind == 1 || pObject->m_iOwnerKind == 2)) {
        ANTWorldEntity *pBlocker = static_cast<ANTWorldEntity *>(pObject->m_pOwner);

        if (!IsSolveable(pBlocker, a_rcGoal)) {
            ResetComponent();
            return TNULL;
        }

        fDistance += TMath::Max(pBlocker->GetHalfSize()->x, pBlocker->GetHalfSize()->z) * g_fBlockerRadiusScale;

        TVector4 vToBlocker = pBlocker->m_vTranslation - static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;
        {
            TVector4 vCross;
            vCross.CrossProduct(m_vToGoal, vToBlocker);

            if (vCross.y < 0.0f)
                m_uiBlockerSide |= AAIMoveSolver::SIDE_Right;
            else if (vCross.y > 0.0f)
                m_uiBlockerSide |= AAIMoveSolver::SIDE_Left;
        }

        m_pBlocker = pBlocker;
    }

    m_lMovingBlockers.Reset();
    AddMoveConstraints(fDistance);
    AdjustSuggestions();

    TFLOAT fSolution;

    if (m_oSolver.Solve(m_lSuggestions, fSolution)) {
        AIMoveGoal_t oGoal = a_rcGoal;
        oGoal.m_vGoal = static_cast<ANTWorldEntity *>(m_pOwner)->GetTranslation() +
                        AAIMoveSolver::YawToDirection(TINT(fSolution)) * fDistance;
        oGoal.m_fRadius = 0.0f;

        if (pMotor->MoveToGoal(oGoal, a_fDeltaTime, oGoal.m_eMoveType) == 3) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            pWaypoint->m_vPosition = oGoal.GetGoal();
            pWaypoint->m_fRadius = 0.01f;
            pWaypoint->m_pNode = TNULL;
            AAIWaypointClearFlags(pWaypoint->m_auiFlags);
            AAIWaypointSetFlag(pWaypoint->m_auiFlags, 0);
            AAIWaypointSetFlag(pWaypoint->m_auiFlags, 3);

            m_pLastBlocker = m_pBlocker;
            m_fLastSolution = fSolution;
            return pWaypoint;
        }
    }

    ResetComponent();
    return TNULL;
}

TBOOL AAISteer::IsSolveable(ANTWorldEntity *a_pBlocker, const AIMoveGoal_t &a_rcGoal)
{
    const TVector4 &rcPosition = a_pBlocker->m_vTranslation;
    const TVector4 &rcGoal = a_rcGoal.GetGoal();
    TFLOAT fX = rcGoal.x - rcPosition.x;
    TFLOAT fZ = rcGoal.z - rcPosition.z;
    TFLOAT fDistSq = fX * fX + fZ * fZ;

    // Solveable when the goal isn't inside both of us.
    const TVector4 &rcBlocker = *a_pBlocker->GetHalfSize();
    const TVector4 &rcBBox = *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize();
    TFLOAT fMinDist = TMath::Max(rcBlocker.x, rcBlocker.z) * 1.414f;
    fMinDist += TMath::Max(rcBBox.x, rcBBox.z) * 1.414f;

    return fDistSq >= fMinDist * fMinDist;
}

// NonMatching (about 90 words off, mostly register numbers): the original
// keeps &vDirection in r24 across the blocker loop and leaves `j++` at the
// end of that loop, where this build moves it up after the [] call.
// An entity's motor component, through a helper as de Blob's AAISteer.cpp
// reaches its components (a static GetPathfinding()). Inlined, it also makes
// the blockers loop big enough (over 100 insns and notes) that the first
// scheduling pass moves nothing between its blocks, as in the original.
static inline AMotorComponentView *GetMotor(ANTWorldEntity *a_pEntity)
{
    return a_pEntity->m_oComponents.GetMotor();
}

void AAISteer::AdjustSuggestions()
{
    TBOOL bSameBlocker = TFALSE;

    if (m_pBlocker != TNULL)
        bSameBlocker = m_pBlocker == m_pLastBlocker;

    TFLOAT fSpeed = static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->GetCurrentSpeed();

    for (TINT i = 0; i < m_lSuggestions.Size(); i++) {
        AAIMoveSolver::Constraint *pSuggestion = &m_lSuggestions[i];

        // Don't turn back on the last solution while the same entity blocks.
        if (bSameBlocker && AAIMoveSolver::YawDelta(pSuggestion->m_oArc.m_fCenter, m_fLastSolution) > 100.0f)
            pSuggestion->m_fWeight *= g_fSteerRepeatWeight;

        if (pSuggestion->m_fWeight > 0.0f) {
            TVector4 vDirection;
            vDirection = AAIMoveSolver::YawToDirection(pSuggestion->m_oArc.m_fCenter);

            // Don't follow what moves the same way.
            for (TINT j = 0; j < m_lMovingBlockers.Size(); j++) {
                AMotorComponentView *pMotor = GetMotor(m_lMovingBlockers[j]);

                if (pMotor != TNULL) {
                    TFLOAT fBlockerSpeed = pMotor->GetCurrentSpeed();

                    if (fBlockerSpeed > 0.0f) {
                        TFLOAT fDot = TVector4::DotProduct3(pMotor->GetMoveDirection(), vDirection);

                        if (fDot > 0.85f) {
                            if (TMath::Abs(fBlockerSpeed - fSpeed) < 0.2f)
                                pSuggestion->m_fWeight *= 0.1f;
                            else
                                pSuggestion->m_fWeight *= 0.2f;
                        } else if (fDot > 0.0f) {
                            pSuggestion->m_fWeight *= 0.5f;
                        }
                    }
                }
            }
        }
    }
}

TBOOL AAISteer::ProbeYaw(TFLOAT a_fYaw, TFLOAT a_fSpan, const TVector4 &a_rcPosition, TFLOAT a_fDistance,
                         TFLOAT a_fWeight)
{
    TVector4 vGoal = a_rcPosition + AAIMoveSolver::YawToDirection(a_fYaw) * a_fDistance;

    switch (static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMoveProbe->CheckGroundMove(a_rcPosition, vGoal, 1)) {
    case AAIMoveProbe::PROBERESULT_PushableObject:
    case AAIMoveProbe::PROBERESULT_Object:
        AddNPCConstraint(a_fYaw, a_fSpan, a_fDistance);
        break;
    case 0:
    case AAIMoveProbe::PROBERESULT_Wall:
    case AAIMoveProbe::PROBERESULT_NoGround:
        AddWorldConstraint(a_fYaw, a_fSpan, a_fDistance);
        break;
    // Listing the clear result with the default shapes the case tree.
    case AAIMoveProbe::PROBERESULT_Clear:
    default:
        AAIMoveSolver::Constraint oSuggestion(a_fWeight, AAIMoveSolver::CONSTRAINTTYPE_Suggestion, a_fYaw, a_fSpan, 0,
                                              a_fDistance);
        m_lSuggestions.PushBack(oSuggestion);
        return TTRUE;
    }

    return TFALSE;
}

// NonMatching (the loops and the rest match): the original initialises
// cfObstructionArc at run time behind a guard (lbl_80197480), converting
// the int 30 (an inline call such as `= GetArc()` gives that code; a
// constant initialiser is folded), and its frame has an unused 16-byte
// slot at 0x18 (a TVector4 declared but never used gives it).
void AAISteer::AddMoveConstraints(TFLOAT a_fDistance)
{
    TVector4 vFacing = static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->GetMoveDirection();
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector3 vUnused;

    if (vFacing.MagnitudeSqXZ() > 0.0f) {
        const TVector4 &rcPosition = static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;

        // The original sets this up at run time (a guard and an int-to-float
        // conversion of 30), so its initialiser is not a constant.
        TINT iProbesPerSide = 6;
        static TFLOAT cfObstructionArc = 180 / iProbesPerSide;

        TINT iYaw = AAIMoveSolver::DirectionToYaw(vFacing);
        TFLOAT fYaw = iYaw;
        TFLOAT fProbed = 0.0f;
        TBOOL bFound = TFALSE;
        TFLOAT fWeight = (m_uiBlockerSide & AAIMoveSolver::SIDE_Left) ? 1.0f : 0.5f;

        // Probe to one side until a free direction is found...
        while (fProbed < 180.0f && !bFound) {
            bFound = ProbeYaw(fYaw, cfObstructionArc, rcPosition, a_fDistance, fWeight);
            fYaw -= 30.0f;
            fProbed += 30.0f;

            if (fYaw < 0.0f)
                fYaw += 360.0f;
        }

        // ... and to the other one.
        fWeight = (m_uiBlockerSide & AAIMoveSolver::SIDE_Right) ? 1.0f : 0.5f;
        fYaw = iYaw;
        fProbed = 0.0f;
        bFound = TFALSE;

        while (fProbed < 180.0f && !bFound) {
            bFound = ProbeYaw(fYaw, cfObstructionArc, rcPosition, a_fDistance, fWeight);
            fYaw += 30.0f;
            fProbed += 30.0f;

            if (fYaw >= 360.0f)
                fYaw -= 360.0f;
        }
    }
}

void AAISteer::AddWorldConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance)
{
    TUINT8 uiSide = 0;
    AAIMoveProbe *pProbe = static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMoveProbe;

    if (pProbe->m_oObstruction.m_vNormal.IsEqual(TVector4::VEC_ZERO) != TTRUE) {
        TVector4 vCross;
        vCross.CrossProduct(static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMoveProbe->m_oObstruction.m_vNormal,
                            m_vToGoal);
        if (vCross.y < 0.0f)
            uiSide = AAIMoveSolver::SIDE_Right;
        else if (vCross.y > 0.0f)
            uiSide = AAIMoveSolver::SIDE_Left;
    }

    AAIMoveSolver::Constraint oConstraint(1.0f, AAIMoveSolver::CONSTRAINTTYPE_World, a_fYaw, a_fSpan, uiSide, a_fDistance);
    m_oSolver.AddConstraint(oConstraint);
}

void AAISteer::AddNPCConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance)
{
    TUINT8 uiSide = 0;
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pOwner);
    ACollisionObject *pObject = pEntity->m_oComponents.m_pMoveProbe->m_oObstruction.m_pObject;
    TObject &rOwner = *pObject->m_pOwner;
    ANTWorldEntity &rBlocker = static_cast<ANTWorldEntity &>(rOwner);
    ANTWorldEntity *pBlocker = &rBlocker;

    TVector4 vToBlocker = pBlocker->m_vTranslation - pEntity->m_vTranslation;
    TVector4 vCross;
    vCross.CrossProduct(m_vToGoal, vToBlocker);

    if (vCross.y < 0.0f)
        uiSide = AAIMoveSolver::SIDE_Right;
    else if (vCross.y > 0.0f)
        uiSide = AAIMoveSolver::SIDE_Left;

    AAIMoveSolver::Constraint oConstraint(1.0f, AAIMoveSolver::CONSTRAINTTYPE_NPC, a_fYaw, a_fSpan, uiSide, a_fDistance);
    m_oSolver.AddConstraint(oConstraint);

    // Remember the ones that move (AdjustSuggestions).
    if (static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMoveProbe->m_oObstruction.m_pObject->m_iOwnerKind == 2 &&
        !m_lMovingBlockers.IsFull())
        m_lMovingBlockers.Push(pBlocker);
}

void AAISteer::ResetComponent()
{
    m_pLastBlocker = TNULL;
    m_pBlocker = TNULL;
    m_fLastSolution = -10000.0f;
}

void AAISteer::RenderConstraints()
{
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT AAISteer_StrippedConstant() { return -1.0f; }
