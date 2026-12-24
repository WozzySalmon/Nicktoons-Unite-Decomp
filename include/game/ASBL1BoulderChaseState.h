#ifndef GAME_ASBL1BOULDERCHASESTATE_H
#define GAME_ASBL1BOULDERCHASESTATE_H

#include "game/AMiniGameState.h"
#include "game/APlayerManager.h"
#include "game/APlayerEntity.h"
#include "game/AWaypointEntity.h"
#include "game/ACameraController.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ASBL1SandyEscortState.h"
#include "toshi/T2DynamicVector.h"
#include "game/ACurveElement.h"

// A mini-game state (0x98 bytes) that follows the curves named BoulderCam0
// and BoulderCamTarget0 with the boulders, using the controllers' positions
// and the objects named Bstart and Bend. The strings in the code give those
// names; the rest keep their addresses. The code is in
// src/game/ASBL1BoulderChaseState.cpp.
class ASBL1BoulderChaseState : public AMiniGameState {
    TDECLARE_CLASS();

public:
    ASBL1BoulderChaseState();
    virtual ~ASBL1BoulderChaseState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL UpdateGame(TFLOAT a_fDeltaTime);

    void CreateCurves(const TCHAR *a_szName, T2DynamicVector<ACurveElement> *a_pCurves);
    TBOOL UpdateCameraCurve(TFLOAT a_fDeltaTime);

    T2DynamicVector<ACurveElement> m_vecCameras; // 0x5C
    T2DynamicVector<ACurveElement> m_vecTargets; // 0x74
    TINT m_iCamera;                // 0x8C: the current camera/curve index
    TFLOAT m_fCurvePosition;              // 0x90: the position along it
    TFLOAT m_fCameraTime;              // 0x94: the time before the next camera
};

#endif
