// ATwoBufferHolder's destructor (include/game/ATwoBufferHolder.h); the class's
// vtable is written here with it.
#include <new>
#include "toshi/TMemory.h"
#include "game/ATwoBufferHolder.h"

ATwoBufferHolder::~ATwoBufferHolder()
{
    TFree(m_pUnk18);
    TFree(m_pUnk1C);
}
