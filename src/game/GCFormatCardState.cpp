// Unit 0x7F242B9C-0x7F243160: GCFormatCardState, the memory-card job that
// formats the card (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "toshi/T2Locale.h"
#include "dolphin/card.h"
#include "game/ALocaleString.h"

extern "C" {
// The memory-card library (Nintendo's SDK): read the result of the last
// call, and format a card.
}

GCFormatCardState::GCFormatCardState(TINT a_iUnk)
{
    m_iUnk7C = a_iUnk;
    m_iStep = 0;
    SetStep(1);
}

GCFormatCardState::~GCFormatCardState()
{
}

void GCFormatCardState::Cancel()
{
    if (m_iStep == 3) {
        while (m_iStep != 5)
            RunStep(0.0f);
    }
}

GCSaveLoadState *GCFormatCardState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    switch (m_iStep) {
    case 1:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            if (m_iUnk7C == 1)
                m_pSKU->m_iResult = -3;
            else
                m_pSKU->m_iResult = -7;
            delete this;
            return TNULL;
        case 2:
            delete this;
            return new GCCheckCardState();
        case 3:
            if (m_pSKU->m_iMode == 2) {
                m_pSKU->m_iResult = -7;
                delete this;
                return TNULL;
            }
        case 4:
            SetStep(2);
            break;
        }
        break;
    case 2:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 2:
            delete this;
            return new GCCheckCardState();
        case 1:
            SetStep(3);
            break;
        }
        break;
    case 3:
        m_pSKU->m_iUnmountResult = CARDGetResultCode(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (IsResetPressed()) {
            m_iStep = 5;
            break;
        }
        switch (m_pSKU->m_iUnmountResult) {
        case 0:
            if (m_pSKU->m_iMode == 2) {
                m_pSKU->m_iResult = -9;
                delete this;
                return TNULL;
            } else if (m_pSKU->GetMode() != 6 && m_pSKU->GetMode() != 5) {
                m_pSKU->m_iResult = 1;
                delete this;
                return TNULL;
            } else {
                delete this;
                return new GCSaveFileState(1);
            }
        case -5:
            m_pSKU->m_iResult = -1;
            delete this;
            return new GCMessageState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0);
        default:
            SetStep(4);
            break;
        }
        break;
    case 4:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            m_pSKU->m_iResult = -7;
            delete this;
            return TNULL;
        case 2:
            delete this;
            return new GCCheckCardState();
        }
        break;
    }
    return this;
}

void GCFormatCardState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case 1:
        m_pSKU->ShowText(TNULL, 5.0f);
        if (m_pSKU->GetMode() == 4 || m_pSKU->GetMode() == 3)
            Ask3(ALocaleString::GC_MEMCARD_FORMAT_OPTION, 1, 1, 1, 1, -1, ALocaleString::InputCommand_Cancel, ALocaleString::GC_MEMCARD_RETRY, ALocaleString::GC_MEMCARD_FORMAT_CARD);
        else if (m_pSKU->m_iMode == 2)
            Ask4(ALocaleString::GC_MEMCARD_FORMAT_OPTION, 1, 1, 1, 1, 1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY, ALocaleString::InputCommand_Cancel, ALocaleString::GC_MEMCARD_FORMAT_CARD);
        else
            Ask3(ALocaleString::GC_MEMCARD_FORMAT_OPTION, 1, 1, 1, 1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY, ALocaleString::GC_MEMCARD_FORMAT_CARD);
        break;
    case 2:
        m_pSKU->ShowText(TNULL, 5.0f);
        DeleteMenu();
        Ask2(ALocaleString::GC_MEMCARD_FORMAT_CONFIRM, 10, 11, 11, -1, -1, -1);
        break;
    case 3:
        m_pSKU->m_iUnmountResult = CARDFormatAsync(0, TNULL);
        DeleteMenu();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_FORMAT_FORMATTING), 5.0f);
        break;
    case 4:
        m_pSKU->ShowText(TNULL, 5.0f);
        Ask2(ALocaleString::GC_MEMCARD_FORMAT_FAIL, 1, 1, 1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY);
        break;
    }
}
