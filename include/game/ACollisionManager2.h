#ifndef GAME_ACOLLISIONMANAGER2_H
#define GAME_ACOLLISIONMANAGER2_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"
#include "game/ACollisionObject.h"

// The object the flare keeps at +0x40: the collision query reads its 0x20.
class TUnk7F0649ListData {
public:
    TUINT8 m_aUnk[0x20];
    TINT m_iUnk20;
};

// The record the world's box query (ACollisionManager2::CollectInBox) reads: the box, the query
// flags and mask and the collision object to ignore (AAIMoveProbe and
// APropStamper fill it in the same order after the constructor).
struct ACollisionManager2BoxQuery {
    ACollisionManager2BoxQuery()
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
    ACollisionObject *m_pIgnored; // 0x3C
    void *m_pUnk40;           // 0x40
    TINT m_iUnk44;            // 0x44
    TFLOAT m_fUnk48;          // 0x48
    TFLOAT m_fUnk4C;          // 0x4C
    TVector4 m_vUnk50;        // 0x50
};

// The OPCODE collision world in lbl_801958E8 (game/ACollisionManager2.cpp), still
// the original's code. Only the trace called by the projectiles is declared.
class ACollisionObject;

class TObject;
class ANTWorldEntity;

// The list of every collision object. The three functions are the template
// copies the collision unit emits out of line (the iterator is a plain
// 4-byte struct, returned through a hidden pointer).
class ACollisionObjectList : public T2GenericDList {
public:
    struct Iterator {
        Iterator() {}
        Iterator(T2GenericDList::Node *a_pNode) : m_pNode(a_pNode) {}
        ~Iterator() {}
        TBOOL operator!=(const Iterator &a_rOther) const { return m_pNode != a_rOther.m_pNode; }
        void operator++(int) { m_pNode = m_pNode->m_pNext; }
        ACollisionObject *operator*() const { return (ACollisionObject *)m_pNode; }
        T2GenericDList::Node *m_pNode;
    };
    Iterator Begin() const;
    Iterator End() const;
    void PushBack(ACollisionObject *a_pItem);
};

class ACollisionManager2;

// The empty base that stores the object in lbl_801958E8 before the vtable
// pointer is set (the address-named static can't be TSingleton's own).
class ACollisionManager2Singleton {
public:
    ACollisionManager2Singleton();
};

class ACollisionManager2 : public ACollisionManager2Singleton {
public:
    ACollisionManager2();
    virtual ~ACollisionManager2();

    void AddObject(ACollisionObject *a_pFilter);
    // Collects the collision objects a query box touches (the query record's
    // layout is in game/ACollisionManager2.cpp).
    void CollectInBox(void *a_pCache, void *a_pQuery, TINT a_iUnk);
    ACollisionObjectList m_oList;         // 0x4: every collision object; the vptr is at 0xC

    // The collision search. r4 is the start, r5 the filter vector built by
    // the entity's slot 28 (AEntityAnimUnitTest passes its 0x10 vector), r6
    // the direction, r7/r8/r9 the three outputs and r10 the entity to skip.
    // The four words after the float are the owner, flags, mask and 0x27.
    void *CollideSweptAABB(const TVector4 &a_rStart, const TVector4 &a_rvFilter,
                      const TVector4 &a_rvDirection, TFLOAT *a_pfDelta,
                      TVector4 *a_pvOut, TFLOAT a_fDistance, TINT *a_piOut,
                      void *a_pIgnored, void *a_pOwner, TINT a_iFlags,
                      TINT a_iMask, TINT a_iUnk);
    // The ray cast: the first hit, or TNULL (fn_7F063540 returns r21, set
    // from a list entry's word at 0x20 or a found record).
    ACollisionObject *CollideRay(const TVector4 &a_rStart, const TVector4 &a_rDirection, const TFLOAT &a_rDistance,
                                        void *a_pHits, void *a_pFilter, void *a_pCallback, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5);
    // The search APropTransporter::MoveEntityTo uses before its slot-14 call.
    // AJellyFish reads the hit object's fields, so the result is a pointer.
    ACollisionObject *CollideAABB(const TVector4 &a_rcUnk, void *a_pUnk, void *a_pUnk2,
                     void *a_pUnk3, TINT a_iUnk, TINT a_iUnk2, TINT a_iUnk3);
    // The projectile trace: the entity hit, or TNULL. Its callers (AirBlast,
    // DoomsdayLaser, GhostWail) read its type at 0x3C and the TObject it
    // belongs to at 0x34, with no adjust on the returned pointer.
    ACollisionObject *CollideSphere(TVector4 *a_pQuery, TFLOAT *a_pfValue, void *a_pUnk,
                                void *a_pIgnored, void *a_pUnk2, TINT a_iUnk1, TINT a_iUnk2,
                                TINT a_iUnk3);
    // The swept sphere test (fn_7F0640D8): the first hit, or TNULL. Called by
    // AProjectilePocketPoofer and the AI units.
    ACollisionObject *CollideSweptSphere(const TVector4 &a_rStart, TFLOAT a_fRadius, TFLOAT a_fExtra, void *a_pUnk,
                              TFLOAT *a_pfDistance, void *a_pUnk2, void *a_pUnk3, void *a_pFilter,
                              void *a_pIgnored, TINT a_iMask, TINT a_iFlags, TINT a_iType);
    // The shorter ray cast (fn_7F063D0C): the first hit, or TNULL.
    ACollisionObject *CollideRaySolidFast(const TVector4 &a_rStart, const TVector4 &a_rDirection,
                     TFLOAT &a_rDistance, void *a_pFilter, void *a_pCallback,
                     TINT a_iFlags, TINT a_iMask, TINT a_iUnk);
    // AProjectileCleft's wider enemy search. It reads r4..r8 only; the
    // callers' r9/r10 hold leftovers of their own code, not arguments.
    TBOOL CollideRayUp(const TFLOAT &a_rDistance, void *a_pFilter,
                      TVector4 *a_pStart, TVector4 *a_pHit, TVector4 *a_pScaled);

