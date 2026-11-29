// TUnk7F006C0C's destructor (include/game/TUnk7F006C0C.h); the class's
// vtable is written here with it.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F006C0C.h"

TUnk7F006C0C::~TUnk7F006C0C()
{
    TFree(m_pUnk18);
    TFree(m_pUnk1C);
}
