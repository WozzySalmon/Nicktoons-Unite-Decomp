#ifndef GAME_TUNK7F17BA28VECTOR_H
#define GAME_TUNK7F17BA28VECTOR_H

#include "game/ANTWorldEntity.h"
#include "toshi/T2DynamicVector.h"

// The copies of the vector template used by this unit live in
// game/APropStamper.cpp, as in TUnk7F1F6A24.h's Clear specialisation.
template <> void T2DynamicVector<ANTWorldEntity *>::Clear();
template <> void T2DynamicVector<ANTWorldEntity *>::PushBack(ANTWorldEntity *const &a_rItem);
template <> T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::Begin();
template <> T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::End();
template <> T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::Find(ANTWorldEntity *const &a_rValue);

#endif
