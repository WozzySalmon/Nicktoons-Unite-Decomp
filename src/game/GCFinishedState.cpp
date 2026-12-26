// Unit 0x7F24359C-0x7F243808: GCFinishedState, the memory-card job that ends
// an operation (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

GCFinishedState::GCFinishedState(TBOOL a_bSucceeded)
{
    m_fTime = 0.0f;
    m_bSucceeded = a_bSucceeded;
    if (a_bSucceeded) {
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_LOAD_SUCCEED), 5.0f);
    } else {
        m_pSKU->ShowText(TNULL, 5.0f);
        if (m_pSKU->m_iMode == 2)
            Ask3(ALocaleString::GC_MEMCARD_LOAD_FAIL, 3, 2, 2, 3, -1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::InputCommand_Cancel);
        else
            Ask2(ALocaleString::GC_MEMCARD_LOAD_FAIL, 3, 2, 3, -1, -1, -1);
    }
}

// A function with no callers (dead-stripped) sat here: the .rodata has a
// second 0.0f, 5.0f pair between the constructor's and RunStep's 1.5f. Its
// body is a guess (the success message without the text) that uses the two
// constants in that order.
GCFinishedState::GCFinishedState()
{
    m_fTime = 0.0f;
    m_bSucceeded = TTRUE;
    m_pSKU->ShowText(TNULL, 5.0f);
}

GCFinishedState::~GCFinishedState()
{
}

GCSaveLoadState *GCFinishedState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    if (m_bSucceeded) {
        m_fTime += a_fDeltaTime;
        if (m_fTime < 1.5f)
            return this;
        delete this;
        return TNULL;
    }

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        delete this;
        return new GCCheckCardState();
    case 2:
        if (m_pSKU->m_iResult == -1 && m_pSKU->m_iMode == 2)
            m_pSKU->m_iResult = 0;
        delete this;
        return TNULL;
    case 3:
        m_pSKU->m_iResult = -7;
        delete this;
        return TNULL;
    }
    return this;
}
