#ifndef GAME_ACROCKERWAYPOINTS_H
#define GAME_ACROCKERWAYPOINTS_H

#include "game/AFadeTransitionState.h"
#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class TPString8;
class ACrocker;

// The list of waypoint indices built by FillIndexList. Its count is at +0x30.
class AWaypointIndexList {
public:
    AWaypointIndexList();
    TINT *At(TINT a_iIndex) { return &m_aiIndices[a_iIndex]; }
    const TINT *At(TINT a_iIndex) const { return &m_aiIndices[a_iIndex]; }
    TINT Count() const { return m_iCount; }
    void SetCount(TINT a_iCount) { m_iCount = a_iCount; }

    TINT m_aiIndices[12];              // 0x0..0x2F
    TINT m_iCount;                  // 0x30
};

// The test a waypoint search runs on each candidate position (vtable slot
// 1). It has no data, so a derived object's vptr is at 0.
class AWaypointTest {
public:
    virtual TBOOL IsPositionAllowed(const TVector4 &a_rcPosition) = 0; // slot 1
};

// The test that accepts every position (vtable _vt.16AAnyPositionTest; its function
// is emitted after the unit's static initialiser, so it is inline).
class AAnyPositionTest : public AWaypointTest {
public:
    virtual TBOOL IsPositionAllowed(const TVector4 &a_rcPosition) { return TTRUE; }
};

// The waypoint record: a format string, the list of positions and the chosen
// position. The helper functions are in game/ACrocker.cpp (Unk7F10AF08.cpp).
class ACrockerWaypoints {
public:
    ACrockerWaypoints();
    ~ACrockerWaypoints();

    TINT m_iInitialised;                   // 0x0
    AWaypointTest *m_pTest;      // 0x4: the nodes tested by the random search
    AWaypointIndexList *m_pIndices;          // 0x8: the indices
    TUINT8 m_aUnkC[0x4];            // 0xC..0xF
    TVector4 m_avPositions[12];         // 0x10..0xCF: the positions
    TINT m_iCount;                  // 0xD0: number of waypoints
    TUINT8 m_aUnkD4[0x8];            // 0xD4..0xDB
    TUINT8 m_aUnkDC[0x4];            // 0xDC..0xDF
};

// The object constructed by AWaypointSearch::AWaypointSearch: two pointers and a position list.
class AWaypointSearch {
public:
    AWaypointSearch();

    ACrockerWaypoints *m_pWaypoints;          // 0x0: the waypoint record
    AWaypointTest *m_pTest;      // 0x4: the nodes to test
    AWaypointIndexList m_oIndices;           // 0x8: the indices
};

// The strafe-point test built at AStrafePointTest::AStrafePointTest (vtable
// _vt.16AStrafePointTest).
class AStrafePointTest : public AWaypointTest {
public:
    AStrafePointTest(const TVector4 &a_r1, const TVector4 &a_r2, const TVector4 &a_r3);
    virtual TBOOL IsPositionAllowed(const TVector4 &a_rcPosition);

    TUINT8 m_aUnk4[0xC];            // 0x4..0xF
    // 0x10..0x3F: the three comparison points (three members: the
    // constructor has no array loop).
    TVector4 m_vStart;
    TVector4 m_vEnd;
    TVector4 m_vHalfSize;
};

// The small cut-scene state built at ACrockerCutSceneState::ACrockerCutSceneState: an
// AFadeTransitionState that keeps the boss (no TClass of its own: its vtable at 0x80070350 has
// the base's GetClass).
class ACrockerCutSceneState : public AFadeTransitionState {
public:
    ACrockerCutSceneState(ACrocker *a_pBoss);
    virtual ~ACrockerCutSceneState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnFadeOutDone();
    virtual void OnFadeInStart();

    ACrocker *m_pBoss; // 0x64
};

#endif
