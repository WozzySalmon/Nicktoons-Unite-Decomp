// Unit 0x7F24187C-0x7F24214C: GCCheckCardState, the memory-card job every
// save/load operation starts with (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "toshi/T2Locale.h"
#include "dolphin/card.h"
#include "game/ALocaleString.h"

extern "C" {
// The memory-card library (Nintendo's SDK): probe a slot (its size and
// sector size), mount it, read the result of the last call, and check it.
}

TUINT8 SaveLoadSKU::ms_aWorkArea[0xA000];

GCCheckCardState::GCCheckCardState()
{
    m_iStep = 0;
    m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_CHECK_CHECKING), 5.0f);
}

void GCCheckCardState::Cancel()
{
    switch (m_iStep) {
    case 0:
    case 1:
    case 2:
        while (m_iStep != 4)
            RunStep(0.0f);
        break;
    }
}

GCSaveLoadState *GCCheckCardState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    switch (m_iStep) {
    case 0:
        m_pSKU->m_iCardSize = 0;
        m_pSKU->m_iSectorSize = 0;
        m_pSKU->m_iUnmountResult = CARDProbeEx(0, &m_pSKU->m_iCardSize, &m_pSKU->m_iSectorSize);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (IsResetPressed()) {
            m_iStep = 4;
        } else if (m_pSKU->m_iUnmountResult != 0) {
            m_iStep = 3;
        } else if (m_pSKU->m_iSectorSize != 0x2000) {
            m_pSKU->m_iUnmountResult = -2;
            m_iStep = 3;
        } else if (!m_pSKU->m_bUnmount) {
            m_pSKU->m_iUnmountResult =
                CARDMountAsync(0, SaveLoadSKU::ms_aWorkArea, SaveLoadSKU::OnCardDetached, SaveLoadSKU::OnCardMounted);
            m_iStep = 1;
        } else {
            m_pSKU->m_iUnmountResult = CARDCheckAsync(0, TNULL);
            m_iStep = 2;
        }
        break;
    case 1:
        m_pSKU->m_iUnmountResult = CARDGetResultCode(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (IsResetPressed()) {
            m_iStep = 4;
            break;
        }
        switch (m_pSKU->m_iUnmountResult) {
        case 0:
        case -6:
        case -13:
            m_pSKU->m_iUnmountResult = CARDCheckAsync(0, TNULL);
            m_iStep = 2;
            break;
        default:
            m_iStep = 3;
            break;
        }
        break;
    case 2:
        m_pSKU->m_iUnmountResult = CARDGetResultCode(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (IsResetPressed())
            m_iStep = 4;
        else
            m_iStep = 3;
        break;
    case 3:
        switch (m_pSKU->m_iMode) {
        case 0:
        case 1:
            switch (m_pSKU->m_iUnmountResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(0);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_STARTUP_NOCARD, 0, 0, 0);
            }
        case 5:
        case 6:
            switch (m_pSKU->m_iUnmountResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(0);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_SAVE_NOCARD, 0, 0, 0);
            }
        case 2:
            switch (m_pSKU->m_iUnmountResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(1);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 1);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 1);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_LOAD_NOCARD, 0, 0, 1);
            }
        case 3:
        case 4:
            switch (m_pSKU->m_iUnmountResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(1);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 1, 0);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 1, 0);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                if (m_pSKU->m_iMode == 2)
                    return new GCFinishedState(0);
                return new GCMessageState(ALocaleString::GC_MEMCARD_LOAD_NOCARD, 0, 1, 0);
            }
        }
        break;
    }
    return this;
}

GCCheckCardState::~GCCheckCardState()
{
}
