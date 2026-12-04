// Unit 0x7F243160-0x7F24359C: TUnk7F243160, the memory-card job that loads
// the save file (include/game/TUnk7F24187C.h).
#include <new>
#include "game/TUnk7F24187C.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/TUnk7F20EFA4.h"
#include "toshi/T2Locale.h"
#include "toshi/TStringManager.h"

// A memory-card file's status (Nintendo's CARDStat, 0x6C bytes).
struct TUnk7F243160Stat {
    TCHAR m_szFileName[32]; // 0x00
    TUINT m_uiLength;       // 0x20
    TUINT m_uiTime;         // 0x24
    TCHAR m_acGameName[4];  // 0x28
    TCHAR m_acCompany[2];   // 0x2C
    TUINT8 m_aUnk2E[0x3E];  // 0x2E
};

extern "C" {
// The memory-card library (Nintendo's SDK): read the result of the last
// call, a file's status, open a file by number, read it, and close it.
TINT fn_80031DF8(TINT a_iChannel);
TINT fn_80035C40(TINT a_iChannel, TINT a_iFileNo, TUnk7F243160Stat *a_pStat);
TINT fn_80034B4C(TINT a_iChannel, TINT a_iFileNo, TUnk7F24187CFile *a_pFile);
TINT fn_80035400(TUnk7F24187CFile *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback);
TINT fn_80034D6C(TUnk7F24187CFile *a_pFile);
}

// game/SaveLoad.cpp.
void Unk7F240648(TUnk7F240314_C0 *a_pThis);

// The game and company codes a save file must have (GNOE78).
extern const TCHAR g_acSaveGameName[4] = { 'G', 'N', 'O', 'E' };
extern const TCHAR g_acSaveCompany[2] = { '7', '8' };

TUnk7F243160::TUnk7F243160()
{
    m_iStep = 0;
    m_bWrongGame = TFALSE;
    m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x3D0), 5.0f);
}

void TUnk7F243160::Unk28()
{
    if (m_iStep == 1) {
        while (m_iStep != 3)
            Unk27(0.0f);
    }
}

GCSaveLoadState *TUnk7F243160::Unk27(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Unk27(a_fDeltaTime);

    switch (m_iStep) {
    case 0: {
        TUnk7F243160Stat oStat;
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
        if (Unk7F24521C()) {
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
                return new TUnk7F243808(0x3DE, 0, 0, 0);
            } else if (m_pSKU->m_iUnmountResult != 0) {
                m_pSKU->m_iResult = -6;
                delete this;
                return new TUnk7F24359C(0);
            } else if (m_pSKU->m_pSaveData->Unk7F2404E0()) {
                m_pSKU->m_iResult = 1;
                if (m_pSKU->GetMode() == 0 || m_pSKU->GetMode() == 1)
                    Unk7F240648(&m_pSKU->m_pSaveData->m_pUnkC->m_oUnkC0);
                delete this;
                return new TUnk7F24359C(1);
            }
        }
        m_pSKU->m_iResult = -3;
        delete this;
        return new TUnk7F24272C();
    }
    return this;
}

TUnk7F243160::~TUnk7F243160()
{
}
