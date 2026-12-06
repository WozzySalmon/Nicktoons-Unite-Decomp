// AAISteer (OpenToshi's PathFinding/AAISteer.cpp) and, before it, the AI
// network's node and node hash and a test game state. Only AAISteer is
// written so far; the other functions keep their addresses' names.
#include <new>
#include "game/AAISteer.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINode.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TMath.h"
#include "toshi/T2GlobalAllocator.h"

// The global allocator (OpenToshi's GetGlobalAllocator()).
extern T2GlobalAllocator lbl_80197624;

// The constraint vector's template functions are in the solver's unit.
template <> void AAIMoveSolver::ConstraintList::Clear();

AAINode::AAINode(TUINT16 a_uiID, TUINT8 a_uiNumLinks)
    : m_vPosition(TVector4::VEC_ZERO), m_oLinks(&lbl_80197624, a_uiNumLinks, 4)
{
    m_uiID = a_uiID;
    m_uiSegmentID = 0;
    m_uiFlags = 8;
}

AAINode::~AAINode()
{
    AAINodeHash::ms_pSingleton->Release(this);
}

void AAINode::AddLink(AAILink *a_pLink)
{
    if (m_oLinks.Find(a_pLink) == m_oLinks.End())
        m_oLinks.PushBack(a_pLink);
}

void AAINode::RemoveLink(AAILink *a_pLink)
{
    T2DynamicVector<AAILink *>::Iterator it = m_oLinks.Find(a_pLink);
    if (it != m_oLinks.End())
        m_oLinks.Erase(it);
}

AAILink *AAINode::GetLinkTo(AAINode *a_pNode)
{
    T2DynamicVector<AAILink *>::Iterator it = m_oLinks.Begin();
    T2DynamicVector<AAILink *>::Iterator end = m_oLinks.End();
    for (; it != end; ++it) {
        AAILink *pLink = it.Value();
        if (a_pNode == pLink->GetOtherNode(this))
            return pLink;
    }
    return TNULL;
}

void AAILink::SetStale(TFLOAT a_fTime)
{
    m_uiFlags |= FLAG_Stale;
    m_fStaleTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime + a_fTime;
}

TBOOL AAILink::IsStaleImp()
{
    if (IsFlagged(FLAG_Stale)) {
        if (!(TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime <= m_fStaleTime)) {
            ClearFlag(FLAG_Stale);
            return TFALSE;
        }
        return TTRUE;
    }
    return TFALSE;
}

AAINodeHash::AAINodeHash(TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX, TFLOAT a_fMaxY, TUINT a_uiDivX, TUINT a_uiDivY)
{
    m_uiDivX = a_uiDivX;
    m_fOffsetX = 0.0f;
    m_fOffsetY = 0.0f;
    m_uiDivY = a_uiDivY;

    if (!(a_fMinX >= 0.0f))
        m_fOffsetX = -a_fMinX;

    if (!(a_fMinY >= 0.0f))
        m_fOffsetY = -a_fMinY;

    TFLOAT fRangeX = a_fMaxX - a_fMinX;
    TFLOAT fRangeY = a_fMaxY - a_fMinY;

    m_fInvCellSizeX = 1.0f / (fRangeX / TFLOAT(m_uiDivX));
    m_fInvCellSizeY = 1.0f / (fRangeY / TFLOAT(m_uiDivY));

    AddFreeRefs();
}

AAINodeHash::~AAINodeHash()
{
    for (TUINT x = 0; x < BUCKETS_DIV; x++) {
        for (TUINT y = 0; y < BUCKETS_DIV; y++)
            m_aBuckets[x][y].DeleteAll();
    }

    m_oFreeRefs.DeleteAll();
}

// NonMatching: 9 instructions off. The original keeps fYL in f10 rather
// than f11 and adds the buckets' offset (8) after the cell's, not before.
void AAINodeHash::Hash(AAINode *a_pNode)
{
    TVector4 vPosition = a_pNode->m_vPosition;
    TFLOAT fXL = vPosition.x + m_fOffsetX;
    TFLOAT fYL = vPosition.z + m_fOffsetY;
    TINT iX = GetX(fXL);
    TINT iY = GetY(fYL);

    if (m_oFreeRefs.IsEmpty())
        AddFreeRefs();

    HashRef *pRef = static_cast<HashRef *>(m_oFreeRefs.PopBack());
    pRef->m_pNode = a_pNode;
    GetBucket(iX, iY).PushBack(pRef);
}

