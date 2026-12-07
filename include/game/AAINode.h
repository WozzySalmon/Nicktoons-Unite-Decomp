#ifndef GAME_AAINODE_H
#define GAME_AAINODE_H

#include "toshi/TVector4.h"
#include "toshi/T2SList.h"
#include "toshi/TSingleton.h"
#include "toshi/T2DynamicVector.h"

class AAINode;

// A link between two AI nodes (OpenToshi's AAILink), 0x14 bytes: an
// element of the network's link list (game/AAINetwork.cpp) and of each
// node's link vector. Its own functions are in game/AAISteer.cpp and not
// decompiled yet.
class AAILink : public T2SList<AAILink>::Node {
public:
    // m_iMoveType
    // m_uiFlags
    enum {
        FLAG_Stale = 0x20,
    };

    enum MOVETYPE {
        MOVETYPE_Walk,
        MOVETYPE_Jump,
    };

    AAILink(AAINode *a_pNodeA, AAINode *a_pNodeB, MOVETYPE a_eMoveType = MOVETYPE_Walk)
    {
        m_pNodeA = a_pNodeA;
        m_pNodeB = a_pNodeB;
        m_uiFlags = 0;
        m_iMoveType = a_eMoveType;
    }

    TBOOL IsFlagged(TUINT8 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
    void SetFlag(TUINT8 a_uiFlag) { m_uiFlags |= a_uiFlag; }
    void ClearFlag(TUINT8 a_uiFlag) { m_uiFlags &= ~a_uiFlag; }
    void SetMoveType(MOVETYPE a_eMoveType) { m_iMoveType = a_eMoveType; }

    // Stale for a_fTime seconds (the path finder avoids it meanwhile).
    void SetStale(TFLOAT a_fTime);
    // Still stale (OpenToshi's IsStaleImp).
    TBOOL IsStaleImp();
    // The node at the link's other end from a_pNode.
    AAINode *GetOtherNode(AAINode *a_pNode) const { return a_pNode == m_pNodeA ? m_pNodeB : m_pNodeA; }

    AAINode *m_pNodeA;   // 0x4
    AAINode *m_pNodeB;   // 0x8
    TUINT8 m_uiFlags;    // 0xC
    TINT8 m_iMoveType;   // 0xD: MOVETYPE (signed: the editor sign-extends it)
    TUINT8 m_aUnk0E[2];  // 0xE..0xF
    TFLOAT m_fStaleTime; // 0x10: the scheduler's time when it stops being stale
};

// A node of the AI network (OpenToshi's AAINode), 0x40 bytes: an element
// of the network's node list (game/AAINetwork.cpp). Its own functions are
// in game/AAISteer.cpp and not decompiled yet.
class AAINode : public T2SList<AAINode>::Node {
public:
    // m_uiFlags (the path searches' list marks)
    enum {
        FLAG_InClosedList = 0x20,
        FLAG_InOpenList = 0x40,
    };

    AAINode(TUINT16 a_uiID, TUINT8 a_uiNumLinks);
    ~AAINode();

    void AddLink(AAILink *a_pLink);
    void RemoveLink(AAILink *a_pLink);
    // The link to a_pNode (TNULL if they aren't linked).
    AAILink *GetLinkTo(AAINode *a_pNode);

    TBOOL IsFlagged(TUINT16 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
    void SetFlag(TUINT16 a_uiFlag) { m_uiFlags |= a_uiFlag; }
    // Inline, so 0xFE is stored as li -2 (AAINetwork::Unk7F1B002C).
    void SetSegmentID(TUINT8 a_uiSegmentID) { m_uiSegmentID = a_uiSegmentID; }
    void ClearFlag(TUINT16 a_uiFlag) { m_uiFlags &= ~a_uiFlag; }

    TUINT8 m_aUnk04[0xC];          // 0x04..0x0F
    TVector4 m_vPosition;          // 0x10
    T2DynamicVector<AAILink *> m_oLinks; // 0x20..0x37
    TUINT16 m_uiID;                // 0x38
    TUINT8 m_uiSegmentID;          // 0x3A: nodes of different segments aren't connected
    TUINT8 m_aUnk3B;               // 0x3B
    TUINT16 m_uiFlags;             // 0x3C: 0x8 is tested by AAIPathFinder's cache search
    TUINT8 m_aUnk3E[0x2];          // 0x3E..0x3F
};

// The 2D (x/z) hash of the network's nodes (OpenToshi's AAINodeHash),
// 0x4FC0 bytes: 64x64 buckets of node references (the grid of m_uiDivX x
// m_uiDivY cells wraps onto them) and the vicinity searches' results.
class AAINodeHash : public TSingleton<AAINodeHash> {
public:
    enum {
        BUCKETS_DIV = 64,
        MAX_RESULTS = 500,
        REFS_PER_ADD = 1024,
    };

    // A reference to a node in a bucket or in the free list.
    struct HashRef : public T2SList<HashRef>::Node {
        AAINode *m_pNode; // 0x4
    };

    typedef T2SList<HashRef> HashBucket;

    // A node found by VicinityHashCompare and its squared distance.
    struct NodeRef {
        AAINode *pNode; // 0x0
        TFLOAT fDistSq;  // 0x4
    };

    AAINodeHash(TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX, TFLOAT a_fMaxY, TUINT a_uiDivX, TUINT a_uiDivY);
    ~AAINodeHash();

    void Hash(AAINode *a_pNode) __asm__("fn_7F1B4F58");
    void Release(AAINode *a_pNode);
    HashBucket *GetBucket(TFLOAT a_fX, TFLOAT a_fY);
    NodeRef *VicinityHashCompare(const TVector4 &a_rvPosition, TFLOAT a_fRange, TUINT &a_ruiNumNodes, TUINT a_uiMaxNodes,
                                 TUINT8 a_uiNodeMaskFlags);

private:
    // Adds REFS_PER_ADD references to the free list.
    void AddFreeRefs()
    {
        for (TINT i = 0; i < REFS_PER_ADD; i++) {
            HashRef *pRef = new HashRef;
            pRef->m_pNode = TNULL;
            m_oFreeRefs.PushBack(pRef);
        }
    }

    TINT GetX(TFLOAT a_fX) const
    {
        TFLOAT fX = a_fX * m_fInvCellSizeX;
        if (!(fX >= 0.0f))
            return TINT(fX - 1.0f);
        return TINT(fX);
    }

    TINT GetY(TFLOAT a_fY) const
    {
        TFLOAT fY = a_fY * m_fInvCellSizeY;
        if (!(fY >= 0.0f))
            return TINT(fY - 1.0f);
        return TINT(fY);
    }

    HashBucket &GetBucket(TINT a_iX, TINT a_iY) { return m_aBuckets[a_iX & (BUCKETS_DIV - 1)][a_iY & (BUCKETS_DIV - 1)]; }

    // 0x0000 is TSingleton (an empty base takes a word here).
    HashBucket m_oFreeRefs;                              // 0x0004
    HashBucket m_aBuckets[BUCKETS_DIV][BUCKETS_DIV];     // 0x0008
    TFLOAT m_fOffsetX;                                   // 0x4008
    TFLOAT m_fOffsetY;                                   // 0x400C
    TUINT m_uiDivX;                                      // 0x4010
    TUINT m_uiDivY;                                      // 0x4014
    TFLOAT m_fInvCellSizeX;                              // 0x4018
    TFLOAT m_fInvCellSizeY;                              // 0x401C
    NodeRef m_aResults[MAX_RESULTS];                     // 0x4020
};

#endif
