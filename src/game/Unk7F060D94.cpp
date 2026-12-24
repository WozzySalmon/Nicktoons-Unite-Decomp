// Unit 0x7F060D94-0x7F06139C.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "game/AMaterialLibraryManagerList.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TTextureResourceHAL.h"

// The "TTL" symbol of a graphics file: how many textures, then their 0x34-byte
// descriptions (the name is at 4).
struct TUnk7F061178Description {
    TINT m_iFormat;          // 0x0
    const TCHAR *m_szName;   // 0x4
    TUINT8 m_aUnk08[0x2C];
};

struct TUnk7F061178Textures {
    TINT m_iNum;                       // 0x0
    TUnk7F061178Description *m_pItems; // 0x4
};

TUnk7F060D94::TUnk7F060D94()
{
    m_iUnk00 = 0;
    m_pTexture = TNULL;
}

TUnk7F060D94::~TUnk7F060D94()
{
}

TBOOL TUnk7F060D94::Init(void *a_pDescription)
{
    struct TDescription {
        TUINT m_uiFormat;    // 0x0
        TINT m_iUnk04;
        TUINT m_uiWidth;    // 0x8
        TUINT m_uiHeight;   // 0xC
        TINT m_iUnk10;
        void *m_pData;      // 0x14
        TINT m_iUnk18;
        void *m_pUnk1C;     // 0x1C
        void *m_pUnk20;     // 0x20
    };
    TDescription *pDesc = static_cast<TDescription *>(a_pDescription);
    Destroy();
    TINT iFlags = 0;
    TUINT uiFormat = 6;
    TUINT uiType = 1;
    TTextureFactoryHAL *pFactory = static_cast<TRenderGCInterface *>(TRenderInterface::ms_pSingleton)->m_p6B4;
    switch (pDesc->m_uiFormat) {
    case 0x301: uiFormat = 0; break;
    case 0x302: uiFormat = 2; break;
    case 0x303: uiFormat = 1; break;
    case 0x304: uiFormat = 3; break;
    case 0x305: uiFormat = 4; break;
    case 0x306: uiFormat = 5; break;
    case 0x307: break;
    case 0x308: uiFormat = 0xE; break;
    case 0x309: uiFormat = 0x11; break;
    case 0x30A: uiFormat = 0x13; break;
    case 0x30B: uiFormat = 0x16; break;
    case 0x30C: uiFormat = 8; break;
    case 0x30D: uiFormat = 8; uiType = 2; break;
    case 0x30E: uiFormat = 9; break;
    case 0x30F: uiFormat = 9; uiType = 2; break;
    case 0x310: iFlags = 0x10; uiFormat = 9; uiType = 0; break;
    }
    m_pTexture = pFactory->CreateTexture(uiFormat, uiType, pDesc->m_uiWidth, pDesc->m_uiHeight, iFlags | 4, 0, pDesc->m_pData, pDesc->m_pUnk1C, pDesc->m_pUnk20);
    return TTRUE;
}

void TUnk7F060D94::Destroy()
{
    if (m_pTexture != TNULL) {
        m_pTexture->DestroySelf();
        m_pTexture = TNULL;
    }
}

AMaterialLibrary::AMaterialLibrary()
    : m_oName(), m_pBlock(TNULL)
{
}

AMaterialLibrary::~AMaterialLibrary()
{
}

void AMaterialLibrary::Clear()
{
    for (TINT i = 0; i < m_oTextures.Size(); i++) {
        m_oTextures.m_pData[i].m_oUnk00.Destroy();
        m_oTextures.m_pData[i].m_oName = "";
    }
    m_oTextures.m_pData = TNULL;
    m_oTextures.m_iCount = 0;
    delete[] m_pBlock;
}

TBOOL AMaterialLibrary::Load(TTRB *a_pTRB)
{
    CreateTextures(a_pTRB->GetSymbolAddress("TTL"));
    return TTRUE;
}

TBOOL AMaterialLibrary::CreateTextures(void *a_pTextures)
{
    TUnk7F061178Textures *pTextures = static_cast<TUnk7F061178Textures *>(a_pTextures);
    TINT iCount = 0;
    Clear();
    AMaterialLibraryTextures *pArray;
    if (AMaterialLibraryManagerList::ms_iUnk801958BC == 1) {
        TINT i = 0;
        AMaterialLibraryManagerList *pLoader = AMaterialLibraryManagerList::ms_pSingleton;
        pArray = &m_oTextures;
        for (; i < pTextures->m_iNum; i++) {
            TUnk7F061178Description *pDesc = &pTextures->m_pItems[i];
            if (pLoader->FindTexture(pDesc->m_szName, TNULL, TNULL) == TNULL)
                iCount++;
        }
    } else {
        iCount = pTextures->m_iNum;
        pArray = &m_oTextures;
    }
    AMaterialLibraryTexture *pBlock = new AMaterialLibraryTexture[iCount];
    m_pBlock = pBlock;
    m_oTextures.m_pData = pBlock;
    pArray->m_iCount = iCount;
    TINT iTexture = -1;
    for (TINT j = 0; j < pTextures->m_iNum; j++) {
        TUnk7F061178Description *pDesc = &pTextures->m_pItems[j];
        if (AMaterialLibraryManagerList::ms_iUnk801958BC == 0 || AMaterialLibraryManagerList::ms_pSingleton->FindTexture(pDesc->m_szName, TNULL, TNULL) == TNULL) {
            AMaterialLibraryTexture *pTexture = &m_oTextures.m_pData[++iTexture];
            pTexture->m_oName = pDesc->m_szName;
            pTexture->m_oUnk00.Init(pDesc);
        }
    }
    return TTRUE;
}

AMaterialLibraryTexture *AMaterialLibrary::GetTextureAt(TINT a_iIndex)
{
    return m_oTextures.m_pData + a_iIndex;
}

TINT AMaterialLibrary::FindTextureIndex(const TCHAR *a_szName)
{
    TINT i = 0;
    if (i < m_oTextures.Size()) {
        TINT iOffset = 0;
        do {
            const TCHAR *szName = *reinterpret_cast<TString8 *>(reinterpret_cast<TUINT8 *>(m_oTextures.m_pData) + iOffset + 8);
            if (TStringManager::String8CompareNoCase(szName, a_szName, -1) == 0)
                return i;
            i++;
            iOffset += 0x14;
        } while (i < m_oTextures.Size());
    }
    return -1;
}
