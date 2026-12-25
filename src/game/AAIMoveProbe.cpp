// Unit 0x7F1B9EFC-0x7F1BC44C: AAIMoveProbe, the component that tests
// whether an AI character can make a move (OpenToshi's class of the same
// name).
#include <new>

// The "[ERROR] %s is to long" text and the TTextureFactory HAL names in
// .rodata come from these two headers.
#include "toshi/TTextureFactory.h"
#include "toshi/TSkeleton.h"
#include "game/AAIMoveProbe.h"
#include "game/AMotorComponent.h"
#include "game/ANTCharEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/ACollisionHitPool.h"
#include "game/AAIJumpTrajectory.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TVector3.h"

// The steepest ground a character can stand on (cos 50 degrees), shared
// with AAINetwork.
extern const TFLOAT g_fProbeGroundCos __asm__("g_fProbeGroundCos");
// How far the probe boxes reach past the character's box.
extern const TFLOAT g_fProbeSkin __asm__("g_fProbeSkin");
// The square root of 2.
extern const TFLOAT g_fSqrt2 __asm__("g_fSqrt2");

// The collision cache the walk tests fill (ACollisionHitPool, made by
// InitialiseClass).
// Not static: AGameLoader calls it too.
ACollisionHitPool *g_pCollisionCache __asm__("g_pCollisionCache") = TNULL;
// How far below the start the walk test looks for the ground.
static TFLOAT s_fGroundProbe __asm__("s_fGroundProbe") = 0.2f;
// TTRUE: a clear walk's goal is lowered by the box's half height.
static TBOOL s_bLowerGoal __asm__("s_bLowerGoal") = TTRUE;
// The time step of the jump test.
static TFLOAT s_fJumpTimeStep __asm__("s_fJumpTimeStep") = 0.05f;
// A jump may land on the ground only in its last part.
static TFLOAT s_fJumpLandTime __asm__("s_fJumpLandTime") = 0.98f;
// Toshi's FLT_EPSILON.
extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

// A polygon of a collision object as the cache keeps it (0x50 bytes): a
// triangle, or a box (type 1) whose centre is at 0x10 and half extents at
// 0x20.
struct AAIProbePoly {
    TINT m_iType;           // 0x0
    TUINT8 m_aUnk04[0xC];   // 0x4..0xF
    TVector3 m_aVertices[3]; // 0x10
    TUINT8 m_aUnk34[0xC];   // 0x34..0x3F
    TVector4 m_vNormal;     // 0x40

    const TVector4 &GetBoxCentre() const { return *(const TVector4 *)&m_aVertices[0]; }
    const TVector4 &GetBoxExtents() const { return *(const TVector4 *)&m_aUnk04[0x1C]; }
};

// The polygons of one collision object (a TStack: the top, then the items).
struct AAIProbePolys {
    TINT Size() __asm__("Size__13AHitStackView");
    AAIProbePoly **At(TINT a_iIndex) __asm__("At__18ACollisionModelSeti");

    TINT m_iTop;
};

// An entry of the cache (ACollisionHitBlockOwner): the collision object and its
// polygons.
struct AAIProbeEntry {
    ACollisionObject *m_pObject; // 0x0
    AAIProbePolys m_oPolys;  // 0x4
};

// The cache's entries in use (its TStack at 0x18), read through the
// stack's Count() and AtUnsafe() (their copies are in game/APropStamper.cpp).
typedef TStack<ACollisionHitBlockOwner *, 5> AAIProbeEntries;

// The collision callbacks of the probes (OpenToshi's StepFilter,
// StandablePosCollideFunctor2 and GroundProbeCollideFunctor). Their slots
// are the base's but for the polygon filter (slot 1) and the group (slot
// 6).

// The step test's box: walls only; it keeps the group hit.
class AAIStepFilter : public ACollisionFunctor {
public:
    AAIStepFilter(TPString8 *a_pGroup) : m_pGroup(a_pGroup) {}
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual void HitGroup(const TPString8 &a_rName);

    TPString8 *m_pGroup; // 0x4
};

