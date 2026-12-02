#ifndef GAME_AAINODE_H
#define GAME_AAINODE_H

#include "toshi/TVector4.h"
#include "toshi/T2SList.h"
#include "toshi/TSingleton.h"

class AAINode;

// A link between two AI nodes (OpenToshi's AAILink), 0x14 bytes: an
// element of the network's link list (game/AAINetwork.cpp) and of each
// node's link vector. Its own functions are in game/AAISteer.cpp and not
// decompiled yet.
class AAILink : public T2SList<AAILink>::Node {
public:
    // m_uiMoveType
    enum MOVETYPE {
        MOVETYPE_Walk,
        MOVETYPE_Jump,
    };

    AAILink(AAINode *a_pNodeA, AAINode *a_pNodeB, MOVETYPE a_eMoveType = MOVETYPE_Walk)
    {
        m_pNodeA = a_pNodeA;
        m_pNodeB = a_pNodeB;
        m_uiFlags = 0;
        m_uiMoveType = a_eMoveType;
    }

    TBOOL IsFlagged(TUINT8 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }

    // Stale for a_fTime seconds (the path finder avoids it meanwhile).
    void SetStale(TFLOAT a_fTime) __asm__("fn_7F1B4A4C");
    // Still stale (OpenToshi's IsStaleImp).
    TBOOL IsStaleImp() __asm__("fn_7F1B4A70");

    AAINode *m_pNodeA;   // 0x4
    AAINode *m_pNodeB;   // 0x8
    TUINT8 m_uiFlags;    // 0xC
    TUINT8 m_uiMoveType; // 0xD: MOVETYPE
    TUINT8 m_aUnk0E[2];  // 0xE..0xF
    TFLOAT m_fUnk10;     // 0x10
};

// The node's link vector at +0x20 (a T2DynamicVector<AAILink *>; the
// units that read it still use this view of it).
class TUnk7F0B4748Vector {
public:
    TUINT8 m_aUnk00[0x8];   // 0x0..0x7
    TINT m_iNumElements;    // 0x8
    TUINT8 m_aUnk0C[0x4];   // 0xC..0xF
    AAILink **m_pElements;  // 0x10
};

// A node of the AI network (OpenToshi's AAINode), 0x40 bytes: an element
// of the network's node list (game/AAINetwork.cpp). Its own functions are
// in game/AAISteer.cpp and not decompiled yet.
class AAINode : public T2SList<AAINode>::Node {
public:
    AAINode(TUINT16 a_uiID, TUINT8 a_uiNumLinks) __asm__("fn_7F1B4744");
    ~AAINode();

    void AddLink(AAILink *a_pLink) __asm__("fn_7F1B4860");
    void RemoveLink(AAILink *a_pLink) __asm__("fn_7F1B48EC");
    // The link to a_pNode (TNULL if they aren't linked).
    AAILink *GetLinkTo(AAINode *a_pNode) __asm__("fn_7F1B498C");

    TBOOL IsFlagged(TUINT16 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
    void SetFlag(TUINT16 a_uiFlag) { m_uiFlags |= a_uiFlag; }
    void ClearFlag(TUINT16 a_uiFlag) { m_uiFlags &= ~a_uiFlag; }

    TUINT8 m_aUnk04[0xC];          // 0x04..0x0F
    TVector4 m_vPosition;          // 0x10
    TUnk7F0B4748Vector m_oLinks;   // 0x20..0x33
    TUINT8 m_aUnk34[0x4];          // 0x34..0x37
    TUINT16 m_uiID;                // 0x38
    TUINT8 m_uiSegmentID;          // 0x3A: nodes of different segments aren't connected
    TUINT8 m_aUnk3B;               // 0x3B
    TUINT16 m_uiFlags;             // 0x3C: 0x8 is tested by AAIPathFinder's cache search
    TUINT8 m_aUnk3E[0x2];          // 0x3E..0x3F
};

// The 2D hash of the network's nodes (OpenToshi's AAINodeHash), in
// game/AAISteer.cpp and not decompiled yet (0x4FC0 bytes).
class AAINodeHash : public TSingleton<AAINodeHash> {
public:
    // A node found by VicinityHashCompare and its squared distance.
    struct NodeRef {
        AAINode *pNode; // 0x0
        TFLOAT fDistSq;  // 0x4
    };

    AAINodeHash(TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX, TFLOAT a_fMaxY, TUINT a_uiDivX, TUINT a_uiDivY)
        __asm__("fn_7F1B4D10");
    ~AAINodeHash();

    void Hash(AAINode *a_pNode) __asm__("fn_7F1B4F58");
    void Release(AAINode *a_pNode) __asm__("fn_7F1B50C8");
    NodeRef *VicinityHashCompare(const TVector4 &a_rvPosition, TFLOAT a_fRange, TUINT &a_ruiNumNodes, TUINT a_uiMaxNodes,
                                 TUINT8 a_uiNodeMaskFlags) __asm__("fn_7F1B5220");

    // 0x0000 is TSingleton (an empty base takes a word here).
    TUINT32 m_aUnk[0x4FBC / 4]; // 0x0004..0x4FBF: not known yet
};

#endif
