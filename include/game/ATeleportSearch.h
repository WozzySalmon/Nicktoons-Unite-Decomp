#ifndef GAME_ATELEPORTSEARCH_H
#define GAME_ATELEPORTSEARCH_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"
#include "game/AAINetwork.h"

class ANTWorldEntity;
class ACameraManager;
class AAINode;

// The 0xFE0-byte object at APlayerBehaviour+0x130: the target search state.
// It has no vtable of its own. Its name comes from its compiler-written
// destructor, fn_7F0B2034; the functions are named after their addresses.
class ATeleportSearch {
public:
    ATeleportSearch();
    ~ATeleportSearch();

    // Starts a search: the network nodes near a_pPosition (at most
    // a_iMaxNodes within a_fRange) are the candidates.
    void StartSearch(const TVector4 *a_pPosition, TINT a_iMaxNodes, ANTWorldEntity *a_pOwner, TFLOAT a_fRange, void *a_pBehaviour);
    void EndSearch();
    TBOOL UpdateSearch();

    AAINetwork::ClosestNodes m_oNodes; // 0x0: the candidates
    AAINetwork::ClosestNodes::Iterator m_itCandidate; // 0xFA4: the next candidate
    AAINode *m_pClosestNode;     // 0xFAC: the owner's closest node
    void *m_pUnkFB0;        // 0xFB0
    void *m_pUnkFB4;        // 0xFB4
    TBOOL m_bSearching;        // 0xFB8: a search is active
    TBOOL m_bUnkFBC;        // 0xFBC
    TVector4 m_vUnkFC0;     // 0xFC0
    AAINode *m_pUnkFD0; // 0xFD0
    TFLOAT m_fUnkFD4;       // 0xFD4
    TUINT8 m_aUnkFD8[0xFE0 - 0xFD8]; // 0xFD8..0xFDF
};

#endif