// The jump test's sweep: walls steeper than 0.2; it keeps the group hit.
class AAIJumpFilter : public ACollisionFunctor {
public:
    AAIJumpFilter(TPString8 *a_pGroup) : m_pGroup(a_pGroup) {}
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual void HitGroup(const TPString8 &a_rName);

    TPString8 *m_pGroup; // 0x4
};

// ProbeGround's sweep: only ground polygons.
class AAIGroundProbeFilter : public ACollisionFunctor {
public:
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
};

// Their inline functions, in the order the original emits them.
inline TBOOL AAIStepFilter::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return -a_rcNormal.y > g_fProbeGroundCos;
}

inline void AAIStepFilter::HitGroup(const TPString8 &a_rName)
{
    *m_pGroup = a_rName;
}

inline TBOOL AAIJumpFilter::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return -a_rcNormal.y > 0.2f;
}

inline void AAIJumpFilter::HitGroup(const TPString8 &a_rName)
{
    *m_pGroup = a_rName;
}

inline TBOOL AAIGroundProbeFilter::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return a_rcNormal.y > -g_fProbeGroundCos;
}

// The ray against the polygons of one cache entry: the nearest hit
// distance is stored (game/ACollisionManager2.cpp).
TBOOL CollideRayWithTriangles(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT *a_pfDistance,
                  AAIProbeEntry *a_pEntry, ACollisionFunctor *a_pFilter) __asm__("CollideRayWithTriangles__FRC8TVector4T0PfP21ACollisionTriangleSetP21ACollisionFunctorView");

// The three axes (x, y and z) of the box tests, read as TVector4s (the
// original's TVector4 is 16-aligned).
static const TFLOAT s_afAxes[3][4] __attribute__((aligned(16))) = {
    { 1.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },
};

TClass *AAIMoveProbe::GetClass() const { return &ms_oClass; }
TObject *AAIMoveProbe::CreateTObject() { return new AAIMoveProbe(); }
TObject *AAIMoveProbe::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AAIMoveProbe(); }

// The extent of the triangle along a_rcAxis.
static void ProjectTriangle(const TVector4 &a_rcAxis, const TVector3 *const *a_ppTriangle, TFLOAT &a_rfMin,
                            TFLOAT &a_rfMax)
{
    a_rfMax = a_rfMin = TVector3::DotProduct(a_rcAxis.AsVector3(), *a_ppTriangle[0]);

    TFLOAT fDot1 = TVector3::DotProduct(a_rcAxis.AsVector3(), *a_ppTriangle[1]);
    if (fDot1 < a_rfMin)
        a_rfMin = fDot1;
    else if (fDot1 > a_rfMax)
        a_rfMax = fDot1;

    TFLOAT fDot2 = TVector3::DotProduct(a_rcAxis.AsVector3(), *a_ppTriangle[2]);
    if (fDot2 < a_rfMin)
        a_rfMin = fDot2;
    else if (fDot2 > a_rfMax)
        a_rfMax = fDot2;
}

// The extent of the box along a_rcAxis.
static void ProjectBox(const TVector4 &a_rcAxis, const TVector4 &a_rcCentre, const TVector4 &a_rcExtents,
                       TFLOAT &a_rfMin, TFLOAT &a_rfMax)
{
    TFLOAT fCentre = a_rcAxis.DotProduct3(a_rcCentre);
    TFLOAT fRadius = a_rcExtents.x * TMath::Abs(a_rcAxis.x) + a_rcExtents.y * TMath::Abs(a_rcAxis.y) +
                     a_rcExtents.z * TMath::Abs(a_rcAxis.z);
    a_rfMin = fCentre - fRadius;
    a_rfMax = fCentre + fRadius;
}

