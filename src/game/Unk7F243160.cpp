// Unit 0x7F243160-0x7F24359C: GCLoadFileState, the memory-card job that loads
// the save file (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "toshi/T2Locale.h"
#include "toshi/TStringManager.h"

extern "C" {
// The memory-card library (Nintendo's SDK): read the result of the last
// call, a file's status, open a file by number, read it, and close it.
TINT fn_80031DF8(TINT a_iChannel);
TINT fn_80035C40(TINT a_iChannel, TINT a_iFileNo, TUnk7F24187CStat *a_pStat);
TINT fn_80034B4C(TINT a_iChannel, TINT a_iFileNo, TUnk7F24187CFile *a_pFile);
TINT fn_80035400(TUnk7F24187CFile *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback);
TINT fn_80034D6C(TUnk7F24187CFile *a_pFile);
}

// game/SaveLoad.cpp.
void ApplyVolumes(AGameSettings *a_pThis);

// The game and company codes a save file must have (GNOE78).
extern const TCHAR g_acSaveGameName[4] = { 'G', 'N', 'O', 'E' };
extern const TCHAR g_acSaveCompany[3] = { '7', '8', '\0' };

GCLoadFileState::GCLoadFileState()
{
    m_iStep = 0;
    m_bWrongGame = TFALSE;
    m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x3D0), 5.0f);
}

void GCLoadFileState::Cancel()
{
    if (m_iStep == 1) {
        while (m_iStep != 3)
            RunStep(0.0f);
    }
}

GCSaveLoadState *GCLoadFileState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    switch (m_iStep) {
    case 0: {
        TUnk7F24187CStat oStat;
        m_pSKU->m_iUnmountResult = fn_80035C40(0, m_pSKU->m_iUnk98, &oStat);
        if (m_pSKU->m_iUnmountResult != 0) {
            m_iStep = 2;
            break;
        }
        if (TStringManager::String8Compare(oStat.m_acGameName, g_acSaveGameName, 4) != 0 ||
            TStringManager::String8Compare(oStat.m_acCompany, g_acSaveCompany, 2) != 0) {
            m_iStep = 2;
            m_bWrongGame = TTRUE;
            break;
        }
        m_pSKU->m_iUnmountResult = fn_80034B4C(0, m_pSKU->m_iUnk98, &m_oFile);
        if (m_pSKU->m_iUnmountResult != 0) {
            m_iStep = 2;
            break;
        }
        m_pSKU->m_iUnmountResult = fn_80035400(&m_oFile, m_pSKU->m_pSaveData->m_pData,
                                               m_pSKU->m_pSaveData->m_uiAllocSize, 0, TNULL);
        m_iStep = 1;
        break;
    }
    case 1:
        m_pSKU->m_iUnmountResult = fn_80031DF8(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (IsResetPressed()) {
            fn_80034D6C(&m_oFile);
            m_iStep = 3;
            break;
        }
        if (m_pSKU->m_iUnmountResult == 0) {
            m_pSKU->m_iUnmountResult = fn_80034D6C(&m_oFile);
            m_iStep = 2;
        } else {
            fn_80034D6C(&m_oFile);
            m_iStep = 2;
        }
        break;
    case 2:
        if (!m_bWrongGame) {
            if (m_pSKU->m_iUnmountResult == -5) {
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCMessageState(0x3DE, 0, 0, 0);
            } else if (m_pSKU->m_iUnmountResult != 0) {
                m_pSKU->m_iResult = -6;
                delete this;
                return new GCFinishedState(0);
            } else if (m_pSKU->m_pSaveData->IsValid()) {
                m_pSKU->m_iResult = 1;
                if (m_pSKU->GetMode() == 0 || m_pSKU->GetMode() == 1)
                    ApplyVolumes(&m_pSKU->m_pSaveData->m_pUnkC->m_oUnkC0);
                delete this;
                return new GCFinishedState(1);
            }
        }
        m_pSKU->m_iResult = -3;
        delete this;
        return new GCDeleteFileState();
    }
    return this;
}

GCLoadFileState::~GCLoadFileState()
{
}
