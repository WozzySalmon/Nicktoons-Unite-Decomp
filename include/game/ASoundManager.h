#ifndef GAME_ASOUNDMANAGER_H
#define GAME_ASOUNDMANAGER_H

#include "toshi/TPString8.h"
#include "toshi/TVector3.h"

// The sound manager (game/Unk7F037D6C.cpp), which is still the original's
// code. Only the functions this unit needs are declared; their names are
// unknown, so they keep their addresses.
class ASoundManager {
public:
    TINT Unk7F03CA00(const TPString8 &a_rName) __asm__("fn_7F03CA00");
    void Unk7F03CE84(TINT a_iSound, const TVector3 &a_rcPosition, TFLOAT a_fVolume) __asm__("fn_7F03CE84");

    static ASoundManager *ms_pSingleton __asm__("lbl_80195730");
};

#endif
