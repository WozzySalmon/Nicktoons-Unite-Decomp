#ifndef GAME_ASBL1SANDYESCORTSTATE_H
#define GAME_ASBL1SANDYESCORTSTATE_H

#include "toshi/TMatrix44.h"
#include "game/AMiniGameState.h"
#include "game/ANTWorldEntity.h"
#include "game/AWorldStateView.h"
#include "game/ACameraController.h"
#include "toshi/T2Locale.h"
#include "toshi/TPString8Static.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

// The camera (ACamera) the controller keeps at +0x164. The three functions
// are ACamera's inline ones, which the original calls out of line; the first
// writes its vector at +0x40. APlayerInputComponent reads its camera directions at
// 0x10 and 0x30 (APlayerInputComponent::HandleDoodad).
class ACameraView {
public:
    void LookAtPoint(const TVector4 &a_rFrom, const TVector4 &a_rTo) __asm__("LookAtPoint__7ACameraRC8TVector4T1");
    // ACrockerBehaviour's waypoint search calls this on the object at
    // ACameraController::m_pUnk164, passing a waypoint position.
    TBOOL IsPointInsideFrustum(const TVector4 &a_rcPosition) __asm__("IsPointInsideFrustum__7ACameraRC8TVector4");
    void SetShakeMatrix(const TMatrix44 &a_rcTransform) __asm__("SetShakeMatrix__7ACameraRC9TMatrix44");

    TUINT8 m_aUnk00[0x10];  // 0x00..0x0F
    TVector3 m_vecRight;    // 0x10: camera direction
    TUINT8 m_aUnk1C[0x14];  // 0x1C..0x2F
    TVector3 m_vecForward;    // 0x30: camera direction
    TUINT8 m_aUnk3C[0x4];   // 0x3C..0x3F
    TVector4 m_vecUnk40;    // 0x40
    TUINT8 m_aUnk50[0x48];  // 0x50..0x97
    TFLOAT m_fFOV;        // 0x98
    TUINT8 m_aUnk9C[0x14]; // 0x9C
    TVector4 m_aBoxes[4]; // 0xB0: read by APlayerBehaviour
};

// 0x90 bytes, as in the game. The code is in
// src/game/ASBL1SandyEscortState.cpp.
class ASBL1SandyEscortState : public AMiniGameState {
    TDECLARE_CLASS();

public:
    ASBL1SandyEscortState();
    virtual ~ASBL1SandyEscortState();

    virtual TBOOL UpdateGame(TFLOAT a_fDeltaTime);

    // These two inline functions are not called. The original's .rodata
    // keeps their "Sandy" string (and no float constants: with float
    // arguments, the deferred inline adds them at the end of the unit's
    // .rodata). Defined in the .cpp: other units that read this header
    // don't have the string.
    void UnkStripped() TSTRIPPED;
    static void UnkPrint(const TCHAR *a_szName) TSTRIPPED;

    ANTWorldEntity *m_pSandy; // 0x5C
    TINT m_iState;        // 0x60: 3, 0, 1, 2
    TFLOAT m_fFade;        // 0x64: 0.5..10
    TFLOAT m_fElapsedTime;        // 0x68: elapsed time
    TUINT8 m_aUnk6C[4];     // 0x6C: keeps the vectors 16-byte aligned
    TVector4 m_vCameraPosition;    // 0x70
    TVector4 m_vCameraDirection;    // 0x80
};

#endif