void AAINodeHash::Release(AAINode *a_pNode)
{
    HashBucket *pBucket = GetBucket(a_pNode->m_vPosition.x, a_pNode->m_vPosition.z);

    for (HashBucket::Iterator it = pBucket->Begin(), end = pBucket->End(); it != end; it++) {
        if (it->m_pNode == a_pNode) {
            pBucket->Erase(it);
            m_oFreeRefs.PushBack(it);
            return;
        }
    }
}

AAINodeHash::NodeRef *AAINodeHash::VicinityHashCompare(const TVector4 &a_rvPosition, TFLOAT a_fRange, TUINT &a_ruiNumNodes,
                                                       TUINT a_uiMaxNodes, TUINT8 a_uiNodeMaskFlags)
{
    a_ruiNumNodes = 0;

    TFLOAT fXL = (a_rvPosition.x - a_fRange) + m_fOffsetX;
    TFLOAT fXU = (a_rvPosition.x + a_fRange) + m_fOffsetX;
    TFLOAT fYL = (a_rvPosition.z - a_fRange) + m_fOffsetY;
    TFLOAT fYU = (a_rvPosition.z + a_fRange) + m_fOffsetY;

    fXL = TMath::Max(fXL, 0.0f);
    fXU = TMath::Max(fXU, 0.0f);
    fYL = TMath::Max(fYL, 0.0f);
    fYU = TMath::Max(fYU, 0.0f);

    TUINT iXL = GetX(fXL);
    TUINT iXU = GetX(fXU) + 1;
    TUINT iYL = GetY(fYL);
    TUINT iYU = GetY(fYU) + 1;

    // The upper bounds are clamped to the last cell, which is never searched.
    iYU = TMath::Min(iYU, m_uiDivY - 1);
    iXU = TMath::Min(iXU, m_uiDivX - 1);
    iYL = TMath::Min(iYL, m_uiDivY - 1);
    iXL = TMath::Min(iXL, m_uiDivX - 1);

    TFLOAT fRangeSq = a_fRange * a_fRange;
    HashBucket::Iterator it, end;

    for (TUINT iY = iYL; iY < iYU; iY++) {
        for (TUINT iX = iXL; iX < iXU; iX++) {
            HashBucket &rBucket = GetBucket(TINT(iX), TINT(iY));
            for (it = rBucket.Begin(), end = rBucket.End(); it != end; it++) {
                AAINode *pNode = it->m_pNode;

                if (pNode->m_uiFlags & a_uiNodeMaskFlags) {
                    TFLOAT fDistSq = TVector4::DistanceSq(pNode->m_vPosition, a_rvPosition);
                    if (fDistSq > fRangeSq)
                        continue;

                    m_aResults[a_ruiNumNodes].pNode = it->m_pNode;
                    m_aResults[a_ruiNumNodes].fDistSq = fDistSq;
                    a_ruiNumNodes++;

                    if (a_ruiNumNodes >= a_uiMaxNodes)
                        return m_aResults;
                }
            }
        }
    }

    return m_aResults;
}

AAINodeHash::HashBucket *AAINodeHash::GetBucket(TFLOAT a_fX, TFLOAT a_fY)
{
    TFLOAT fXL = a_fX + m_fOffsetX;
    TFLOAT fYL = a_fY + m_fOffsetY;
    return &GetBucket(GetX(fXL), GetY(fYL));
}

TDEFINE_CLASS(AAISteer, ANTEntityComponent, 0x10000, 16);

AAISteer::AAISteer()
    : m_lSuggestions(&lbl_80197624, 4, 4), m_pBlocker(TNULL), m_pLastBlocker(TNULL), m_fLastSolution(-10000.0f)
{
}

