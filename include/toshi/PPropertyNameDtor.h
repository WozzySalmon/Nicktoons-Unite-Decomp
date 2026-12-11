#ifndef TOSHI_PPROPERTYNAMEDTOR_H
#define TOSHI_PPROPERTYNAMEDTOR_H

// PPropertyName's empty destructor, inline under `#pragma interface`: its one
// global copy is in game/AInputMap.cpp (`#pragma implementation`), which the
// original writes after the static initialiser, as a deferred inline. Kept
// apart from PPropertyName.h so that its other inline members (Compare,
// GetName, GetSubName) are not written out there too.
#pragma interface

#include "toshi/PPropertyName.h"

inline PPropertyName::~PPropertyName()
{
}

#endif
