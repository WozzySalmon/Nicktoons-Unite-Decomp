// Unit with no code (between game/AJimmySchedule.cpp and
// game/APlayerBehaviour.cpp): its .rodata (0x8005AFE8) is the "bad_alloc"
// every unit including <new> has and the name of the player AI parameters
// file; its .sdata (0x80195A50) is the file's TRB, the symbol read from it
// (APlayerBehaviour reads it as an array of ints) and the file name.
// game/Unk7F06A114.cpp loads and frees the file. The original linker left
// out this unit's functions.

#include <new>
#include "toshi/Defines.h"

class TTRB;

TTRB *lbl_80195A50 __asm__("lbl_80195A50") = TNULL;
void *lbl_80195A54 __asm__("lbl_80195A54") = TNULL;
const TCHAR *lbl_80195A58 __asm__("lbl_80195A58") = "data/Common/playerAIParams.trb";
