#ifndef GAME_ASSEQSTATE_H
#define GAME_ASSEQSTATE_H

#include "game/ANTGameState.h"
#include "toshi/TString8.h"

// A game state of the sequence system (0x3AC bytes): its constructor takes a
// TString8 name and a flag, and is in game/Unk7F23D16C.cpp, whose TClass is
// named ASSeqState in symbols.txt. Only the parts AActorCosmo uses are here.
class ASSeqState : public ANTGameState {
public:
    ASSeqState(const TString8 &a_rName, TINT a_iUnk) __asm__("fn_7F23D190");

    TUINT8 m_aUnk58[0x3AC - 0x58]; // 0x58..0x3AB
};

#endif
