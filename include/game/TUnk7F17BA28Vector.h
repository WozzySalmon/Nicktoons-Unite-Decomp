#ifndef GAME_TUNK7F17BA28VECTOR_H
#define GAME_TUNK7F17BA28VECTOR_H

#include "game/ANTWorldEntity.h"
#include "toshi/T2DynamicVector.h"

// The copies of the vector template used by this unit live in
// game/Unk7F138780.cpp, as in TUnk7F1F6A24.h's Clear specialisation.
template <> void T2DynamicVector<ANTWorldEntity *>::Clear() __asm__("fn_7F139A3C");
template <> void T2DynamicVector<ANTWorldEntity *>::PushBack(ANTWorldEntity *const &a_rItem) __asm__("fn_7F139D1C");
template <> T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::Begin() __asm__("fn_7F139C28");
template <> T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::End() __asm__("fn_7F139C14");

#endif
