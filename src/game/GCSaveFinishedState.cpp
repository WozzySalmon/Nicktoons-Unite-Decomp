// Unit 0x7F2441E0-0x7F2443F8: GCSaveFinishedState, the memory-card job that ends
// a save (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

GCSaveFinishedState::GCSaveFinishedState(TBOOL a_bSucceeded, TINT a_iUnk)
{
    m_fTime = 0.0f;
    m_bSucceeded = a_bSucceeded;
    if (a_bSucceeded) {
        if (m_pSKU->m_iFileNumber >= 0 && a_iUnk)
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_OVERWRITE_SUCCEED), 5.0f);
        else
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_SAVE_SUCCEED), 5.0f);
    } else {
        TINT iText = m_pSKU->m_iFileNumber >= 0 ? ALocaleString::GC_MEMCARD_OVERWRITE_FAIL : ALocaleString::GC_MEMCARD_SAVE_FAIL;
        m_pSKU->ShowText(TNULL, 5.0f);
        Ask2(iText, 3, 1, 3, -1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING);
    }
}

GCSaveFinishedState::~GCSaveFinishedState()
{
}

GCSaveLoadState *GCSaveFinishedState::RunStep(TFLOAT a_fDeltaTime)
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
        delete this;
        return TNULL;
    }
    return this;
}
