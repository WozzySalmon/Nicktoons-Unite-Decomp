// A unit with no code left (0x8005E2F0-0x8005E348 in .rodata, between
// AEnemyTrigger's block and TUnk7F0C8CD0's): its own "bad_alloc", the
// TRenderName.h strings, then an unread "centreway" (the enemy schedule
// headers' name; see game/Unk7F0C3DA8.cpp).
#include <new>
#include "toshi/TRenderName.h"

// Stand-in for the removed function that named the string.
static TSTRIPPED const TCHAR *Unk8005E2F0_StrippedName() { return "centreway"; }
