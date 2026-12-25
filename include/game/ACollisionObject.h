#ifndef GAME_ACOLLISIONOBJECT_H
#define GAME_ACOLLISIONOBJECT_H

#include "toshi/T2DList.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ACollisionFunctor;
class ACollisionHitBlockOwner;
class ACollisionModelInstance;
struct ACollisionHitList;

// The collision object built by __16ACollisionObjectP7TObjecti: every world entity owns one at
// its 0x20 (ANTWorldEntity::m_pUnk20), and the ray casts in ACollisionManager2
// return the one they hit. 0x40 bytes of data, then its vtable pointer at 0x40
// (_vt.16ACollisionObject, one slot: the destructor ACollisionObject::~ACollisionObject). The
// original allocates 0x50 bytes for it, more than the 0x44 this layout gives, hence the class's own
// operator new (defined after the class, as HasCollisionFlags is: the original has no copy of it).
class ACollisionObject {
public:
    static void *operator new(unsigned int) TSTRIPPED;
    ACollisionObject(TObject *a_pOwner, TINT a_iFlags);
    virtual ~ACollisionObject();

    T2DList<ACollisionObject>::Node m_oNode; // 0x0
    TUINT8 m_aUnk08[0x8];               // 0x8
    TVector4 m_vCentre;     // 0x10: ACalamitousCollisionEntity copies slot 29 here
    TVector4 m_vHalfSize;     // 0x20: AActorJorgen writes its colour vector here
    ACollisionModelInstance *m_pList; // 0x30
    // The owner given to the constructor: the TObject part of the entity
    // (or terrain section) this collision object belongs to. The ray casts
    // (ACollisionManager2) return collision objects, so their callers read the
    // entity hit here.
    TObject *m_pOwner;     // 0x34
    TINT m_iFlags;         // 0x38: flags (the constructor's second argument; APropGlowStatic sets 0x10)
    // The owner's kind, set by the constructor from IsA tests on the owner
    // (ATerrainSection, ACameraCollisionEdge, ...).
    TINT m_iOwnerKind;         // 0x3C

    // TTRUE if any of a_iMask's flags are set (AEnemy's area attack).
    // TSTRIPPED and defined after the class: ACollisionObject.cpp emits the
    // vtable, and with it an out-of-line copy of every in-class inline.
    TBOOL HasCollisionFlags(TINT a_iMask) const TSTRIPPED;
    // Copy into the two vectors through a reference (the copy reads a named
    // local from the frame). Stripped for the same reason.
    void SetCentre(const TVector4 &a_rVec) TSTRIPPED;
    void SetHalfSize(const TVector4 &a_rVec) TSTRIPPED;

    // The searches: against this box, or the meshes when there are any.
    // a_iMeshMask, a_pFilter and the step are only passed on to the meshes.
    TINT CollideSweptBox(const TVector4 &a_rCentre, const TVector4 &a_rHalfSize, const TVector4 &a_rDirection,
                         TFLOAT *a_pfDistance, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep,
                         TINT a_iMeshMask, ACollisionFunctor *a_pFilter);
    TBOOL CollideRay(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance, TINT a_iMeshMask);
    TBOOL CollideRay(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance,
                     ACollisionHitList *a_pHits, TINT a_iMeshMask);
    TBOOL CollideSweptSphere(const TVector4 &a_rStart, TFLOAT a_fRadius, const TVector4 &a_rDirection,
                             TFLOAT *a_pfDistance, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep,
                             ACollisionFunctor *a_pFilter, TINT a_iMeshMask);
    // The sphere of a_rSphere (radius in w) against this box: TTRUE if they touch.
    static TBOOL SphereIntersectsAABB(const TVector4 &a_rSphere, const TVector4 &a_rCenter, const TVector4 &a_rHalf);
    TBOOL CollideSphere(const TVector4 &a_rSphere, TFLOAT *a_pfDepth, TVector4 *a_pNormal, TINT a_iMeshMask,
                        ACollisionFunctor *a_pFilter);
    // Adds what the box touches to a_pHits.
    void CollideBox(const TVector4 &a_rCenter, const TVector4 &a_rHalf, ACollisionHitBlockOwner *a_pHits, TINT a_iMeshMask);
}; // 0x44

// The sphere at a_rCenter (radius a_fRadius) moving along a_rDirection
// against the box a_rBoxCenter +- a_rBoxHalf (CollideSweptSphere's box test).
TBOOL SweptSphereVsBox(const TVector4 &a_rCenter, TFLOAT a_fRadius, const TVector4 &a_rDirection, TFLOAT *a_pDistance,
                  TVector4 *a_pOut, const TVector4 &a_rBoxCenter, const TVector4 &a_rBoxHalf);

inline void *ACollisionObject::operator new(unsigned int) { return TMalloc(0x50, TNULL, TNULL, -1); }
inline void ACollisionObject::SetCentre(const TVector4 &a_rVec) { m_vCentre = a_rVec; }
inline void ACollisionObject::SetHalfSize(const TVector4 &a_rVec) { m_vHalfSize = a_rVec; }
inline TBOOL ACollisionObject::HasCollisionFlags(TINT a_iMask) const { return (m_iFlags & a_iMask) ? TTRUE : TFALSE; }

#endif
