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
#include "game/TUnk7F062634.h"
#include "game/TUnk7F1ACC00.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"
#include "toshi/TVector3.h"

// The steepest ground a character can stand on (cos 50 degrees), shared
// with AAINetwork.
extern const TFLOAT g_fProbeGroundCos __asm__("lbl_801981D0");
// How far the probe boxes reach past the character's box.
extern const TFLOAT g_fProbeSkin __asm__("lbl_801981D4");
// The square root of 2.
extern const TFLOAT g_fSqrt2 __asm__("lbl_801984E0");

// The collision cache the walk tests fill (TUnk7F0628F4, made by
// InitialiseClass).
static TUnk7F0628F4 *s_pCollisionCache __asm__("lbl_80195CD4") = TNULL;
// How far below the start the walk test looks for the ground.
static TFLOAT s_fGroundProbe __asm__("lbl_80195CD8") = 0.2f;
// TTRUE: a clear walk's goal is lowered by the box's half height.
static TBOOL s_bLowerGoal __asm__("lbl_80195CDC") = TTRUE;
// The time step of the jump test.
static TFLOAT s_fJumpTimeStep __asm__("lbl_80195CE0") = 0.05f;
// A jump may land on the ground only in its last part.
static TFLOAT s_fJumpLandTime __asm__("lbl_80195CE4") = 0.98f;
// Toshi's FLT_EPSILON.
extern const TFLOAT g_fEpsilon __asm__("lbl_801984F0");

// The record the world's box query (fn_7F064734) reads: the box, the query
// flags and mask and the collision object to ignore.
struct AAIProbeQuery {
    AAIProbeQuery()
    {
        m_iUnk00 = 2;
        m_iFlags = 0;
        m_iMask = -1;
        m_iUnk38 = 0x27;
        m_pIgnored = TNULL;
        m_pUnk40 = TNULL;
        m_iUnk44 = 0;
        m_fUnk48 = -1.0f;
        m_fUnk4C = -1.0f;
        m_vUnk50 = TVector4::VEC_ZERO;
    }

    TINT m_iUnk00;            // 0x0
    TUINT8 m_aUnk04[0xC];     // 0x4..0xF
    TVector4 m_vCentre;       // 0x10
    TVector4 m_vExtents;      // 0x20
    TINT m_iFlags;            // 0x30
    TINT m_iMask;             // 0x34
    TINT m_iUnk38;            // 0x38
    TUnk7F068444 *m_pIgnored; // 0x3C
    void *m_pUnk40;           // 0x40
    TINT m_iUnk44;            // 0x44
    TFLOAT m_fUnk48;          // 0x48
    TFLOAT m_fUnk4C;          // 0x4C
    TVector4 m_vUnk50;        // 0x50
};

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
    TINT Size() __asm__("Unk7F064A34__12TUnk7F064A34");
    AAIProbePoly **At(TINT a_iIndex) __asm__("Unk7F067888__12TUnk7F067434i");

    TINT m_iTop;
};

// An entry of the cache (TUnk7F062758): the collision object and its
// polygons.
struct AAIProbeEntry {
    TUnk7F068444 *m_pObject; // 0x0
    AAIProbePolys m_oPolys;  // 0x4
};

// The cache's entries in use (its TStack at 0x18). The two functions are
// the stack's copies in game/APropStamper.cpp.
struct AAIProbeEntries {
    TINT Size() __asm__("Unk7F139BF8__Q212TUnk7F0628F45Stack");
    AAIProbeEntry **At(TINT a_iIndex) __asm__("Unk7F139C04__Q212TUnk7F0628F45Stacki");
};

// The collision callbacks of the probes (OpenToshi's StepFilter,
// StandablePosCollideFunctor2 and GroundProbeCollideFunctor). Their slots
// are the base's but for the polygon filter (slot 1) and the group (slot
// 6).

// The step test's box: walls only; it keeps the group hit.
class AAIStepFilter : public TUnk7F1808E0Base {
public:
    AAIStepFilter(TPString8 *a_pGroup) : m_pGroup(a_pGroup) {}
    virtual TBOOL Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual void Unk6(const TPString8 &a_rName);

