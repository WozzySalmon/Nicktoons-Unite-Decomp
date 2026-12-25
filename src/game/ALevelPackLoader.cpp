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

ALevelPackLoader::ALevelPackLoader()
{
    m_pFile = TNULL;
    m_pLists = TNULL;
    m_iLoadAll = 1;
    m_iState = 0;
}

void ALevelPackLoader::Open(const TCHAR *a_szFileName, struct ALevelPackLists *a_pLists, TBOOL a_bLoadAll, TBOOL a_bNow)
{
    m_pLists = (ALevelPackListsView *)a_pLists;
    m_iLoadAll = a_bLoadAll;
    m_iState = 0;

    m_pFile = TFile::Create(TString8(a_szFileName), 1);

    if (m_pFile) {
        ALevelPackHeader oHeader;
        if (m_pFile->Read(&oHeader, 0x1110) != 0x1110 ||
            TStringManager::String8Compare((const TCHAR *)&oHeader, s_apszNTAHeaders[0], 8) != 0) {
            TFile::Destroy(m_pFile);
            return;
        }

        for (TUINT32 i = 0; i < oHeader.m_uiCount; i++) {
            if (oHeader.m_aEntries[i].m_iOptional != 1 || a_bLoadAll) {
                if (m_pLists) {
                    m_pLists->m_oTerrainSections.Append(&TString8(oHeader.m_aEntries[i].m_szName));
                }
            }
        }

        m_pFile->Seek(0x84D4, TSEEK_CUR);

        if (a_bNow) {
            while (Update() == TFALSE) {
            }
        }
    }
}

TBOOL ALevelPackLoader::Update()
{
    switch (m_iState) {
    case 0:
        LoadTextures();
        m_iState = 1;
        break;
    case 1:
        LoadKeyLibraries();
        m_iState = 2;
        break;
    case 2:
        m_pFile->Read(&m_uiNumModels, 4);
    case 3:
    case 4:
    case 5:
    case 6:
        LoadModelPart();
        m_iState++;
        break;
    case 7:
        LoadTerrain();
        TFile::Destroy(m_pFile);
        m_pFile = TNULL;
        m_pLists = TNULL;
        return TTRUE;
    default:
        break;
    }
    return TFALSE;
}

void ALevelPackLoader::LoadModelPart()
{
    TUINT32 uiState = (TUINT32)m_iState;
    TUINT32 uiCount = m_uiNumModels;
    TUINT32 uVar = (uiState - 2) * (uiCount / 5);
    TUINT32 uEnd = uVar + (uiCount / 5);
    if (uiState == 6) {
        uEnd = uiCount;
    }
    for (TUINT32 i = uVar; i < uEnd; i++) {
        LoadModel();
    }
}

void ALevelPackLoader::LoadModel()
{
    ALevelPackModel oEntry;
    m_pFile->Read(&oEntry, sizeof(oEntry));
    if (oEntry.m_uiPadding != 0) {
        m_pFile->Seek(oEntry.m_uiPadding, TSEEK_CUR);
    }
    if (oEntry.m_uiType == 0 || oEntry.m_uiType == 2 || (oEntry.m_uiType == 1 && m_iLoadAll == 1)) {
        TBOOL bOk = AModelManager::ms_pModelManager->LoadModel(m_pFile, TString8(oEntry.m_szName));
        if (bOk == TFALSE) {
            ALevelPackListsView *pLists = m_pLists;
            if (pLists) {
                TString8 str(oEntry.m_szName);
                pLists->m_oModels.Append(&str);
            }
        }
        else {
            m_pFile->Seek(oEntry.m_uiSize, TSEEK_CUR);
        }
    }
    else {
        m_pFile->Seek(oEntry.m_uiSize, TSEEK_CUR);
    }
}

void ALevelPackLoader::LoadTextures()
{
    TUINT32 uiCount;
    m_pFile->Read(&uiCount, 4);
    TTRB trb;
    TUINT32 i = 0;
    while (i < uiCount) {
        ALevelPackFile oEntry;
        m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiPadding != 0) {
            m_pFile->Seek(oEntry.m_uiPadding, TSEEK_CUR);
        }
        m_pFile->Tell();
        i++;
        TTRB *pTrb = new TTRB;
        pTrb->Load(m_pFile, 0);
        TModel *pModel = (TModel *)ATextureLibraryManager::ms_pSingleton->RegisterLibrary(pTrb);
        m_pLists->m_oTextureLibraries.PushValue(&pModel);
    }
}

void ALevelPackLoader::LoadKeyLibraries()
{
    TUINT32 uiCount;
    m_pFile->Read(&uiCount, 4);
    TUINT32 i = 0;
    while (i < uiCount) {
        ALevelPackFile oEntry;
        m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiPadding != 0) {
            m_pFile->Seek(oEntry.m_uiPadding, TSEEK_CUR);
        }
        TUINT32 uiPos = m_pFile->Tell() + oEntry.m_uiSize;
        AKeyFrameLibraryManager::GetSingleton()->LoadLibrary(m_pFile, oEntry.m_szName);
        if (uiPos != m_pFile->Tell()) {
            m_pFile->Seek(uiPos, TSEEK_SET);
        }
        if (m_pLists) {
            m_pLists->m_oKeyLibraries.Append(&TString8(oEntry.m_szName));
        }
        i++;
    }
}

void ALevelPackLoader::LoadTerrain()
{
    TUINT32 uiCount;
    m_pFile->Read(&uiCount, 4);
    TUINT32 i = 0;
    while (i < uiCount) {
        ALevelPackFile oEntry;
        m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiPadding != 0) {
            m_pFile->Seek(oEntry.m_uiPadding, TSEEK_CUR);
        }
        m_pFile->Tell();
        i++;
        AAnimatableObjectManager::ms_pSingleton->AddType(m_pFile, oEntry.m_szName);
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
