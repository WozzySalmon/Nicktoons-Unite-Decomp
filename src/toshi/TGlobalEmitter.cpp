// Unit 0x7F28EBC8-0x7F28ED54: the generic global event list
// (include/toshi/TGlobalEmitter.h): TGlobalEmitter<TGenericGlobalEvent>'s
// Throw and its listener list.

#include <new>
#include "toshi/TGlobalEmitter.h"

template void TGlobalEmitter<TGenericGlobalEvent>::Throw(const TGenericGlobalEvent &);

// The linker left out this constructor (every event's constructor is
// inline); its vtable is still in .rodata.
TSTRIPPED TGenericGlobalEvent::TGenericGlobalEvent()
{
}
