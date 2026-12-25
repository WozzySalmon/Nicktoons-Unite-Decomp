#ifndef GAME_ACOLLISIONOBJECT_H
#define GAME_ACOLLISIONOBJECT_H

#include "toshi/T2DList.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ACollisionModelInstance;

// The collision object built by __16ACollisionObjectP7TObjecti: every world entity owns one at
// its 0x20 (ANTWorldEntity::m_pUnk20), and the ray casts in ACollisionManager2
// return the one they hit. 0x40 bytes of data, then its vtable pointer at 0x40
// (_vt.16ACollisionObject, one slot: the destructor ACollisionObject::~ACollisionObject). The
// original allocates 0x50 bytes for it, more than the 0x44 this layout gives, hence the class's own
// operator new (defined after the class, as HasCollisionFlags is: the original has no copy of it).
class ACollisionObject {
public:
    static void *operator new(unsigned int) TSTRIPPED;
    ACollisionObject(TObject *a_pOwner, TINT a_iUnk);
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

    // The collision query; r3 is this component. The vector at r5 is the
    // filter built by the entity's slot 28.
    TINT CollideSweptBox(const TVector4 &a_rEnd, void *a_pUnk,
                     const TVector4 &a_rDirection, const TFLOAT *a_pDistance,
                     const TVector4 &a_rVelocity, TFLOAT a_fUnk,
                     TINT *a_piOut, TINT a_iUnk, TINT a_iStack);
    // The ray against the box (or the list's meshes): the first three are
    // the ray and its distance; r7 and r8 of the list's search pass through.
    TBOOL CollideRay(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance,
                      TINT a_iUnk);
    TBOOL CollideRay(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance,
                      void *a_pHits, TINT a_iUnk);
    // The box swept against the world (a_rUnk1/a_rUnk2 are the box, the
    // distance and the normal come back through the pointers).
    TBOOL CollideSweptSphere(const TVector4 &a_rCenter, const TVector4 &a_rHalf, TFLOAT *a_pDistance, TVector4 *a_pOut,
                      TINT a_iUnk5, TINT a_iUnk6, TINT a_iUnk7, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    // The sphere of a_rSphere (radius in w) against this box: TTRUE if they touch.
    static TBOOL SphereIntersectsAABB(const TVector4 &a_rSphere, const TVector4 &a_rCenter, const TVector4 &a_rHalf);
    // The last four arguments are only passed on to the list's search.
    TBOOL CollideSphere(const TVector4 &a_rSphere, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5);
    void CollideBox(const TVector4 &a_rCenter, const TVector4 &a_rHalf, void *a_pHits, TINT a_iUnk);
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