// TTRUE if the triangle and the box overlap (the separating axes: the
// triangle's normal, the box's axes and their cross products with the
// triangle's edges).
static TBOOL TriangleIntersectsBox(const TVector3 *const *a_ppTriangle, const TVector4 &a_rcCentre,
                                   const TVector4 &a_rcExtents)
{
    TVector4 vAxis = TVector4::VEC_ZERO;
    TVector4 avEdges[3];

    avEdges[0].Set(*a_ppTriangle[1] - *a_ppTriangle[0]);
    avEdges[1].Set(*a_ppTriangle[2] - *a_ppTriangle[0]);
    vAxis.CrossProduct(avEdges[0], avEdges[1]);

    TFLOAT fTriMin;
    TFLOAT fTriMax;
    TFLOAT fBoxMin;
    TFLOAT fBoxMax;
    fTriMax = fTriMin = TVector3::DotProduct(vAxis.AsVector3(), *a_ppTriangle[0]);
    ProjectBox(vAxis, a_rcCentre, a_rcExtents, fBoxMin, fBoxMax);
    if (fBoxMax < fTriMin || fTriMax < fBoxMin)
        return TFALSE;

    const TFLOAT *pExtents = &a_rcExtents.x;
    TINT i;
    for (i = 0; i < 3; i++) {
        vAxis = *(const TVector4 *)s_afAxes[i];
        ProjectTriangle(vAxis, a_ppTriangle, fTriMin, fTriMax);
        TFLOAT fCentre = vAxis.DotProduct3(a_rcCentre);
        fBoxMin = fCentre - pExtents[i];
        fBoxMax = fCentre + pExtents[i];
        if (fBoxMax < fTriMin || fTriMax < fBoxMin)
            return TFALSE;
    }

    avEdges[2] = avEdges[1] - avEdges[0];
    for (i = 0; i < 3; i++) {
        for (TINT j = 0; j < 3; j++) {
            vAxis.CrossProduct(avEdges[i], *(const TVector4 *)s_afAxes[j]);
            ProjectTriangle(vAxis, a_ppTriangle, fTriMin, fTriMax);
            ProjectBox(vAxis, a_rcCentre, a_rcExtents, fBoxMin, fBoxMax);
            if (fBoxMax < fTriMin || fTriMax < fBoxMin)
                return TFALSE;
        }
    }
    return TTRUE;
}

// The entity a collision object belongs to.
static inline ANTWorldEntity *GetEntity(const ACollisionObject *a_pObject)
{
    TObject &rOwner = *a_pObject->m_pOwner;
    return &static_cast<ANTWorldEntity &>(rOwner);
}

// TTRUE for an entity's collision object (a static or a moving one).
static inline TBOOL IsEntityObject(const ACollisionObject *a_pObject)
{
    return a_pObject->m_iOwnerKind == 1 || a_pObject->m_iOwnerKind == 2;
}

void AAIMoveProbe::InitialiseClass()
{
    g_pCollisionCache = new ACollisionHitPool();
}

void AAIMoveProbe::DeinitialiseClass()
{
    g_pCollisionCache->Clear();
    delete g_pCollisionCache;
    g_pCollisionCache = TNULL;
}

AAIMoveProbe::AAIMoveProbe() : m_pMotor(TNULL)
{
}

AAIMoveProbe::~AAIMoveProbe()
{
}

TINT AAIMoveProbe::CheckGroundMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags)
{
    ResetObstruction();
    TVector4 vMove = a_rvStart - a_rvGoal;
    if (vMove.MagnitudeSqXZ() <= 0.0f)
        return PROBERESULT_Clear;

    TFLOAT fHeight = static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->z * 2.0f;
    TFLOAT fStepHeight = static_cast<ANTWorldEntity *>(m_pOwner)->GetGroundCheckRadius();
    return SteppedGroundTest(a_rvStart, a_rvGoal, fHeight, fStepHeight, fStepHeight, a_uiFlags);
}