    static ACollisionManager2 *ms_pSingleton __asm__("lbl_801958E8");
    // Inline everywhere; the original writes no copy of it (defined after
    // the class: GCC ignores the section attribute on an in-class body).
    static TSTRIPPED ACollisionManager2 *GetSingleton();
};

inline ACollisionManager2 *ACollisionManager2::GetSingleton()
{
    return ms_pSingleton;
}

inline ACollisionManager2Singleton::ACollisionManager2Singleton()
{
    ACollisionManager2::ms_pSingleton = static_cast<ACollisionManager2 *>(this);
}



// The trace returns a list of 0x14-byte records. Each record has a four-word
// header before the hit data; the list iterators below point at the headers.
struct ACollisionHitRecord {
    ACollisionHitRecord() : m_iModelInstance(0), m_iMesh(-1), m_iTriangle(-1), m_fDistance(-1.0f), m_iEntity(0) {}
    TINT m_iModelInstance;
    TINT m_iMesh;
    TINT m_iTriangle;
    TFLOAT m_fDistance;
    TINT m_iEntity;
};

struct ACollisionHitArray {
    TINT m_iUnk0;
    ACollisionHitRecord m_oHit;
};

struct ACollisionHitIteratorView {
    TINT m_iUnk0;
    ACollisionHitArray *m_pUnk4;
};

struct TUnk7F0649List {
    ACollisionHitArray *m_pUnk0;
};

// The count followed by 0x100 records passed to fn_7F063540 by the crocker
// projectiles, the flare and the water cannon (constructed on the stack: the
// records' constructor loop is inlined).
struct ACollisionHitList;
struct ACollisionHitListIterator {
    ACollisionHitListIterator(TINT a_iIndex, ACollisionHitList *a_pHits) : m_iIndex(a_iIndex), m_pHits(a_pHits) {}
    ACollisionHitListIterator(const ACollisionHitListIterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pHits(a_rOther.m_pHits) {}
    ACollisionHitListIterator &operator=(const ACollisionHitListIterator &a_rOther)
    {
        if (this != &a_rOther) {
            m_pHits = a_rOther.m_pHits;
            m_iIndex = a_rOther.m_iIndex;
        }
        return *this;
    }
    TBOOL operator!=(const ACollisionHitListIterator &a_rOther) const
    {
        return m_iIndex != a_rOther.m_iIndex || m_pHits != a_rOther.m_pHits;
    }
    TBOOL operator==(const ACollisionHitListIterator &a_rOther) const
    {
        return m_iIndex == a_rOther.m_iIndex && m_pHits == a_rOther.m_pHits;
    }
    // The record the iterator is at (defined after ACollisionHitList).
    ACollisionHitRecord *operator->() const;
    ACollisionHitListIterator &operator++()
    {
        m_iIndex++;
        return *this;
    }
    TINT m_iIndex;
    ACollisionHitList *m_pHits;
};

struct ACollisionHitList {
    ACollisionHitList() : m_iCount(0) {}
    ACollisionHitListIterator Begin() __asm__("__18ACollisionHitBeginP18ACollisionHitArray");
    ACollisionHitListIterator End() __asm__("__16ACollisionHitEndP18ACollisionHitArray");
    ACollisionHitListIterator GetIterator(TINT i);
    // Removes the record at the iterator and returns an iterator at the
    // record that followed it.
    TINT Size();
    ACollisionHitRecord *PushBack();
    ACollisionHitListIterator Erase(const ACollisionHitListIterator &a_rIterator);
    // The record added last (fn_7F069710).
    ACollisionHitRecord *Back();
    TINT m_iCount;
    ACollisionHitRecord m_aHits[0x100];
};

inline ACollisionHitRecord *ACollisionHitListIterator::operator->() const
{
    return &m_pHits->m_aHits[m_iIndex];
}

void Unk7F0649E0(ACollisionHitIteratorView *a_pOut, void *a_pList) __asm__("__18ACollisionHitBeginP18ACollisionHitArray");
void Unk7F0649F4(ACollisionHitIteratorView *a_pOut, void *a_pList) __asm__("__16ACollisionHitEndP18ACollisionHitArray");
// fn_7F18A578 passes the search's list here, AProjectileDrip passes a hit.
TVector4 GetHitNormal(void *a_pUnk);

// The object whose +0x20 is the entity a projectile tells the search to
// ignore (read at 0x7F18A76C).
struct TUnk7F063540Source {
    TUINT8 m_aUnk00[0x20];
    TObject *m_pUnk20;
};

// Turns a collision result into the world entity it hit (GetHitEntity).
class ANTWorldEntity;
ANTWorldEntity *GetHitEntity(void *a_pResult);

#endif
