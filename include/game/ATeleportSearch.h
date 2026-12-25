#ifndef GAME_ATELEPORTSEARCH_H
#define GAME_ATELEPORTSEARCH_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"
#include "game/AAINetwork.h"

class ANTCharEntity;
class ANTWorldEntity;
class ACameraManager;
class AAINode;

// The 0xFE0-byte object at APlayerBehaviour+0x130: the target search state. It
// has no vtable of its own. Its name comes from its compiler-written
// destructor, ATeleportSearch::~ATeleportSearch.
class ATeleportSearch {
public:
    ATeleportSearch();
    ~ATeleportSearch();

    // Starts a search: the network nodes near a_pPosition (at most
    // a_iMaxNodes within a_fRange) are the candidates.
    void StartSearch(const TVector4 *a_pPosition, TINT a_iMaxNodes, ANTWorldEntity *a_pOwner, TFLOAT a_fRange, ANTWorldEntity *a_pBehaviour);
    void EndSearch();
    TBOOL UpdateSearch();

    AAINetwork::ClosestNodes m_oNodes; // 0x0: the candidates
    AAINetwork::ClosestNodes::Iterator m_itCandidate; // 0xFA4: the next candidate
    AAINode *m_pClosestNode;     // 0xFAC: the owner's closest node
    ANTWorldEntity *m_pFollower;        // 0xFB0
    ANTWorldEntity *m_pPlayer;        // 0xFB4
    TBOOL m_bSearching;        // 0xFB8: a search is active
    TBOOL m_bFound;        // 0xFBC
    TVector4 m_vPosition;     // 0xFC0
    AAINode *m_pBestNode; // 0xFD0
    TFLOAT m_fBestCost;       // 0xFD4
    TUINT8 m_aUnkFD8[0xFE0 - 0xFD8]; // 0xFD8..0xFDF
};

#endif