AAISteer::~AAISteer()
{
}

// Which side of a_rcDirection a_rcOther is on (AAIMoveSolver::SIDE, 0 when
// straight ahead).
// The diagonal factors of AttemptSteer's bounding boxes (1.414, in .sdata:
// statics the original could change).
extern TFLOAT lbl_80195CAC;
extern TFLOAT lbl_80195CB0;

// NonMatching: only the flags store is off (5 words). The original ors 9
// into the flags byte through an index register holding 0
// (`li r11,0; lbzx; ori; stbx`), as AAIPathFinder::PathFindLocal_Imp does;
// the source of that form isn't known yet.
AAIWaypoint *AAISteer::AttemptSteer(TFLOAT a_fDeltaTime, const AIMoveGoal_t &a_rcGoal)
{
    m_oSolver.Reset();
    m_lSuggestions.Clear();

    // The XZ direction to the goal is normalised and never used.
    TVector4 vDirection = a_rcGoal.GetGoal() - static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation;
    TFLOAT fLength = vDirection.MagnitudeXZ();
    vDirection.x /= fLength;
    vDirection.z /= fLength;

    m_vToGoal = a_rcGoal.GetGoal() - static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation;

    TUnk7F074AB4 *pMotor = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor;
    TFLOAT fDistance = TMath::Max(static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->x,
                                  static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->z) *
                       lbl_80195CAC;
    AAIObstruction &rObstruction = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMoveProbe->m_oObstruction;

    m_uiBlockerSide = 0;
    m_pBlocker = TNULL;

    TUnk7F068444 *pObject = rObstruction.m_pObject;

    if (pObject != TNULL && (pObject->m_iUnk3C == 1 || pObject->m_iUnk3C == 2)) {
        ANTWorldEntity *pBlocker = static_cast<ANTWorldEntity *>(pObject->m_pUnk34);

        if (!IsSolveable(pBlocker, a_rcGoal)) {
            Unk8();
            return TNULL;
        }

        fDistance += TMath::Max(pBlocker->Unk7F084640()->x, pBlocker->Unk7F084640()->z) * lbl_80195CB0;

        TVector4 vToBlocker = pBlocker->m_vTranslation - static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation;
        {
            TVector4 vCross;
            vCross.CrossProduct(m_vToGoal, vToBlocker);

            if (!(vCross.y >= 0.0f))
                m_uiBlockerSide |= AAIMoveSolver::SIDE_Right;
            else if (!(vCross.y <= 0.0f))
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
        oGoal.m_vGoal = static_cast<ANTWorldEntity *>(m_pUnk0C)->GetTranslation() +
                        AAIMoveSolver::YawToDirection(TINT(fSolution)) * fDistance;
        oGoal.m_fRadius = 0.0f;

        if (pMotor->Unk27(oGoal, a_fDeltaTime, oGoal.m_eMoveType) == 3) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            pWaypoint->m_vPosition = oGoal.GetGoal();
            pWaypoint->m_fRadius = 0.01f;
            pWaypoint->m_pNode = TNULL;
            for (TINT i = 0; i >= 0; i--)
                (&pWaypoint->m_uiFlags)[i] = 0;
            pWaypoint->m_uiFlags |= 9;

            m_pLastBlocker = m_pBlocker;
            m_fLastSolution = fSolution;
            return pWaypoint;
        }
    }

    Unk8();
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
    const TVector4 &rcBlocker = *a_pBlocker->Unk7F084640();
    const TVector4 &rcBBox = *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640();
    TFLOAT fMinDist = TMath::Max(rcBlocker.x, rcBlocker.z) * 1.414f;
    fMinDist += TMath::Max(rcBBox.x, rcBBox.z) * 1.414f;

    return fDistSq >= fMinDist * fMinDist;
}

// The weight kept by a suggestion that turns back on the last solution
// (0.1, in .sdata: a static the original could change).
extern TFLOAT lbl_80195CB4;

