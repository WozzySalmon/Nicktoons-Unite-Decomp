// Unit 0x7F243BF8-0x7F2441E0: GCSaveFileState, the memory-card job that saves
// (include/game/GCCheckCardState.h).
#include <new>
#include "game/GCCheckCardState.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/AGUIMenu.h"
#include "toshi/T2Locale.h"

extern "C" {
// The memory-card library (Nintendo's SDK): read the result of the last
// call; open, create, write and close a file; read and set its status.
TINT fn_80031DF8(TINT a_iChannel);
TINT fn_80034B4C(TINT a_iChannel, TINT a_iFileNo, TUnk7F24187CFile *a_pFile);
TINT fn_80034EF8(TINT a_iChannel, const TCHAR *a_szFileName, TUINT a_uiSize, TUnk7F24187CFile *a_pFile,
                 void *a_pCallback);
TINT fn_80035764(TUnk7F24187CFile *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback);
TINT fn_80034D6C(TUnk7F24187CFile *a_pFile);
TINT fn_80035C40(TINT a_iChannel, TINT a_iFileNo, TUnk7F24187CStat *a_pStat);
TINT fn_80035D54(TINT a_iChannel, TINT a_iFileNo, TUnk7F24187CStat *a_pStat, void *a_pCallback);
}

// The memory-card library's status setters (macros in Nintendo's card.h).
#define CARD_SET_COMMENT_ADDRESS(stat, addr) ((stat)->m_uiCommentAddr = (TUINT)(addr))
#define CARD_SET_ICON_ADDRESS(stat, addr) ((stat)->m_uiIconAddr = (TUINT)(addr))
#define CARD_SET_BANNER_FORMAT(stat, f) \
    ((stat)->m_uiBannerFormat = (TUINT8)(((stat)->m_uiBannerFormat & ~3) | (f)))
#define CARD_SET_ICON_ANIM(stat, f) \
    ((stat)->m_uiBannerFormat = (TUINT8)(((stat)->m_uiBannerFormat & ~4) | (f)))
#define CARD_SET_ICON_FORMAT(stat, n, f) \
    ((stat)->m_uiIconFormat = (TUINT16)(((stat)->m_uiIconFormat & ~(3 << (2 * (n)))) | ((f) << (2 * (n)))))
#define CARD_SET_ICON_SPEED(stat, n, f) \
    ((stat)->m_uiIconSpeed = (TUINT16)(((stat)->m_uiIconSpeed & ~(3 << (2 * (n)))) | ((f) << (2 * (n)))))

// The memory card file's name (game/SaveLoadSKU.cpp).
extern const TCHAR *g_szSaveFileName __asm__("lbl_80195F24");

GCSaveFileState::GCSaveFileState(TINT a_iUnk)
{
    m_iStep = 0;
    m_iFileNo = -1;
    m_iUnk100 = a_iUnk;
    m_fTime = 0.0f;
    if (m_pSKU->m_iUnk98 >= 0 && a_iUnk)
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x3DA), 0.0f);
    else
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x3C8), 0.0f);
}

void GCSaveFileState::Cancel()
{
    switch (m_iStep) {
    case 2:
    case 3:
    case 5:
        while (m_iStep != 7)
            RunStep(0.0f);
        break;
    }
}

GCSaveLoadState *GCSaveFileState::RunStep(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::RunStep(a_fDeltaTime);

    m_fTime += a_fDeltaTime;
    switch (m_iStep) {
    case 0:
        if (m_pSKU->m_iUnk98 >= 0)
            SetStep(1);
        else
            SetStep(2);
        break;
    case 2:
        m_pSKU->m_iUnmountResult = fn_80031DF8(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (m_pSKU->m_iUnmountResult == 0)
            SetStep(3);
        else
            SetStep(6);
        break;
    case 3:
        m_pSKU->m_iUnmountResult = fn_80031DF8(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (m_pSKU->m_iUnmountResult == 0) {
            SetStep(4);
        } else {
            fn_80034D6C(&m_oFile);
            SetStep(6);
        }
        break;
    case 5:
        m_pSKU->m_iUnmountResult = fn_80031DF8(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (IsResetPressed())
            m_iStep = 7;
        else
            SetStep(6);
        break;
    case 6:
        switch (m_pSKU->m_iUnmountResult) {
        case -5:
            m_pSKU->m_iResult = -1;
            delete this;
            return new GCMessageState(0x3DE, 0, 0, 0);
        case 0:
            m_pSKU->m_iResult = 1;
            delete this;
            return new GCSaveFinishedState(1, m_iUnk100);
        default:
            m_pSKU->m_iResult = -6;
            delete this;
            return new GCSaveFinishedState(0, 1);
        }
    }
    return this;
}

void GCSaveFileState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case 1:
        m_pSKU->m_iUnmountResult = fn_80034B4C(0, m_pSKU->m_iUnk98, &m_oFile);
        if (m_pSKU->m_iUnmountResult == 0)
            SetStep(3);
        else
            SetStep(6);
        break;
    case 2:
        m_pSKU->m_iUnmountResult =
            fn_80034EF8(0, g_szSaveFileName, m_pSKU->m_pSaveData->m_uiAllocSize, &m_oFile, TNULL);
        break;
    case 3:
        m_iFileNo = m_oFile.m_iFileNo;
        m_pSKU->m_iUnmountResult = fn_80035764(&m_oFile, m_pSKU->m_pSaveData->m_pData,
                                               m_pSKU->m_pSaveData->m_uiAllocSize, 0, TNULL);
        break;
    case 4:
        m_pSKU->m_iUnmountResult = fn_80034D6C(&m_oFile);
        if (m_pSKU->m_iUnmountResult == 0)
            SetStep(5);
        else
            SetStep(6);
        break;
    case 5:
        m_pSKU->m_iUnmountResult = fn_80035C40(0, m_iFileNo, &m_oStat);
        if (m_pSKU->m_iUnmountResult == 0) {
            // No comment, the icon at 0x40, an RGB5A3 banner and a looping
            // animation of one RGB5A3 icon frame shown slowly.
            CARD_SET_COMMENT_ADDRESS(&m_oStat, 0);
            CARD_SET_ICON_ADDRESS(&m_oStat, 0x40);
            CARD_SET_BANNER_FORMAT(&m_oStat, 2);
            CARD_SET_ICON_ANIM(&m_oStat, 0);
            CARD_SET_ICON_FORMAT(&m_oStat, 0, 2);
            CARD_SET_ICON_SPEED(&m_oStat, 0, 3);
            CARD_SET_ICON_SPEED(&m_oStat, 1, 0);
            m_pSKU->m_iUnmountResult = fn_80035D54(0, m_iFileNo, &m_oStat, TNULL);
        } else {
            SetStep(6);
        }
        break;
    case 6:
        if (m_fTime < 5.0f)
            m_pSKU->SetTextTime(5.0f - m_fTime);
        else
            m_pSKU->SetTextVisible(TFALSE);
        break;
    }
}

GCSaveFileState::~GCSaveFileState()
{
}
