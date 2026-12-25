#ifndef GAME_ASBL1SANDYESCORTSTATE_H
#define GAME_ASBL1SANDYESCORTSTATE_H

#include "toshi/TMatrix44.h"
#include "game/AMiniGameState.h"
#include "game/ANTWorldEntity.h"
#include "game/ANickToonsWorldState.h"
#include "game/ACameraController.h"
#include "toshi/T2Locale.h"
#include "toshi/TPString8Static.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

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
