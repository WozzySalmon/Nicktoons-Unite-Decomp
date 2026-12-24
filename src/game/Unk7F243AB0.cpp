// Unit 0x7F243AB0-0x7F243BF8: TUnk7F243AB0, a memory-card question job with
// no callers (include/game/TUnk7F24187C.h).
#include <new>
#include "game/TUnk7F24187C.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/TUnk7F20EFA4.h"

// The constructor was dead-stripped; the .rodata keeps its 5.0f (the
// message box's time, as in the other jobs). The body is a guess that
// uses that constant.
TUnk7F243AB0::TUnk7F243AB0()
{
    m_pSKU->ShowText(TNULL, 5.0f);
}

TUnk7F243AB0::~TUnk7F243AB0()
{
}

GCSaveLoadState *TUnk7F243AB0::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    if (!m_pSKU->m_bUnmount) {
        delete this;
        return new TUnk7F24187C();
    }
    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        delete this;
        return new TUnk7F243BF8(1);
    case 2:
        m_pSKU->m_iResult = -7;
        delete this;
        return TNULL;
    }
    return this;
}
