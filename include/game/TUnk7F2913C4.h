#ifndef GAME_TUNK7F2913C4_H
#define GAME_TUNK7F2913C4_H

#include "game/ANTWorldEntity.h"

// The square-in-a-box test in game/Unk7F28F5D8.cpp: the first three vectors
// are read from r3-r5, the fourth from r6, and r7 is a TBOOL.
TBOOL TMath_AABBVsAABB(const TVector4 *a_p1, const TVector4 *a_p2, const TVector4 *a_p3,
                  const TVector4 *a_p4, TBOOL a_bUnk) __asm__("AABBVsAABB__5TMathRC8TVector4N31Pi");

#endif
