// Unit 0x7F23FA40-0x7F2402A8: TUnk7F23FA40.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/SaveLoad.h"
#include "game/TUnk7F23FA40.h"
#include "game/AApplication.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ALoadingScreenState.h"

// The texture file headers Unk7F23FA60 accepts (a null-ended list in .sdata).
static const TCHAR *s_apszNTAHeaders[2] = { "NTA-File", TNULL };

// --- Unk7F23FA40 ---
TUnk7F23FA40::TUnk7F23FA40()
{
    m_uiUnk0 = 0;
    m_uiUnk4 = 0;
    m_uiUnk8 = 1;
    m_uiUnkC = 0;
}

// --- Big save/load functions (rough) ---

void Unk7F23FA60(void *a_pThis, const TCHAR *a_szFileName, TUnk7F23FA60Unk4 *a_pUnk4, TBOOL a_bUnk, TBOOL a_bUnk2) __asm__("Unk7F23FA60__FPviii");
TBOOL Unk7F23FBF0(void *a_pThis);
void Unk7F23FCDC(void *a_pThis);
void Unk7F23FD54(void *a_pThis);
void Unk7F23FEC0(void *a_pThis);
void Unk7F23FFEC(void *a_pThis);
void Unk7F240164(void *a_pThis);

void Unk7F23FA60(void *a_pThis, const TCHAR *a_szFileName, TUnk7F23FA60Unk4 *a_pUnk4, TBOOL a_bUnk, TBOOL a_bUnk2)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    pCtx->m_pUnk4 = a_pUnk4;
    pCtx->m_iUnk8 = a_bUnk;
    pCtx->m_iState = 0;

    pCtx->m_pFile = TFile::Create(TString8(a_szFileName), 1);

    if (pCtx->m_pFile) {
        TUnk7F23FA60Header oHeader;
        if (pCtx->m_pFile->Read(&oHeader, 0x1110) != 0x1110 ||
            TStringManager::String8Compare((const TCHAR *)&oHeader, s_apszNTAHeaders[0], 8) != 0) {
            TFile::Destroy(pCtx->m_pFile);
            return;
        }

        for (TUINT32 i = 0; i < oHeader.m_uiCount; i++) {
            if (oHeader.m_aEntries[i].m_iFlag != 1 || a_bUnk) {
                if (pCtx->m_pUnk4) {
                    pCtx->m_pUnk4->m_oUnk48.Unk7F014708(&TString8(oHeader.m_aEntries[i].m_szName));
                }
            }
        }

        pCtx->m_pFile->Seek(0x84D4, TSEEK_CUR);

        if (a_bUnk2) {
            while (Unk7F23FBF0(a_pThis) == TFALSE) {
            }
        }
    }
}

TBOOL Unk7F23FBF0(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    switch (pCtx->m_iState) {
    case 0:
        Unk7F23FEC0(a_pThis);
        pCtx->m_iState = 1;
        break;
    case 1:
        Unk7F23FFEC(a_pThis);
        pCtx->m_iState = 2;
        break;
    case 2:
        pCtx->m_pFile->Read(&pCtx->m_uiCount, 4);
    case 3:
    case 4:
    case 5:
    case 6:
        Unk7F23FCDC(a_pThis);
        pCtx->m_iState++;
        break;
    case 7:
        Unk7F240164(a_pThis);
        TFile::Destroy(pCtx->m_pFile);
        pCtx->m_pFile = TNULL;
        pCtx->m_pUnk4 = TNULL;
        return TTRUE;
    default:
        break;
    }
    return TFALSE;
}

void Unk7F23FCDC(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiState = (TUINT32)pCtx->m_iState;
    TUINT32 uiCount = pCtx->m_uiCount;
    TUINT32 uVar = (uiState - 2) * (uiCount / 5);
    TUINT32 uEnd = uVar + (uiCount / 5);
    if (uiState == 6) {
        uEnd = uiCount;
    }
    for (TUINT32 i = uVar; i < uEnd; i++) {
        Unk7F23FD54(a_pThis);
    }
}