// NonMatching (about 90 words off, mostly register numbers): the original
// keeps &vDirection in r24 across the blocker loop and leaves `j++` at the
// end of that loop, where this build moves it up after the [] call.
void AAISteer::AdjustSuggestions()
{
    TBOOL bSameBlocker = TFALSE;

    if (m_pBlocker != TNULL)
        bSameBlocker = m_pBlocker == m_pLastBlocker;

    TFLOAT fSpeed = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk11();

    for (TINT i = 0; i < m_lSuggestions.Size(); i++) {
        AAIMoveSolver::Constraint *pSuggestion = &m_lSuggestions[i];

        // Don't turn back on the last solution while the same entity blocks.
        if (bSameBlocker && !(AAIMoveSolver::YawDelta(pSuggestion->m_oArc.m_fCenter, m_fLastSolution) <= 100.0f))
            pSuggestion->m_fWeight *= lbl_80195CB4;

        if (!(pSuggestion->m_fWeight <= 0.0f)) {
            TVector4 vDirection;
            vDirection = AAIMoveSolver::YawToDirection(pSuggestion->m_oArc.m_fCenter);

            // Don't follow what moves the same way.
            for (TINT j = 0; j < m_lMovingBlockers.Size(); j++) {
                TUnk7F074AB4 *pMotor = m_lMovingBlockers[j]->m_oComponents.m_pMotor;

                if (pMotor != TNULL) {
                    TFLOAT fBlockerSpeed = pMotor->Unk11();

                    if (!(fBlockerSpeed <= 0.0f)) {
                        TFLOAT fDot = pMotor->Unk23().Unk7F299154(vDirection);

                        if (!(fDot <= 0.85f)) {
                            if (!(TMath::Abs(fBlockerSpeed - fSpeed) >= 0.2f))
                                pSuggestion->m_fWeight *= 0.1f;
                            else
                                pSuggestion->m_fWeight *= 0.2f;
                        } else if (!(fDot <= 0.0f)) {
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

    switch (static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMoveProbe->CheckGroundMove(a_rcPosition, vGoal, 1)) {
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
    TVector4 vFacing = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk23();

    if (!(vFacing.MagnitudeSqXZ() <= 0.0f)) {
        const TVector4 &rcPosition = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation;

        static TFLOAT cfObstructionArc = 30.0f;

        TINT iYaw = AAIMoveSolver::DirectionToYaw(vFacing);
        TFLOAT fYaw = iYaw;
        TFLOAT fProbed = 0.0f;
        TBOOL bFound = TFALSE;
        TFLOAT fWeight = (m_uiBlockerSide & AAIMoveSolver::SIDE_Left) ? 1.0f : 0.5f;

        // Probe to one side until a free direction is found...
        while (!(fProbed >= 180.0f) && !bFound) {
            bFound = ProbeYaw(fYaw, cfObstructionArc, rcPosition, a_fDistance, fWeight);
            fYaw -= 30.0f;
            fProbed += 30.0f;

            if (!(fYaw >= 0.0f))
                fYaw += 360.0f;
        }

        // ... and to the other one.
        fWeight = (m_uiBlockerSide & AAIMoveSolver::SIDE_Right) ? 1.0f : 0.5f;
        fYaw = iYaw;
        fProbed = 0.0f;
        bFound = TFALSE;

        while (!(fProbed >= 180.0f) && !bFound) {
            bFound = ProbeYaw(fYaw, cfObstructionArc, rcPosition, a_fDistance, fWeight);
            fYaw += 30.0f;
            fProbed += 30.0f;

            if (!(fYaw < 360.0f))
                fYaw -= 360.0f;
        }
    }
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
    TUINT8 uiSide = 0;
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pUnk0C);
    TUnk7F068444 *pObject = pEntity->m_oComponents.m_pMoveProbe->m_oObstruction.m_pObject;
    TObject &rOwner = *pObject->m_pUnk34;
    ANTWorldEntity &rBlocker = static_cast<ANTWorldEntity &>(rOwner);
    ANTWorldEntity *pBlocker = &rBlocker;

    TVector4 vToBlocker = pBlocker->m_vTranslation - pEntity->m_vTranslation;
    TVector4 vCross;
    vCross.CrossProduct(m_vToGoal, vToBlocker);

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
