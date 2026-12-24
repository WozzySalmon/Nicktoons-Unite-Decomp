// Unit with no code (between game/AJimmySchedule.cpp and
// game/APlayerBehaviour.cpp): its .rodata (0x8005AFE8) is the "bad_alloc"
// every unit including <new> has and the name of the player AI parameters
// file; its .sdata (0x80195A50) is the file's TRB, the symbol read from it
// (APlayerBehaviour reads it as an array of ints) and the file name.
// game/ALevelWorld.cpp loads and frees the file. The original linker left
// out this unit's functions.

#include <new>
#include "toshi/Defines.h"

class TTRB;

TTRB *g_pPlayerAIParamsTRB __asm__("g_pPlayerAIParamsTRB") = TNULL;
void *g_piPlayerAIParams __asm__("g_piPlayerAIParams") = TNULL;
const TCHAR *g_szPlayerAIParamsFile __asm__("g_szPlayerAIParamsFile") = "data/Common/playerAIParams.trb";