void Unk7F23FD54(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUnk7F23FEntry4C oEntry;
    pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
    if (oEntry.m_uiUnk44 != 0) {
        pCtx->m_pFile->Seek(oEntry.m_uiUnk44, TSEEK_CUR);
    }
    if (oEntry.m_uiType == 0 || oEntry.m_uiType == 2 || (oEntry.m_uiType == 1 && pCtx->m_iUnk8 == 1)) {
        TBOOL bOk = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F710(pCtx->m_pFile, TString8(oEntry.m_szName));
        if (bOk == TFALSE) {
            TUnk7F23FA60Unk4 *pUnk4 = pCtx->m_pUnk4;
            if (pUnk4) {
                TString8 str(oEntry.m_szName);
                pUnk4->m_oUnk0.Unk7F014708(&str);
            }
        }
        else {
            pCtx->m_pFile->Seek(oEntry.m_uiUnk0, TSEEK_CUR);
        }
    }
    else {
        pCtx->m_pFile->Seek(oEntry.m_uiUnk0, TSEEK_CUR);
    }
}

void Unk7F23FEC0(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiCount;
    pCtx->m_pFile->Read(&uiCount, 4);
    TTRB trb;
    TUINT32 i = 0;
    while (i < uiCount) {
        TUnk7F23FEntry48 oEntry;
        pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiUnk44 != 0) {
            pCtx->m_pFile->Seek(oEntry.m_uiUnk44, TSEEK_CUR);
        }
        pCtx->m_pFile->Tell();
        i++;
        TTRB *pTrb = new TTRB;
        pTrb->Load(pCtx->m_pFile, 0);
        TModel *pModel = (TModel *)TUnk7F05A498::ms_pSingleton->RegisterLibrary(pTrb);
        pCtx->m_pUnk4->m_oUnk30.Unk7F240244(&pModel);
    }
}

void Unk7F23FFEC(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiCount;
    pCtx->m_pFile->Read(&uiCount, 4);
    TUINT32 i = 0;
    while (i < uiCount) {
        TUnk7F23FEntry48 oEntry;
        pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiUnk44 != 0) {
            pCtx->m_pFile->Seek(oEntry.m_uiUnk44, TSEEK_CUR);
        }
        TUINT32 uiPos = pCtx->m_pFile->Tell() + oEntry.m_uiUnk0;
        AKeyFrameLibraryManager::GetSingleton()->LoadLibrary(pCtx->m_pFile, oEntry.m_szName);
        if (uiPos != pCtx->m_pFile->Tell()) {
            pCtx->m_pFile->Seek(uiPos, TSEEK_SET);
        }
        if (pCtx->m_pUnk4) {
            pCtx->m_pUnk4->m_oUnk18.Unk7F014708(&TString8(oEntry.m_szName));
        }
        i++;
    }
}

void Unk7F240164(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiCount;
    pCtx->m_pFile->Read(&uiCount, 4);
    TUINT32 i = 0;
    while (i < uiCount) {
        TUnk7F23FEntry48 oEntry;
        pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiUnk44 != 0) {
            pCtx->m_pFile->Seek(oEntry.m_uiUnk44, TSEEK_CUR);
        }
        pCtx->m_pFile->Tell();
        i++;
        TUnk7F02132C::ms_pSingleton->Unk7F0219C4(pCtx->m_pFile, oEntry.m_szName);
    }
}

// --- Unk7F240244 ---
// Pushes a 4-byte element: Grow(1,4), store, ++m_iNumElements.
void T2GenericDynamicVector::Unk7F240244(void *a_pValue)
{
    Grow(1, 4);
    TUINT32 *pElement = (TUINT32 *)(m_iNumElements * 4 + (TUINT)m_poElements);
    if (pElement != TNULL) {
        *pElement = *(TUINT32 *)a_pValue;
    }
    m_iNumElements++;
}