// The first collision object of the cache whose polygons overlap the box
// (TNULL for none); a_rvNormal is the polygon's normal (zero for a box).
// Flag 0x20 skips the entities whose slot 30 is set; flag 8 is set when
// the object found is one of them.
static ACollisionObject *FindBlocker(const TVector4 &a_rvCentre, const TVector4 &a_rvExtents, ACollisionHitPool *a_pCache,
                                 ACollisionFunctor *a_pFilter, TVector4 &a_rvNormal, TUINT &a_ruiFlags)
{
    ACollisionObject *pBlocker = TNULL;
    a_ruiFlags &= ~8;
    TBOOL bSkipMarked = (a_ruiFlags >> 5) & 1;
    AAIProbeEntries *pEntries = &a_pCache->m_oInUse;

    for (TINT i = 0; i < pEntries->Count(); i++) {
        AAIProbePolys *pPolys = &((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_oPolys;
        if (bSkipMarked && IsEntityObject(((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject) &&
            GetEntity(((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject)->Unk7F084648())
            continue;

        for (TINT j = 0; j < pPolys->Size(); j++) {
            if ((*pPolys->At(j))->m_iType == 1) {
                if (TMath::AABBVsAABB(a_rvCentre, a_rvExtents, (*pPolys->At(j))->GetBoxCentre(),
                                      (*pPolys->At(j))->GetBoxExtents(), TNULL)) {
                    pBlocker = ((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject;
                    a_rvNormal = TVector4::VEC_ZERO;
                    if (GetEntity(((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject)->Unk7F084648())
                        a_ruiFlags |= 8;
                    break;
                }
            } else if (!a_pFilter->PreFilterAABBPoly((*pPolys->At(j))->m_vNormal)) {
                const TVector3 *apTriangle[3];
                apTriangle[0] = &(*pPolys->At(j))->m_aVertices[0];
                apTriangle[1] = &(*pPolys->At(j))->m_aVertices[1];
                apTriangle[2] = &(*pPolys->At(j))->m_aVertices[2];
                if (TriangleIntersectsBox(apTriangle, a_rvCentre, a_rvExtents)) {
                    pBlocker = ((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject;
                    a_rvNormal = (*pPolys->At(j))->m_vNormal;
                    if (IsEntityObject(pBlocker) && GetEntity(((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject)->Unk7F084648())
                        a_ruiFlags |= 8;
                    break;
                }
            }
        }
        if (pBlocker != TNULL)
            break;
    }
    return pBlocker;
}

TINT AAIMoveProbe::TestGroundStep(const TVector4 &a_rvStart, const TVector4 &a_rvDirection, TVector4 &a_rvPosition,
                                  TFLOAT a_fUnk, TFLOAT a_fStepHeight, TUINT &a_ruiFlags, ACollisionHitPool *a_pCache)
{
    if (!(a_ruiFlags & 2)) {
        // Put the position on the ground (or the halfway point, if there is
        // no ground under it).
        TVector4 vPosition = a_rvPosition;
        TFLOAT fProbe = 2.0f * a_fStepHeight + g_fProbeSkin;
        TFLOAT fDistance = fProbe;
        vPosition.y -= a_fStepHeight;
        if (!ProbeGround(fDistance, vPosition, *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize(), a_pCache,
                         TFALSE)) {
            vPosition = a_rvStart + (a_rvPosition - a_rvStart) * 0.5f;
            fDistance = fProbe;
            vPosition.y -= a_fStepHeight;
            if (!ProbeGround(fDistance, vPosition, *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize(),
                             a_pCache, TFALSE))
                return -1;
        }
        vPosition.y += fDistance - g_fProbeSkin;
        a_rvPosition = vPosition;
    }

    AAIStepFilter oFilter(&m_oObstruction.m_strGroup);
    const TVector4 &rcBBox = *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize();
    TVector4 vNormal;
    ACollisionObject *pBlocker = FindBlocker(a_rvPosition, rcBBox, a_pCache, &oFilter, vNormal, a_ruiFlags);
    if (a_ruiFlags & 8) {
        if (a_ruiFlags & 0x10) {
            a_ruiFlags |= 0x20;
            pBlocker = FindBlocker(a_rvPosition, rcBBox, a_pCache, &oFilter, vNormal, a_ruiFlags);
        }
    } else {
        a_ruiFlags &= ~0x20;
    }
    a_ruiFlags &= ~0x10;

    TFLOAT fClimb = 0.0f;
    if (pBlocker == TNULL)
        return 1;
    TFLOAT fT = 0.0f;

    // A slope can be climbed a little higher.
    TBOOL bSlope = TFALSE;
    if (vNormal.y <= -g_fProbeGroundCos) {
        TFLOAT fUp = -vNormal.y;
        if (fUp < 1.0f)
            fT = (1.0f - fUp) / (1.0f - g_fProbeGroundCos);
        bSlope = TTRUE;
        fClimb = fT * g_fSqrt2 + a_fStepHeight;
    } else {
        fClimb = a_fStepHeight;
    }

    a_rvPosition.y -= fClimb;
    TVector4 vBlockNormal;
    ACollisionObject *pObstruction = FindBlocker(a_rvPosition, rcBBox, a_pCache, &oFilter, vBlockNormal, a_ruiFlags);
    if (pObstruction == TNULL) {
        TFLOAT fDistance = 2.0f * fClimb + g_fProbeSkin;
        if (ProbeGround(fDistance, a_rvPosition, *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize(), a_pCache,
                        TFALSE)) {
            a_ruiFlags &= ~2;
            a_rvPosition.y += fDistance;
            if (bSlope)
                a_rvPosition.y -= g_fProbeSkin * g_fSqrt2 * fT;
            else
                a_rvPosition.y -= g_fProbeSkin;
        } else if (!(a_ruiFlags & 2)) {
            return -2;
        }
    } else {
        m_oObstruction.m_pObject = pObstruction;
        m_oObstruction.m_fDistance = 0.0f;
        m_oObstruction.m_vNormal = vBlockNormal;
        m_oObstruction.m_fHeight = 0.0f;
        return -3;
    }
    return 1;
}

TINT AAIMoveProbe::SteppedGroundTest(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TFLOAT a_fUnk, TFLOAT a_fStepHeight,
                                     TFLOAT a_fUnk2, TUINT a_uiFlags)
{
    TBOOL bFlag4 = (a_uiFlags >> 2) & 1;
    TBOOL bFlag8 = (a_uiFlags >> 3) & 1;
    ResetObstruction();
    TVector4 vPosition = a_rvGoal - a_rvStart;
    TINT iSteps = TMath::CeilToInt(vPosition.Magnitude() / a_fUnk);
    vPosition = a_rvStart;
    TVector4 vGoal = a_rvGoal;
    vPosition.y -= static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->y + g_fProbeSkin;
    vGoal.y -= static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->y + g_fProbeSkin;

    TVector4 vDirection;
    // DEADLOCAL: 16 untouched bytes at 0x38. Type and name are guesses.
    TVector4 vNormal;
    TVector4 vNext;
    TUINT uiStepFlags = 0x10;
    if (a_uiFlags & 2)
        uiStepFlags = 0x11;

    // Gather the collision objects around the whole walk.
    g_pCollisionCache->ReturnOwners();
    {
        TVector4 vCentre;
        TVector4 vExtents;
        vExtents = vGoal - vPosition;
        vCentre = vPosition + vExtents * 0.5f;
        vExtents.Abs4();
        vExtents.Multiply(0.5f);
        const TVector4 *pBBox = static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize();
        vExtents.x += pBBox->x;
        vExtents.y += pBBox->y;
        vExtents.z += pBBox->z;
        vExtents.y *= 2.0f;

        ACollisionManager2BoxQuery oQuery;
        TINT iQueryFlags = 0;
        if (a_uiFlags & 2)
            iQueryFlags = 8;
        if (bFlag4)
            iQueryFlags |= 1;
        if (bFlag8)
            iQueryFlags |= 2;
        oQuery.m_pUnk40 = TNULL;
        oQuery.m_iUnk00 = 2;
        oQuery.m_vCentre = vCentre;
        oQuery.m_vExtents = vExtents;
        oQuery.m_iMask = static_cast<ANTWorldEntity *>(m_pOwner)->m_iCollisionFlags;
        oQuery.m_iFlags = iQueryFlags;
        oQuery.m_pIgnored = static_cast<ANTWorldEntity *>(m_pOwner)->m_pCollision;
        oQuery.m_iMask |= 4;
        ACollisionManager2::ms_pSingleton->CollectInBox(g_pCollisionCache, &oQuery, 1);
    }

    TFLOAT fDistance = s_fGroundProbe + g_fProbeSkin;
    if (!ProbeGround(fDistance, vPosition, *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize(), g_pCollisionCache,
                     TFALSE))
        uiStepFlags |= 2;
    else
        vPosition.y += fDistance - g_fProbeSkin;
    vGoal.y = vPosition.y;

    for (TINT i = 0; i < iSteps; i++) {
        vDirection = vGoal - vPosition;
        TFLOAT fLength = vDirection.Magnitude();
        TFLOAT fStep = TMath::Min(a_fUnk, fLength);
        vDirection.NormaliseXZ();
        vNext = vPosition + vDirection * fStep;
        if (TestGroundStep(vPosition, vDirection, vNext, fStep, a_fStepHeight, uiStepFlags, g_pCollisionCache) != 1) {
            a_rvGoal = vPosition;
            a_rvGoal.y += static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->y;
            TINT iResult = PROBERESULT_NoGround;
            if (m_oObstruction.m_pObject != TNULL)
                iResult = ProbeResult(m_oObstruction.m_pObject);
            return iResult;
        }
        vPosition = vNext;
    }

    if (s_bLowerGoal)
        a_rvGoal.y -= static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->y;
    TINT iResult;
    if (TMath::Abs(vPosition.y - a_rvGoal.y) - g_fProbeSkin <= 2.0f * a_fStepHeight) {
        a_rvGoal = vPosition;
        a_rvGoal.y += static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize()->y;
        iResult = PROBERESULT_Clear;
    } else {
        a_rvGoal = a_rvStart;
        iResult = PROBERESULT_Wall;
    }
    return iResult;
}

// Stand-in for a function removed by the linker: its 0.5f and 0.0f
// (0x80097A40) and AAIJumpFilter's vtable (0x80097AD0) are in this unit's
// .rodata, but no retained code uses them.
TSTRIPPED TFLOAT AAIMoveProbeStrippedJumpSweep(const TVector4 &a_rvOrigin, const TVector4 &a_rvDirection,
                                               TPString8 *a_pGroup)
{
    AAIJumpFilter oFilter(a_pGroup);
    TFLOAT fDistance = 0.5f;
    if (CollideRayWithTriangles(a_rvOrigin, a_rvDirection, &fDistance, TNULL, &oFilter))
        return 0.0f;
    return fDistance;
}

void AAIMoveProbe::ResetComponent()
{
    m_pMotor = static_cast<ANTWorldEntity *>(m_pOwner)->FindComponent<AMotorComponent>();
}

void AAIMoveProbe::ResetObstruction()
{
    m_oObstruction.Reset();
}

TINT AAIMoveProbe::ProbeResult(ACollisionObject *a_pObject)
{
    if (a_pObject->m_iOwnerKind == 0)
        return 0;
    if (a_pObject->m_iOwnerKind == 2)
        return PROBERESULT_PushableObject;
    if (IsEntityObject(a_pObject))
        return PROBERESULT_Object;
    return 0;
}

TBOOL AAIMoveProbe::ProbeGround(TFLOAT &a_rfProbeDst, const TVector4 &a_rvPosition, const TVector4 &a_rvHalfExtents,
                                ACollisionHitPool *a_pCache, TBOOL a_bUnk)
{
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses (OpenToshi's ProbeGround declares a vNormal here).
    TVector4 vNormal;
    AAIGroundProbeFilter oFilter;
    if (a_pCache == TNULL) {
        TVector4 vStart = a_rvPosition;
        vStart.y = vStart.y + a_rvHalfExtents.y - g_fProbeSkin;
        TFLOAT fDistance = a_rfProbeDst + a_rvHalfExtents.y + g_fProbeSkin;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(
            vStart, TVector4::VEC_POSY, fDistance, static_cast<ANTWorldEntity *>(m_pOwner)->m_pCollision, &oFilter, 0,
            static_cast<ANTWorldEntity *>(m_pOwner)->m_iCollisionFlags, 1);
        if (pHit != TNULL &&
            (!IsEntityObject(pHit) || static_cast<ANTCharEntity *>(m_pOwner)->CanStandOn(GetEntity(pHit)))) {
            a_rfProbeDst = fDistance;
            return TTRUE;
        }
    } else {
        AAIProbeEntries *pEntries = &a_pCache->m_oInUse;
        TBOOL bFound = TFALSE;
        TVector4 vStart = a_rvPosition;
        vStart.y = vStart.y + a_rvHalfExtents.y - g_fProbeSkin;
        TFLOAT fNearest = a_rfProbeDst;
        for (TINT i = 0; i < pEntries->Count(); i++) {
            if (IsEntityObject(((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject) &&
                !static_cast<ANTCharEntity *>(m_pOwner)->CanStandOn(GetEntity(((AAIProbeEntry *)pEntries->AtUnsafe(i))->m_pObject)))
                continue;
            TFLOAT fDistance = a_rfProbeDst + a_rvHalfExtents.y + g_fProbeSkin;
            if (CollideRayWithTriangles(vStart, TVector4::VEC_POSY, &fDistance, (AAIProbeEntry *)pEntries->AtUnsafe(i), &oFilter) &&
                fDistance < fNearest) {
                fNearest = fDistance;
                bFound = TTRUE;
            }
        }
        a_rfProbeDst = fNearest;
        return bFound;
    }
    return TFALSE;
}

void AAIObstruction::Reset()
{
    m_pObject = TNULL;
    m_vNormal = TVector4::VEC_ZERO;
    m_fHeight = m_fDistance = -1.0f;
    m_strGroup = TPString8();
}

TBOOL AAIMoveProbe::IsStandablePosition(const TVector4 &a_rvPosition, TFLOAT a_fProbeDist, TINT a_iUnk, TFLOAT a_fUnk)
{
    TFLOAT fDistance = a_fProbeDist;
    TVector4 vExtents = *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize();
    vExtents.x *= a_fUnk;
    vExtents.z *= a_fUnk;
    if (ProbeGround(fDistance, a_rvPosition, vExtents, TNULL, TFALSE)) {
        // The four corners of the box: at most a_iUnk of them may be over
        // nothing.
        static TVector4 s_avCorners[4] = {
            TVector4(-1.0f, 0.0f, -1.0f),
            TVector4(1.0f, 0.0f, -1.0f),
            TVector4(1.0f, 0.0f, 1.0f),
            TVector4(-1.0f, 0.0f, 1.0f),
        };
        TVector4 vHalf(vExtents.x * 0.5f, vExtents.y, vExtents.z * 0.5f);
        TVector4 vProbe;
        vProbe.w = 1.0f;
        TINT iMisses = 0;
        for (TINT i = 0; i < 4; i++) {
            vProbe.x = s_avCorners[i].x * vHalf.x + a_rvPosition.x;
            vProbe.y = a_rvPosition.y;
            vProbe.z = s_avCorners[i].z * vHalf.z + a_rvPosition.z;
            fDistance = a_fProbeDist;
            if (!ProbeGround(fDistance, vProbe, vHalf, TNULL, TFALSE) && ++iMisses > a_iUnk)
                return TFALSE;
        }
        return TTRUE;
    }
    return TFALSE;
}

TINT AAIMoveProbe::CheckJumpMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags)
{
    ResetObstruction();
    static TVector4 s_vJumpGravity(0.0f, 9.8f * 3.0f, 0.0f);

    if (TMath::Abs(a_rvStart.y - a_rvGoal.y) > 2.0f)
        return PROBERESULT_Wall;

    AAIJumpTrajectory oTrajectory(s_vJumpGravity, a_rvStart, a_rvGoal, TMath::Min(a_rvStart.y, a_rvGoal.y) - 1.6f);
    TINT iFlags = 0;
    TBOOL bNoGround = TFALSE;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    const TVector4 *pBBox = static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize();
    ACollisionObject *pIgnored = static_cast<ANTWorldEntity *>(m_pOwner)->m_pCollision;
    TINT iMask = static_cast<ANTWorldEntity *>(m_pOwner)->m_iCollisionFlags;
    if (a_uiFlags & 2) {
        bNoGround = TTRUE;
        iFlags = 8;
    }

    TVector4 vPosition;
    oTrajectory.GetPosition(vPosition, 0.0f);
    vPosition.y -= pBBox->y;
    TVector4 vNext;
    TVector4 vStep;
    TVector4 vNormal;
    TFLOAT fLength;
    TFLOAT fDistance;
    for (;;) {
        oTrajectory.Update(s_fJumpTimeStep);
        oTrajectory.GetPosition(vNext, 0.0f);
        vNext.y -= pBBox->y;
        vStep = vNext - vPosition;
        fLength = fDistance = vStep.Magnitude();
        if (fLength <= g_fEpsilon)
            break;

        vStep.Divide(fLength);
        TINT iOut;
        ACollisionObject *pHit = (ACollisionObject *)pWorld->CollideSweptAABB(vPosition, *pBBox, vStep, &fDistance, &vNormal, 0.0f, &iOut,
                                                  pIgnored, TNULL, iFlags, iMask, 1);
        if (pHit != TNULL) {
            if (IsEntityObject(pHit)) {
                m_oObstruction.m_fDistance = TVector4::DistanceXZ(a_rvStart, vPosition);
                m_oObstruction.m_fHeight = 0.0f;
                m_oObstruction.m_pObject = pHit;
                m_oObstruction.m_vNormal = vNormal;
                return PROBERESULT_PushableObject;
            }
            if (oTrajectory.GetTime() < oTrajectory.GetTotalTime() * s_fJumpLandTime ||
                vNormal.y > -g_fProbeGroundCos || fDistance <= fLength * 0.5f) {
                m_oObstruction.m_fDistance = TVector4::DistanceXZ(a_rvStart, vPosition);
                m_oObstruction.m_fHeight = -1.0f;
                m_oObstruction.m_pObject = pHit;
                m_oObstruction.m_vNormal = vNormal;
                return PROBERESULT_Wall;
            }
        }
        vPosition = vNext;
    }

    TFLOAT fProbe = 0.1f;
    if (ProbeGround(fProbe, vPosition, *pBBox, TNULL, bNoGround))
        return PROBERESULT_Clear;
    return PROBERESULT_NoGround;
}

TINT AAIMoveProbe::CheckFlyMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags)
{
    ResetObstruction();
    TINT iFlags = 0;
    TVector4 vDirection = a_rvGoal - a_rvStart;
    TFLOAT fDistance = vDirection.Magnitude();
    vDirection /= fDistance;
    if (a_uiFlags & 2)
        iFlags = 8;

    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    TVector4 vNormal;
    TINT iOut;
    ACollisionObject *pHit = (ACollisionObject *)pWorld->CollideSweptAABB(
        static_cast<ANTWorldEntity *>(m_pOwner)->GetCentre(), *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize(),
        vDirection, &fDistance, &vNormal, 0.0f, &iOut, static_cast<ANTWorldEntity *>(m_pOwner)->GetCollision(), TNULL, iFlags,
        static_cast<ANTWorldEntity *>(m_pOwner)->GetCollisionFlags(), 1);
    if (pHit == TNULL)
        return PROBERESULT_Clear;

    m_oObstruction.m_fDistance = fDistance;
    m_oObstruction.m_pObject = pHit;
    m_oObstruction.m_vNormal = vNormal;
    m_oObstruction.m_fHeight = 0.0f;
    TINT iKind = pHit->m_iOwnerKind;
    if (iKind == 0)
        return 0;
    return iKind == 2 ? PROBERESULT_PushableObject : PROBERESULT_Object;
}

// Stand-in for a function removed by the linker: its -1.0f and 0.0f
// (0x80097A80) are in this unit's .rodata, but no retained code uses them.
TSTRIPPED TFLOAT AAIMoveProbeStrippedNegOne(TBOOL a_bUnk)
{
    return a_bUnk ? -1.0f : 0.0f;
}



TClass AAIMoveProbe::ms_oClass("AAIMoveProbe", &ANavigatingComponent::ms_oClass, AAIMoveProbe::CreateTObject,
                               AAIMoveProbe::CreateTObjectInPlace, AAIMoveProbe::InitialiseClass,
                               AAIMoveProbe::DeinitialiseClass, 0x10000, sizeof(AAIMoveProbe), 16);
