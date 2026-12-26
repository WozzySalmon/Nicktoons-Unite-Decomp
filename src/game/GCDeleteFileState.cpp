// Unit 0x7F24272C-0x7F242B9C: GCDeleteFileState, the memory-card job that
// deletes the save file (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "toshi/T2Locale.h"
#include "dolphin/card.h"
#include "game/ALocaleString.h"

extern "C" {
// The memory-card library (Nintendo's SDK): read the result of the last
// call, and delete a file by its number.
}

GCDeleteFileState::GCDeleteFileState()
{
    m_iStep = 0;
    for (TINT i = 0; i < 3; i++) {
        m_pSKU->m_pSaveData->m_pSaveData->GetSlot(i)->m_oData.Init();
        m_pSKU->m_pSaveData->m_pSaveData->GetSlot(i)->m_iState = 0;
    }
    m_pSKU->m_pSaveData->InitData();
    SetStep(1);
}

GCDeleteFileState::~GCDeleteFileState()
{
}

void GCDeleteFileState::Cancel()
{
    if (m_iStep == 2) {
        while (m_iStep != 4)
            RunStep(0.0f);
    }
}

GCSaveLoadState *GCDeleteFileState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    switch (m_iStep) {
    case 1:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            m_pSKU->m_iResult = -3;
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
        m_pSKU->m_iUnmountResult = CARDGetResultCode(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (IsResetPressed()) {
            m_iStep = 4;
            break;
        }
        if (m_pSKU->m_iUnmountResult == 0) {
            if (m_pSKU->m_iMode == 2)
                m_pSKU->m_iResult = -2;
            else
                m_pSKU->m_iResult = -3;
            delete this;
            return TNULL;
        }
        SetStep(3);
        break;
    case 3:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            m_pSKU->m_iResult = -3;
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

void GCDeleteFileState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case 1:
        m_pSKU->ShowText(TNULL, 5.0f);
        if (m_pSKU->m_iMode == 2)
            Ask4(ALocaleString::GC_MEMCARD_DELETE_CONFIRM, 1, 1, 1, 1, 1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY, ALocaleString::InputCommand_Cancel, ALocaleString::GC_MEMCARD_DELETE_FILE);
        else
            Ask3(ALocaleString::GC_MEMCARD_DELETE_CONFIRM, 1, 1, 1, 1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY, ALocaleString::GC_MEMCARD_DELETE_FILE);
        break;
    case 2:
        m_pSKU->m_iUnmountResult = CARDFastDeleteAsync(0, m_pSKU->m_iFileNumber, TNULL);
        DeleteMenu();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_DELETING_FILE), 5.0f);
        break;
    case 3:
        m_pSKU->ShowText(TNULL, 5.0f);
        Ask2(ALocaleString::GC_MEMCARD_FILE_DELETE_FAIL, 1, 1, 1, -1, ALocaleString::GC_MEMCARD_CONT_WO_SAVING, ALocaleString::GC_MEMCARD_RETRY);
        break;
    }
}
