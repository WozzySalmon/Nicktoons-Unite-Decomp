// Unit 0x7F24214C-0x7F24272C: GCFindFileState, the memory-card job that looks
// for the save file and the free space (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"

extern "C" {
// The memory-card library (Nintendo's SDK): open and close a file, and read
// the free bytes and file entries.
TINT fn_80034C50(TINT a_iChannel, const TCHAR *a_szFileName, CARDFileInfo *a_pFile);
TINT fn_80034D6C(CARDFileInfo *a_pFile);
TINT fn_80031E28(TINT a_iChannel, TINT *a_piBytesFree, TINT *a_piFilesFree);
}

// The memory card file's name (game/SaveLoadSKU.cpp).
extern const TCHAR *g_szSaveFileName __asm__("g_szSaveFileName");
// The free bytes a new save file needs (defined at the end of the file, so
// the compiler loads it instead of using the number).
extern const TINT g_iSaveFileBytes;

GCFindFileState::GCFindFileState()
{
}

GCSaveLoadState *GCFindFileState::RunStep(TFLOAT a_fDeltaTime)
{
    CARDFileInfo oFile;

    GCSaveLoadState::RunStep(a_fDeltaTime);

    m_pSKU->m_iFileNumber = -1;
    m_pSKU->m_iUnmountResult = fn_80034C50(0, g_szSaveFileName, &oFile);
    if (m_pSKU->m_iUnmountResult == 0) {
        m_pSKU->m_iFileNumber = oFile.m_iFileNo;
        m_pSKU->m_iUnmountResult = fn_80034D6C(&oFile);
    }
    if (m_pSKU->m_iUnmountResult != 0 && m_pSKU->m_iUnmountResult != -4) {
        switch (m_pSKU->m_iMode) {
        case 0:
        case 1:
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCFinishedState(0);
        case 5:
        case 6:
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCSaveFinishedState(0, 1);
        case 2:
        case 3:
        case 4:
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCFinishedState(0);
        }
    }

    m_pSKU->m_iFreeBytes = 0;
    m_pSKU->m_iFreeFiles = 0;
    m_pSKU->m_iUnmountResult = fn_80031E28(0, &m_pSKU->m_iFreeBytes, &m_pSKU->m_iFreeFiles);

    switch (m_pSKU->m_iMode) {
    case 0:
    case 1:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCFinishedState(0);
        } else if (m_pSKU->m_iFileNumber >= 0) {
            delete this;
            return new GCLoadFileState();
        } else if (m_pSKU->m_iFreeBytes < g_iSaveFileBytes || m_pSKU->m_iFreeFiles <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new GCMessageState(0x3BD, 1, 0, 0);
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return TNULL;
        }
    case 5:
    case 6:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCSaveFinishedState(0, 1);
        } else if (m_pSKU->m_iFileNumber >= 0) {
            delete this;
            return new GCSaveFileState(0);
        } else if (m_pSKU->m_iFreeBytes < g_iSaveFileBytes || m_pSKU->m_iFreeFiles <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new GCMessageState(0x3C6, 0, 0, 0);
        } else {
            delete this;
            return new GCSaveFileState(1);
        }
    case 2:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCFinishedState(0);
        } else if (m_pSKU->m_iFileNumber >= 0) {
            delete this;
            return new GCLoadFileState();
        } else if (m_pSKU->m_iFreeBytes < g_iSaveFileBytes || m_pSKU->m_iFreeFiles <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new GCMessageState(0x3C6, 0, 0, 1);
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return TNULL;
        }
    case 3:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCFinishedState(0);
        } else if (m_pSKU->m_iFileNumber >= 0) {
            delete this;
            return new GCLoadFileState();
        } else if (m_pSKU->m_iFreeBytes < g_iSaveFileBytes || m_pSKU->m_iFreeFiles <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new GCMessageState(0x3C6, 0, 1, 0);
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return TNULL;
        }
    case 4:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCFinishedState(0);
        } else if (m_pSKU->m_iFileNumber >= 0) {
            delete this;
            return new GCLoadFileState();
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return new GCMessageState(0x3CB, 0, 1, 0);
        }
    }
    return this;
}

GCFindFileState::~GCFindFileState()
{
}

const TINT g_iSaveFileBytes = 0x4000;
