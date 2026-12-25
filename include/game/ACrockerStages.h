#ifndef GAME_ACROCKERSTAGES_H
#define GAME_ACROCKERSTAGES_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The 0x700-byte table ACrockerBehaviour allocates in fn_7F111F98. It holds
// the waypoints named "Stage%dwaypoint_%.2d" (three stages, numbered from 1),
// each waypoint keeping its translation and the indices of its neighbours,
// plus the random-neighbour and nearest-waypoint searches on that table.
// Every function only has an address name. Defined in
// src/game/ACrockerBehaviour.cpp.
struct ACrockerStageWaypoint {
    TVector4 m_vecPosition;    // 0x0
    TINT m_iNumNeighbours;     // 0x10
    TINT *m_piNeighbours;      // 0x14
    TUINT8 m_aUnk18[0x8];      // 0x18..0x1F
};

struct ACrockerStage {
    TINT m_iNumWaypoints;      // 0x0
    ACrockerStageWaypoint *m_pWaypoints; // 0x4
};

class ACrockerStages {
public:
    ACrockerStages();
    void LoadStages();
    void LoadStage(TINT a_iStage);
    void SetStage(TINT a_iStage);
    TINT PickNeighbour();
    TINT FindNearestWaypoint(const TVector4 &a_rcPosition);
    void SetCurrentWaypoint(TINT a_iIndex);
    ACrockerStageWaypoint *GetWaypoint(TINT a_iIndex);
    TINT GetCurrentWaypoint();

    TINT m_iLoaded;              // 0x0
    TINT m_iNumWaypoints;      // 0x4
    TUINT8 m_aUnk8[0x8];       // 0x8..0xF
    ACrockerStageWaypoint m_aWaypoints[0x24]; // 0x10
    TINT m_iNumNeighbours;            // 0x490
    TINT m_aiNeighbours[0x90]; // 0x494
    ACrockerStage m_aStages[3]; // 0x6D4
    TINT m_iStage;            // 0x6EC: the stage
    TINT m_iWaypoint;            // 0x6F0: the waypoint
    TUINT8 m_aUnk6F4[0xC];     // 0x6F4..0x6FF
};

#endif