    TPString8 *m_pGroup; // 0x4
};

// The jump test's sweep: walls steeper than 0.2; it keeps the group hit.
class AAIJumpFilter : public TUnk7F1808E0Base {
public:
    AAIJumpFilter(TPString8 *a_pGroup) : m_pGroup(a_pGroup) {}
    virtual TBOOL Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual void Unk6(const TPString8 &a_rName);

    TPString8 *m_pGroup; // 0x4
};

// ProbeGround's sweep: only ground polygons.
class AAIGroundProbeFilter : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
};

// Their inline functions, in the order the original emits them.
inline TBOOL AAIStepFilter::Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return -a_rcNormal.y > g_fProbeGroundCos;
}

inline void AAIStepFilter::Unk6(const TPString8 &a_rName)
{
    *m_pGroup = a_rName;
}

inline TBOOL AAIJumpFilter::Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return -a_rcNormal.y > 0.2f;
}

inline void AAIJumpFilter::Unk6(const TPString8 &a_rName)
{
    *m_pGroup = a_rName;
}

inline TBOOL AAIGroundProbeFilter::Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return a_rcNormal.y > -g_fProbeGroundCos;
}

// The ray against the polygons of one cache entry: the nearest hit
// distance is stored (game/Unk7F062D44.cpp).
TBOOL Unk7F0672DC(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT *a_pfDistance,
                  AAIProbeEntry *a_pEntry, TUnk7F1808E0Base *a_pFilter) __asm__("fn_7F0672DC");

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
    if (!(fDot1 >= a_rfMin))
        a_rfMin = fDot1;
    else if (!(fDot1 <= a_rfMax))
        a_rfMax = fDot1;

    TFLOAT fDot2 = TVector3::DotProduct(a_rcAxis.AsVector3(), *a_ppTriangle[2]);
    if (!(fDot2 >= a_rfMin))
        a_rfMin = fDot2;
    else if (!(fDot2 <= a_rfMax))
        a_rfMax = fDot2;
}

// The extent of the box along a_rcAxis.
static void ProjectBox(const TVector4 &a_rcAxis, const TVector4 &a_rcCentre, const TVector4 &a_rcExtents,
                       TFLOAT &a_rfMin, TFLOAT &a_rfMax)
{
    TFLOAT fCentre = a_rcAxis.Unk7F299154(a_rcCentre);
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
        TFLOAT fCentre = vAxis.Unk7F299154(a_rcCentre);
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
            if (fBoxMax < fTriMin || !(fTriMax >= fBoxMin))
                return TFALSE;
        }
    }
    return TTRUE;
}

// The entity a collision object belongs to.
static inline ANTWorldEntity *GetEntity(const TUnk7F068444 *a_pObject)
{
    TObject &rOwner = *a_pObject->m_pUnk34;
    return &static_cast<ANTWorldEntity &>(rOwner);
}

// TTRUE for an entity's collision object (a static or a moving one).
static inline TBOOL IsEntityObject(const TUnk7F068444 *a_pObject)
{
    return a_pObject->m_iUnk3C == 1 || a_pObject->m_iUnk3C == 2;
}

void AAIMoveProbe::InitialiseClass()
{
    s_pCollisionCache = new TUnk7F0628F4();
}

void AAIMoveProbe::DeinitialiseClass()
{
    s_pCollisionCache->Unk7F062B1C();
    delete s_pCollisionCache;
    s_pCollisionCache = TNULL;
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

    TFLOAT fHeight = static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->z * 2.0f;
    TFLOAT fStepHeight = static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084634();
    return SteppedGroundTest(a_rvStart, a_rvGoal, fHeight, fStepHeight, fStepHeight, a_uiFlags);
}

