// Unit 0x7F243AB0-0x7F243BF8: GCCardRemovedState, a memory-card question job with
// no callers (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"

// The constructor was dead-stripped; the .rodata keeps its 5.0f (the
// message box's time, as in the other jobs). The body is a guess that
// uses that constant.
GCCardRemovedState::GCCardRemovedState()
{
    m_pSKU->ShowText(TNULL, 5.0f);
}

GCCardRemovedState::~GCCardRemovedState()
{
}

GCSaveLoadState *GCCardRemovedState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    if (!m_pSKU->m_bUnmount) {
        delete this;
        return new GCCheckCardState();
    }
    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        delete this;
        return new GCSaveFileState(1);
    case 2:
        m_pSKU->m_iResult = -7;
        delete this;
        return TNULL;
    }
    return this;
}
