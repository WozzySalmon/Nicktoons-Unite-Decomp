#ifndef GAME_TCLASSVECTOR_H
#define GAME_TCLASSVECTOR_H

#include "toshi/T2DynamicVector.h"

class TClass;

// The props' class lists ("CanTrigger" and the like) are
// T2DynamicVector<const TClass *>. Under -frepo its Clear, PushBack, Size and
// destructor are emitted in game/APropTravelator.cpp (the travelator's unit)
// and IsEmpty in game/APropTrigger.cpp, their first users.
typedef T2DynamicVector<const TClass *> TClassVector;

#endif