// The first collision object of the cache whose polygons overlap the box
// (TNULL for none); a_rvNormal is the polygon's normal (zero for a box).
// Flag 0x20 skips the entities whose slot 30 is set; flag 8 is set when
// the object found is one of them.
static TUnk7F068444 *FindBlocker(const TVector4 &a_rvCentre, const TVector4 &a_rvExtents, TUnk7F0628F4 *a_pCache,
                                 TUnk7F1808E0Base *a_pFilter, TVector4 &a_rvNormal, TUINT &a_ruiFlags)
{
    TUnk7F068444 *pBlocker = TNULL;
    a_ruiFlags &= ~8;
    TBOOL bSkipMarked = (a_ruiFlags >> 5) & 1;
    AAIProbeEntries *pEntries = (AAIProbeEntries *)&a_pCache->m_oInUse;

    for (TINT i = 0; i < pEntries->Size(); i++) {
        AAIProbePolys *pPolys = &(*pEntries->At(i))->m_oPolys;
        if (bSkipMarked && IsEntityObject((*pEntries->At(i))->m_pObject) &&
            GetEntity((*pEntries->At(i))->m_pObject)->Unk7F084648())
            continue;

        for (TINT j = 0; j < pPolys->Size(); j++) {
            if ((*pPolys->At(j))->m_iType == 1) {
                if (TMath::AABBVsAABB(a_rvCentre, a_rvExtents, (*pPolys->At(j))->GetBoxCentre(),
                                      (*pPolys->At(j))->GetBoxExtents(), TNULL)) {
                    pBlocker = (*pEntries->At(i))->m_pObject;
                    a_rvNormal = TVector4::VEC_ZERO;
                    if (GetEntity((*pEntries->At(i))->m_pObject)->Unk7F084648())
                        a_ruiFlags |= 8;
                    break;
                }
            } else if (!a_pFilter->Unk4((*pPolys->At(j))->m_vNormal)) {
                const TVector3 *apTriangle[3];
                apTriangle[0] = &(*pPolys->At(j))->m_aVertices[0];
                apTriangle[1] = &(*pPolys->At(j))->m_aVertices[1];
                apTriangle[2] = &(*pPolys->At(j))->m_aVertices[2];
                if (TriangleIntersectsBox(apTriangle, a_rvCentre, a_rvExtents)) {
                    pBlocker = (*pEntries->At(i))->m_pObject;
                    a_rvNormal = (*pPolys->At(j))->m_vNormal;
                    if (IsEntityObject(pBlocker) && GetEntity((*pEntries->At(i))->m_pObject)->Unk7F084648())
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
                                  TFLOAT a_fUnk, TFLOAT a_fStepHeight, TUINT &a_ruiFlags, TUnk7F0628F4 *a_pCache)
{
    if (!(a_ruiFlags & 2)) {
        // Put the position on the ground (or the halfway point, if there is
        // no ground under it).
        TVector4 vPosition = a_rvPosition;
        TFLOAT fProbe = 2.0f * a_fStepHeight + g_fProbeSkin;
        TFLOAT fDistance = fProbe;
        vPosition.y -= a_fStepHeight;
        if (!ProbeGround(fDistance, vPosition, *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640(), a_pCache,
                         TFALSE)) {
            vPosition = a_rvStart + (a_rvPosition - a_rvStart) * 0.5f;
            fDistance = fProbe;
            vPosition.y -= a_fStepHeight;
            if (!ProbeGround(fDistance, vPosition, *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640(),
                             a_pCache, TFALSE))
                return -1;
        }
        vPosition.y += fDistance - g_fProbeSkin;
        a_rvPosition = vPosition;
    }

    AAIStepFilter oFilter(&m_oObstruction.m_strGroup);
    const TVector4 &rcBBox = *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640();
    TVector4 vNormal;
    TUnk7F068444 *pBlocker = FindBlocker(a_rvPosition, rcBBox, a_pCache, &oFilter, vNormal, a_ruiFlags);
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
    if (!(vNormal.y > -g_fProbeGroundCos)) {
        TFLOAT fUp = -vNormal.y;
        if (!(fUp >= 1.0f))
            fT = (1.0f - fUp) / (1.0f - g_fProbeGroundCos);
        bSlope = TTRUE;
        fClimb = fT * g_fSqrt2 + a_fStepHeight;
    } else {
        fClimb = a_fStepHeight;
    }

    a_rvPosition.y -= fClimb;
    TVector4 vBlockNormal;
    TUnk7F068444 *pObstruction = FindBlocker(a_rvPosition, rcBBox, a_pCache, &oFilter, vBlockNormal, a_ruiFlags);
    if (pObstruction == TNULL) {
        TFLOAT fDistance = 2.0f * fClimb + g_fProbeSkin;
        if (ProbeGround(fDistance, a_rvPosition, *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640(), a_pCache,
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
        m_oObstruction.m_fUnk20 = 0.0f;
        m_oObstruction.m_vNormal = vBlockNormal;
        m_oObstruction.m_fUnk24 = 0.0f;
        return -3;
    }
    return 1;
}

TINT AAIMoveProbe::SteppedGroundTest(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TFLOAT a_fUnk, TFLOAT a_fStepHeight,
                                     TFLOAT a_fUnk2, TUINT a_uiFlags)
{
    TUINT uiNoGround = a_uiFlags & 2;
    TBOOL bFlag4 = (a_uiFlags >> 2) & 1;
    TBOOL bFlag8 = (a_uiFlags >> 3) & 1;
    ResetObstruction();
    TVector4 vPosition = a_rvGoal - a_rvStart;
    TINT iSteps = TMath::CeilToInt(vPosition.Magnitude() / a_fUnk);
    vPosition = a_rvStart;
    TVector4 vGoal = a_rvGoal;
    vPosition.y -= static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->y + g_fProbeSkin;
    vGoal.y -= static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->y + g_fProbeSkin;

    TUINT uiStepFlags = 0x10;
    if (uiNoGround)
        uiStepFlags = 0x11;

    // Gather the collision objects around the whole walk.
    s_pCollisionCache->Unk7F062AB0();
    {
        TVector4 vExtents;
        vExtents = vGoal - vPosition;
        TVector4 vCentre;
        vCentre = vPosition + vExtents * 0.5f;
        vExtents.Abs4();
        vExtents.Multiply(0.5f);
        const TVector4 *pBBox = static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640();
        vExtents.x += pBBox->x;
        vExtents.y += pBBox->y;
        vExtents.y *= 2.0f;
        vExtents.z += pBBox->z;

        AAIProbeQuery oQuery;
        TINT iQueryFlags = 0;
        if (uiNoGround)
            iQueryFlags = 8;
        if (bFlag4)
            iQueryFlags |= 1;
        if (bFlag8)
            iQueryFlags |= 2;
        oQuery.m_pUnk40 = TNULL;
        oQuery.m_iUnk00 = 2;
        oQuery.m_vCentre = vCentre;
        oQuery.m_vExtents = vExtents;
        oQuery.m_iFlags = iQueryFlags;
        oQuery.m_iMask = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_iUnk24;
        oQuery.m_iMask |= 4;
        oQuery.m_pIgnored = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_pUnk20;
        TUnk801958E8::ms_pSingleton->Unk7F064734(s_pCollisionCache, &oQuery, 1);
    }

    TFLOAT fDistance = s_fGroundProbe + g_fProbeSkin;
    if (!ProbeGround(fDistance, vPosition, *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640(), s_pCollisionCache,
                     TFALSE))
        uiStepFlags |= 2;
    else
        vPosition.y += fDistance - g_fProbeSkin;
    vGoal.y = vPosition.y;

    for (TINT i = 0; i < iSteps; i++) {
        TVector4 vDirection;
        vDirection = vGoal - vPosition;
        TFLOAT fLength = vDirection.Magnitude();
        TFLOAT fStep = (a_fUnk <= fLength ? a_fUnk : fLength);
        vDirection.NormaliseXZ();
        TVector4 vNext;
        vNext = vPosition + vDirection * fStep;
        if (TestGroundStep(vPosition, vDirection, vNext, fStep, a_fStepHeight, uiStepFlags, s_pCollisionCache) != 1) {
            a_rvGoal = vPosition;
            a_rvGoal.y += static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->y;
            if (m_oObstruction.m_pObject != TNULL)
                return ProbeResult(m_oObstruction.m_pObject);
            return PROBERESULT_NoGround;
        }
        vPosition = vNext;
    }

    if (s_bLowerGoal)
        a_rvGoal.y -= static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->y;
    if (!(TMath::Abs(vPosition.y - a_rvGoal.y) - g_fProbeSkin > 2.0f * a_fStepHeight)) {
        a_rvGoal = vPosition;
        a_rvGoal.y += static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640()->y;
        return PROBERESULT_Clear;
    }
    a_rvGoal = a_rvStart;
    return PROBERESULT_Wall;
}

// Stand-in for a function removed by the linker: its 0.5f and 0.0f
// (0x80097A40) and AAIJumpFilter's vtable (0x80097AD0) are in this unit's
// .rodata, but no retained code uses them.
TSTRIPPED TFLOAT AAIMoveProbeStrippedJumpSweep(const TVector4 &a_rvOrigin, const TVector4 &a_rvDirection,
                                               TPString8 *a_pGroup)
{
    AAIJumpFilter oFilter(a_pGroup);
    TFLOAT fDistance = 0.5f;
    if (Unk7F0672DC(a_rvOrigin, a_rvDirection, &fDistance, TNULL, &oFilter))
        return 0.0f;
    return fDistance;
}

void AAIMoveProbe::Unk8()
{
    m_pMotor = static_cast<ANTWorldEntity *>(m_pUnk0C)->FindComponent<AMotorComponent>();
}

void AAIMoveProbe::ResetObstruction()
{
    m_oObstruction.Reset();
}

TINT AAIMoveProbe::ProbeResult(TUnk7F068444 *a_pObject)
{
    if (a_pObject->m_iUnk3C == 0)
        return 0;
    if (a_pObject->m_iUnk3C == 2)
        return PROBERESULT_PushableObject;
    if (IsEntityObject(a_pObject))
        return PROBERESULT_Object;
    return 0;
}

TBOOL AAIMoveProbe::ProbeGround(TFLOAT &a_rfProbeDst, const TVector4 &a_rvPosition, const TVector4 &a_rvHalfExtents,
                                TUnk7F0628F4 *a_pCache, TBOOL a_bUnk)
{
    // FRAMEGAP: the original's frame has a 16-byte slot here that no
    // instruction touches. OpenToshi's ProbeGround declares a vNormal here.
    // An unused local here matches but is not written (no padding locals);
    // see docs/prodg_notes.md "Frame gaps".
    AAIGroundProbeFilter oFilter;
    if (a_pCache == TNULL) {
        TVector4 vStart = a_rvPosition;
        vStart.y = vStart.y + a_rvHalfExtents.y - g_fProbeSkin;
        TFLOAT fDistance = a_rfProbeDst + a_rvHalfExtents.y + g_fProbeSkin;
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063D0C(
            vStart, TVector4::VEC_POSY, fDistance, static_cast<ANTWorldEntity *>(m_pUnk0C)->m_pUnk20, &oFilter, 0,
            static_cast<ANTWorldEntity *>(m_pUnk0C)->m_iUnk24, 1);
        if (pHit != TNULL &&
            (!IsEntityObject(pHit) || static_cast<ANTCharEntity *>(m_pUnk0C)->Unk7F07EBF0(GetEntity(pHit)))) {
            a_rfProbeDst = fDistance;
            return TTRUE;
        }
    } else {
        AAIProbeEntries *pEntries = (AAIProbeEntries *)&a_pCache->m_oInUse;
        TBOOL bFound = TFALSE;
        TVector4 vStart = a_rvPosition;
        vStart.y = vStart.y + a_rvHalfExtents.y - g_fProbeSkin;
        TFLOAT fNearest = a_rfProbeDst;
        for (TINT i = 0; i < pEntries->Size(); i++) {
            if (IsEntityObject((*pEntries->At(i))->m_pObject) &&
                !static_cast<ANTCharEntity *>(m_pUnk0C)->Unk7F07EBF0(GetEntity((*pEntries->At(i))->m_pObject)))
                continue;
            TFLOAT fDistance = a_rfProbeDst + a_rvHalfExtents.y + g_fProbeSkin;
            if (Unk7F0672DC(vStart, TVector4::VEC_POSY, &fDistance, *pEntries->At(i), &oFilter) &&
                !(fDistance >= fNearest)) {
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
    m_fUnk24 = m_fUnk20 = -1.0f;
    m_strGroup = TPString8();
}

TBOOL AAIMoveProbe::IsStandablePosition(const TVector4 &a_rvPosition, TFLOAT a_fProbeDist, TINT a_iUnk, TFLOAT a_fUnk)
{
    TFLOAT fDistance = a_fProbeDist;
    TVector4 vExtents = *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640();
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

    if (!(TMath::Abs(a_rvStart.y - a_rvGoal.y) <= 2.0f))
        return PROBERESULT_Wall;

    TUnk7F1ACC00 oTrajectory(s_vJumpGravity, a_rvStart, a_rvGoal, TMath::Min(a_rvStart.y, a_rvGoal.y) - 1.6f);
    TINT iFlags = 0;
    TBOOL bNoGround = TFALSE;
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    const TVector4 *pBBox = static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640();
    TINT iMask = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_iUnk24;
    TUnk7F068444 *pIgnored = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_pUnk20;
    if (a_uiFlags & 2) {
        bNoGround = TTRUE;
        iFlags = 8;
    }

    TVector4 vPosition;
    oTrajectory.Unk7F1ACF3C(vPosition, 0.0f);
    vPosition.y -= pBBox->y;
    TVector4 vNext;
    TVector4 vStep;
    TFLOAT fLength;
    TFLOAT fDistance;
    for (;;) {
        oTrajectory.Unk7F1ACF14(s_fJumpTimeStep);
        oTrajectory.Unk7F1ACF3C(vNext, 0.0f);
        vNext.y -= pBBox->y;
        vStep = vNext - vPosition;
        fDistance = fLength = vStep.Magnitude();
        if (!(fLength > g_fEpsilon))
            break;

        vStep.Divide(fLength);
        TVector4 vNormal;
        TINT iOut;
        TUnk7F068444 *pHit = (TUnk7F068444 *)pWorld->Unk7F063110(vPosition, *pBBox, vStep, &fDistance, &vNormal, 0.0f, &iOut,
                                                  pIgnored, TNULL, iFlags, iMask, 1);
        if (pHit != TNULL) {
            if (IsEntityObject(pHit)) {
                m_oObstruction.m_vNormal = vNormal;
                m_oObstruction.m_fUnk20 = TVector4::DistanceXZ(a_rvStart, vPosition);
                m_oObstruction.m_fUnk24 = 0.0f;
                m_oObstruction.m_pObject = pHit;
                return PROBERESULT_PushableObject;
            }
            if (oTrajectory.m_fUnk30 < oTrajectory.m_fUnk34 * s_fJumpLandTime ||
                vNormal.y > -g_fProbeGroundCos || !(fDistance > fLength * 0.5f)) {
                m_oObstruction.m_vNormal = vNormal;
                m_oObstruction.m_fUnk20 = TVector4::DistanceXZ(a_rvStart, vPosition);
                m_oObstruction.m_fUnk24 = -1.0f;
                m_oObstruction.m_pObject = pHit;
                return PROBERESULT_Wall;
            }
        }
        vPosition = vNext;
    }

    TFLOAT fProbe = 0.1f;
    if (!ProbeGround(fProbe, vPosition, *pBBox, TNULL, bNoGround))
        return PROBERESULT_NoGround;
    return PROBERESULT_Clear;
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

    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    TVector4 vNormal;
    TINT iOut;
    TUnk7F068444 *pHit = (TUnk7F068444 *)pWorld->Unk7F063110(
        static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F0847A8(), *static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084640(),
        vDirection, &fDistance, &vNormal, 0.0f, &iOut, static_cast<ANTWorldEntity *>(m_pUnk0C)->GetUnk20(), TNULL, iFlags,
        static_cast<ANTWorldEntity *>(m_pUnk0C)->GetUnk24(), 1);
    if (pHit == TNULL)
        return PROBERESULT_Clear;

    m_oObstruction.m_fUnk20 = fDistance;
    m_oObstruction.m_pObject = pHit;
    m_oObstruction.m_vNormal = vNormal;
    m_oObstruction.m_fUnk24 = 0.0f;
    TINT iKind = pHit->m_iUnk3C;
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
