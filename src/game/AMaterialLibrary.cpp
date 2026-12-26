// Unit 0x7F060D94-0x7F06139C.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "game/AMaterialLibraryManagerList.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TTextureResourceHAL.h"
#include "dolphin/gxenum.h"

// The "TTL" symbol of a graphics file: how many textures, then their 0x34-byte
// descriptions (the name is at 4).
struct ATextureDescription {
    TINT m_iFormat;          // 0x0
    const TCHAR *m_szName;   // 0x4
    TUINT8 m_aUnk08[0x2C];
};

struct ATextureDescriptionList {
    TINT m_iNum;                       // 0x0
    ATextureDescription *m_pItems; // 0x4
};

ATexture::ATexture()
{
    m_iUnk00 = 0;
    m_pTexture = TNULL;
}

ATexture::~ATexture()
{
}

// A texture library's formats. The names are the developers' own, from a debug text
// in Volcano Island (same engine), where the numbers and their order are the same.
enum {
    FORMAT_INTENSITY4 = 0x301,
    FORMAT_INTENSITY4A,
    FORMAT_INTENSITY8,
    FORMAT_INTENSITY8A,
    FORMAT_RGB565,
    FORMAT_RGB5A3,
    FORMAT_RGBA8,
    FORMAT_CMPR,
    FORMAT_Z8,
    FORMAT_Z16,
    FORMAT_Z24X8,
    FORMAT_INDEX4,
    FORMAT_INDEX4A,
    FORMAT_INDEX8,
    FORMAT_INDEX8A,
    FORMAT_INDEX8DUAL,
};

TBOOL ATexture::Init(void *a_pDescription)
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
    TUINT uiFormat = GX_TF_RGBA8;
    TUINT uiType = GX_TL_RGB565;
    TTextureFactoryHAL *pFactory = static_cast<TRenderGCInterface *>(TRenderInterface::ms_pSingleton)->m_p6B4;
    switch (pDesc->m_uiFormat) {
    case FORMAT_INTENSITY4: uiFormat = GX_TF_I4; break;
    case FORMAT_INTENSITY4A: uiFormat = GX_TF_IA4; break;
    case FORMAT_INTENSITY8: uiFormat = GX_TF_I8; break;
    case FORMAT_INTENSITY8A: uiFormat = GX_TF_IA8; break;
    case FORMAT_RGB565: uiFormat = GX_TF_RGB565; break;
    case FORMAT_RGB5A3: uiFormat = GX_TF_RGB5A3; break;
    case FORMAT_RGBA8: break;
    case FORMAT_CMPR: uiFormat = GX_TF_CMPR; break;
    case FORMAT_Z8: uiFormat = GX_TF_Z8; break;
    case FORMAT_Z16: uiFormat = GX_TF_Z16; break;
    case FORMAT_Z24X8: uiFormat = GX_TF_Z24X8; break;
    case FORMAT_INDEX4: uiFormat = GX_TF_C4; break;
    case FORMAT_INDEX4A: uiFormat = GX_TF_C4; uiType = GX_TL_RGB5A3; break;
    case FORMAT_INDEX8: uiFormat = GX_TF_C8; break;
    case FORMAT_INDEX8A: uiFormat = GX_TF_C8; uiType = GX_TL_RGB5A3; break;
    case FORMAT_INDEX8DUAL: iFlags = 0x10; uiFormat = GX_TF_C8; uiType = GX_TL_IA8; break;
    }
    m_pTexture = pFactory->CreateTexture(uiFormat, uiType, pDesc->m_uiWidth, pDesc->m_uiHeight, iFlags | 4, 0, pDesc->m_pData, pDesc->m_pUnk1C, pDesc->m_pUnk20);
    return TTRUE;
}

void ATexture::Destroy()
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
        m_oTextures.m_pData[i].m_oTexture.Destroy();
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
    ATextureDescriptionList *pTextures = static_cast<ATextureDescriptionList *>(a_pTextures);
    TINT iCount = 0;
    Clear();
    AMaterialLibraryTextures *pArray;
    if (AMaterialLibraryManagerList::ms_iTextureNameCheck == 1) {
        TINT i = 0;
        AMaterialLibraryManagerList *pLoader = AMaterialLibraryManagerList::ms_pSingleton;
        pArray = &m_oTextures;
        for (; i < pTextures->m_iNum; i++) {
            ATextureDescription *pDesc = &pTextures->m_pItems[i];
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
        ATextureDescription *pDesc = &pTextures->m_pItems[j];
        if (AMaterialLibraryManagerList::ms_iTextureNameCheck == 0 || AMaterialLibraryManagerList::ms_pSingleton->FindTexture(pDesc->m_szName, TNULL, TNULL) == TNULL) {
            AMaterialLibraryTexture *pTexture = &m_oTextures.m_pData[++iTexture];
            pTexture->m_oName = pDesc->m_szName;
            pTexture->m_oTexture.Init(pDesc);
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
