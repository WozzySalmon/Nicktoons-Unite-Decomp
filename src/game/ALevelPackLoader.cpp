// Unit 0x7F23FA40-0x7F2402A8: ALevelPackLoader.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/SaveLoad.h"
#include "game/ALevelPackLoader.h"
#include "game/AApplication.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ALoadingScreenState.h"

// The texture file headers OpenPack accepts (a null-ended list in .sdata).
static const TCHAR *s_apszNTAHeaders[2] = { "NTA-File", TNULL };

// --- Unk7F23FA40 ---
ALevelPackLoader::ALevelPackLoader()
{
    m_uiUnk0 = 0;
    m_uiUnk4 = 0;
    m_uiUnk8 = 1;
    m_uiUnkC = 0;
}

// --- Big save/load functions (rough) ---

void OpenPack(void *a_pThis, const TCHAR *a_szFileName, TUnk7F23FA60Unk4 *a_pUnk4, TBOOL a_bUnk, TBOOL a_bUnk2) __asm__("OpenPack__FPviii");
TBOOL UpdatePack(void *a_pThis);
void LoadPackPart(void *a_pThis);
void LoadPackEntry(void *a_pThis);
void LoadPackModels(void *a_pThis);
void LoadPackLibraries(void *a_pThis);
void LoadPackTerrain(void *a_pThis);

void OpenPack(void *a_pThis, const TCHAR *a_szFileName, TUnk7F23FA60Unk4 *a_pUnk4, TBOOL a_bUnk, TBOOL a_bUnk2)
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
            while (UpdatePack(a_pThis) == TFALSE) {
            }
        }
    }
}

TBOOL UpdatePack(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    switch (pCtx->m_iState) {
    case 0:
        LoadPackModels(a_pThis);
        pCtx->m_iState = 1;
        break;
    case 1:
        LoadPackLibraries(a_pThis);
        pCtx->m_iState = 2;
        break;
    case 2:
        pCtx->m_pFile->Read(&pCtx->m_uiCount, 4);
    case 3:
    case 4:
    case 5:
    case 6:
        LoadPackPart(a_pThis);
        pCtx->m_iState++;
        break;
    case 7:
        LoadPackTerrain(a_pThis);
        TFile::Destroy(pCtx->m_pFile);
        pCtx->m_pFile = TNULL;
        pCtx->m_pUnk4 = TNULL;
        return TTRUE;
    default:
        break;
    }
    return TFALSE;
}

void LoadPackPart(void *a_pThis)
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
        LoadPackEntry(a_pThis);
    }
}

void LoadPackEntry(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUnk7F23FEntry4C oEntry;
    pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
    if (oEntry.m_uiUnk44 != 0) {
        pCtx->m_pFile->Seek(oEntry.m_uiUnk44, TSEEK_CUR);
    }
    if (oEntry.m_uiType == 0 || oEntry.m_uiType == 2 || (oEntry.m_uiType == 1 && pCtx->m_iUnk8 == 1)) {
        TBOOL bOk = AModelManager::ms_pUnk801958A0->LoadModel(pCtx->m_pFile, TString8(oEntry.m_szName));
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

void LoadPackModels(void *a_pThis)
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
        TModel *pModel = (TModel *)ATextureLibraryManager::ms_pSingleton->RegisterLibrary(pTrb);
        pCtx->m_pUnk4->m_oUnk30.PushValue(&pModel);
    }
}

void LoadPackLibraries(void *a_pThis)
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

void LoadPackTerrain(void *a_pThis)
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
        AAnimatableObjectManager::ms_pSingleton->AddType(pCtx->m_pFile, oEntry.m_szName);
    }
}

// --- PushValue ---
// Pushes a 4-byte element: Grow(1,4), store, ++m_iNumElements.
void T2GenericDynamicVector::PushValue(void *a_pValue)
{
    Grow(1, 4);
    TUINT32 *pElement = (TUINT32 *)(m_iNumElements * 4 + (TUINT)m_poElements);
    if (pElement != TNULL) {
        *pElement = *(TUINT32 *)a_pValue;
    }
    m_iNumElements++;
}
