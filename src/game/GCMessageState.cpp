// Unit 0x7F243808-0x7F243AB0: GCMessageState, the memory-card job that shows
// a message with a menu (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "game/ALocaleString.h"

GCMessageState::GCMessageState(TINT a_iText, TBOOL a_bCanQuit, TINT a_iUnk2, TINT a_iUnk3)
{
    m_iUnk78 = a_iUnk2;
    m_bCanQuit = a_bCanQuit;
    m_iUnk80 = a_iUnk3;
    m_pSKU->ShowText(TNULL, 5.0f);
    if (a_bCanQuit)
        Ask3(a_iText, 1, 1, 1, 1, -1, a_iUnk2 ? ALocaleString::InputCommand_Cancel : ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY, ALocaleString::GC_MEMCARD_MANAGE);
    else if (a_iUnk3)
        Ask3(a_iText, 1, 1, 1, 1, -1, ALocaleString::InputCommand_Cancel, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY);
    else
        Ask2(a_iText, 1, 1, 1, -1, a_iUnk2 ? ALocaleString::InputCommand_Cancel : ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY);
}

GCMessageState::~GCMessageState()
{
}

GCSaveLoadState *GCMessageState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        if (m_iUnk78 || m_iUnk80)
            m_pSKU->m_iResult = -7;
        else
            m_pSKU->m_iResult = 1;
        delete this;
        return TNULL;
    case 2:
        if (m_iUnk80) {
            m_pSKU->m_iResult = 0;
            delete this;
            return TNULL;
        }
        m_pSKU->UnmountIfNeeded();
        delete this;
        return new GCCheckCardState();
    case 3:
        if (m_bCanQuit) {
            g_oTheApp.Shutdown(TTRUE);
        } else if (m_iUnk80) {
            m_pSKU->UnmountIfNeeded();
            delete this;
            return new GCCheckCardState();
        }
        break;
    }
    return this;
}
