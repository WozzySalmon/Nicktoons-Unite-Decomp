// Unit 0x7F036A68-0x7F037D6C (was game/Unk7F036A68.cpp): AGUITextureFactory
// (include/game/AGUITextureFactory.h). The texture list and the Texture class
// are OpenJPOG's PGUITRTextureFactory; LoadTTexture reads a PNM header.
// The error message and the two HAL names after "bad_alloc" come from
// toshi/TTextureFactory.h, which the original file included.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TFile.h"

extern const TUINT8 lbl_800B6591[] __asm__("lbl_800B6591");

TINT Unk80009374(const TCHAR *a_szString) __asm__("fn_80009374");

TDEFINE_CLASS(AGUITextureFactory, TGUITextureFactory, 0x10000, 4);

AGUITextureFactory::Texture::Texture(const TPString8 &a_rName, AGUITextureFactory *a_pFactory, TBOOL a_bValidate)
    : m_sName(a_rName), m_pFactory(a_pFactory), m_iHeight(-1), m_pUnk1C(TNULL), m_pMaterial(TNULL), m_pTextureResource(TNULL), m_iWidth(-1)
{
    if (a_bValidate)
        Validate();
}

AGUITextureFactory::Texture::~Texture()
{
    Invalidate(TFALSE);
}

void AGUITextureFactory::Texture::Validate()
{
    TBOOL bEmpty = m_sName.GetPtr() ? (m_sName.GetString8().Length() == 0) : TTRUE;
    if (bEmpty)
        return;

    ASpriteMaterial *pMaterial = m_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
        m_pMaterial = TNULL;
    }

    m_pMaterial = TUnk801957D0::ms_pSingleton->Unk12(0);
    m_pMaterial->Create();
    m_pMaterial->SetBlendMode(1);

    TUnk7F05A510 *pFound = TUnk7F05A498::ms_pSingleton->Unk7F05A510(m_sName.GetString8().m_pBuffer);
    if (!pFound)
        return;
    ASpriteTexture *pTex = pFound->m_pTexture;
    if (!pTex)
        return;

    m_pTextureResource = pTex;
    m_pMaterial->m_pTextures[0] = (TTexture *)pTex;
    m_pMaterial->m_iNumTex = 1;
    m_iWidth = ((ASpriteTexture *)m_pMaterial->m_pTextures[0])->m_iWidth;
    m_iHeight = ((ASpriteTexture *)m_pMaterial->m_pTextures[0])->m_iHeight;
}

void AGUITextureFactory::Texture::Invalidate(TBOOL a_bMode)
{
    if (a_bMode == TTRUE) {
        TBOOL bEmpty = m_sName.GetPtr() ? (m_sName.GetString8().Length() == 0) : TTRUE;
        if (bEmpty == TTRUE)
            return;
    }

    ASpriteMaterial *pMaterial = m_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
        m_pMaterial = TNULL;
    }

    TBOOL bEmpty = m_sName.GetPtr() ? (m_sName.GetString8().Length() == 0) : TTRUE;
    if (bEmpty == TTRUE && m_pTextureResource != TNULL)
        m_pTextureResource = TNULL;
}

const TPString8 &AGUITextureFactory::Texture::GetName() const
{
    return m_sName;
}

TBOOL AGUITextureFactory::Texture::GetFlag(TextureFlag a_eFlag) const
{
    return (m_eFlags & a_eFlag) != 0;
}

void AGUITextureFactory::Texture::SetFlag(TextureFlag a_eFlag, TBOOL a_bValue)
{
    if (a_bValue == TTRUE)
        m_eFlags |= a_eFlag;
    else
        m_eFlags &= a_eFlag;
}

static TINT Unk7F0379D8(AGUITextureFactory *, const TUINT8 *, TINT, TINT &, TINT &);

// The original gives each of Unk7F0379D8's four calls its own stack slot
// for fValue (0x14..0x20); here they share one, as in Unk7F21C73C's
// fn_7F21EAB0. Tried: a union, a float array, a pointer or reference to it,
// a float parameter (by value and by const reference), a template, four
// function-scope locals: all share the slot.
static inline TINT GetPowerOfTwo(TINT a_iValue)
{
    TFLOAT fValue = (TFLOAT)((a_iValue << 1) - 1);
    return 1 << ((*(TINT *)&fValue >> 23) - 127);
}

AGUITextureFactory::AGUITextureFactory()
    : m_oTextures(10, 0), m_oUnk14((T2Allocator *)TNULL)
{}

AGUITextureFactory::~AGUITextureFactory()
{
    TINT i;
    TArray<Texture *> *pList = &m_oTextures;
    TINT n = pList->m_iNumElements;
    for (i = 0; i < n; i++) {
        if (m_oTextures[i])
            delete m_oTextures[i];
    }
    m_oTextures.FreeData();
}

void AGUITextureFactory::Create(void *a_pDisplayContext)
{
    m_pDisplayContext = a_pDisplayContext;
    m_oTextures.SetNumElements(200);
    m_oTextures.Clear();
}

void AGUITextureFactory::Unk7F037080()
{
    TArray<Texture *>::Iterator it = m_oTextures.Begin();
    TArray<Texture *>::Iterator end = m_oTextures.End();
    for (; it.Index() != end.Index(); ++it) {
        Texture **pp = &*it;
        if (*pp)
            (*pp)->Invalidate(TTRUE);
    }
}

void AGUITextureFactory::Unk7F037188()
{
    TArray<Texture *>::Iterator it = m_oTextures.Begin();
    TArray<Texture *>::Iterator end = m_oTextures.End();
    for (; it.Index() != end.Index(); ++it) {
        if (*it)
            (*it)->Validate();
    }
}

TINT16 AGUITextureFactory::ReserveTextureID(const TPString8 &a_rcName)
{
    TINT16 i = FindTextureID(a_rcName);
    if (i == -1) {
        i = AllocatedTextureID();
        Texture **pp = m_oTextures.m_pData + i;
        *pp = new Texture(a_rcName, this, TFALSE);
    }
    return i;
}

TINT16 AGUITextureFactory::GetTextureID(const TPString8 &a_rcName)
{
    TINT16 i = FindTextureID(a_rcName);
    if (i == -1) {
        i = AllocatedTextureID();
        Texture **pp = m_oTextures.m_pData + i;
        *pp = new Texture(a_rcName, this, TFALSE);
    }
    return i;
}

TINT16 AGUITextureFactory::FindTextureID(const TPString8 &a_rcName)
{
    TArray<Texture *>::Iterator it = m_oTextures.Begin();
    TArray<Texture *>::Iterator end = m_oTextures.End();
    for (; it.Index() != end.Index(); ++it) {
        Texture *pTexture = *it;
        if (pTexture && pTexture->GetName().GetPtr() == a_rcName.GetPtr())
            return it.m_iIndex;
    }
    return -1;
}

const TPString8 &AGUITextureFactory::GetTextureName(TINT16 a_iID) const
{
    Texture **pp = m_oTextures.m_pData + a_iID;
    return (*pp)->GetName();
}

TINT16 AGUITextureFactory::GetTextureWidth(TINT16 a_iID) const
{
    Texture **pp = m_oTextures.m_pData + a_iID;
    return (TINT16)(*pp)->m_iWidth;
}

TINT16 AGUITextureFactory::GetTextureHeight(TINT16 a_iID) const
{
    Texture **pp = m_oTextures.m_pData + a_iID;
    return (TINT16)(*pp)->m_iHeight;
}

TBOOL AGUITextureFactory::GetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag) const
{
    Texture **pp = m_oTextures.m_pData + a_iID;
    return (*pp)->GetFlag(a_eFlag);
}

void AGUITextureFactory::SetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag, TBOOL a_bValue)
{
    Texture **pp = m_oTextures.m_pData + a_iID;
    (*pp)->SetFlag(a_eFlag, a_bValue);
}

TBOOL AGUITextureFactory::IsTextureIDValid(TINT16 a_iID) const
{
    TBOOL result = TFALSE;
    if (a_iID >= 0) {
        const TArray<Texture *> *pList = &m_oTextures;
        if (a_iID < pList->m_iNumElements) {
            Texture **pp = pList->m_pData + a_iID;
            if (*pp)
                result = TTRUE;
        }
    }
    return result;
}

TINT16 AGUITextureFactory::GetFirstTextureID() const
{
    return 0;
}

TINT16 AGUITextureFactory::GetNextTextureID(TINT16 a_iID) const
{
    if (a_iID < m_oTextures.m_iNumElements - 1)
        return a_iID + 1;
    return -1;
}

AGUITextureFactory::Texture *AGUITextureFactory::GetTexture(TINT16 a_iID) const
{
    Texture **pp = m_oTextures.m_pData + a_iID;
    return *pp;
}

TINT16 AGUITextureFactory::AllocatedTextureID()
{
    for (TINT i = 0; i < m_oTextures.Size(); i++) {
        if (m_oTextures[i] == TNULL)
            return i;
    }
    m_oTextures.GrowBy(1);
    TArray<Texture *> *pArray = &m_oTextures;
    TINT iNewSize = pArray->Size() + 1;
    pArray->SetNumElements(iNewSize);
    return (TINT16)(iNewSize - 1);
}

TINT AGUITextureFactory::LoadTTexture(const TPString8 &a_rcName, TINT &a_rWidth, TINT &a_rHeight)
{
    TString8 sPath((T2Allocator *)TNULL);
    sPath = m_oUnk14 + "/";
    sPath = sPath + a_rcName;

    TFile *pFile = TFile::Create(sPath, TFILEMODE_READ);
    TINT result;
    if (pFile) {
        TUINT size = pFile->GetSize();
        TUINT8 *pData = new TUINT8[size];
        pFile->Read(pData, size);
        TFile::Destroy(pFile);
        result = Unk7F0379D8(this, pData, size, a_rWidth, a_rHeight);
        if (pData)
            delete[] pData;
        return result;
    }
    return TUnk80196130::ms_pSingleton->m_iUnk8;
}

const TCHAR *Unk7F03795C(const TCHAR *a_szString, TINT *a_pOut)
{
    TCHAR a_szNumber[10];
    TINT i = 0;
    TCHAR zero = 0;
    const TUINT8 *const pTable = lbl_800B6591;
    for (; i <= 9; i++) {
        a_szNumber[i] = *a_szString++;
        if (pTable[(TINT8)a_szNumber[i]] & 8) {
            a_szNumber[i] = zero;
            *a_pOut = Unk80009374(a_szNumber);
            break;
        }
    }
    return a_szString;
}

static TINT Unk7F0379D8(AGUITextureFactory *a_pFactory, const TUINT8 *a_pData, TINT a_iSize, TINT &a_rWidth, TINT &a_rHeight)
{
    const TCHAR *pStart = (const TCHAR *)a_pData;
    if (a_iSize <= 1 || a_pData[0] != 0x50)
        return 0;

    TINT nComponents;
    TBOOL bCheck;
    if (a_pData[1] == 0x35) {
        nComponents = 1;
        bCheck = TTRUE;
    } else if (a_pData[1] == 0x36) {
        nComponents = 3;
        bCheck = TFALSE;
    } else if (a_pData[1] == 0x37) {
        nComponents = 4;
        bCheck = TTRUE;
    } else {
        return 0;
    }

    a_pData += 2;
    const TCHAR *p = (const TCHAR *)a_pData;
    do {
        while (*p++ != 0x0A) {}
    } while (*p == 0x23);

    TINT width, height, maxValue;
    p = Unk7F03795C(p, &width);
    p = Unk7F03795C(p, &height);
    p = Unk7F03795C(p, &maxValue);

    if (width <= 0 || height <= 0)
        return 0;

    if (GetPowerOfTwo(width) != width)
        return 0;
    if (GetPowerOfTwo(height) != height)
        return 0;
    if (width > 20000 || height > 20000)
        return 0;

    TINT iPitch = width * nComponents;
    if (width * height * nComponents > a_iSize - (p - pStart))
        return 0;

    if (bCheck == TTRUE)
        a_pFactory->Unk7F037C1C((const TUINT8 *)p, width, height, iPitch, nComponents);

    a_rWidth = GetPowerOfTwo(width);
    a_rHeight = GetPowerOfTwo(height);
    return 0;
}

TBOOL AGUITextureFactory::Unk7F037C1C(const TUINT8 *a_pData, TINT a_iUnk, TINT a_iRows, TINT a_iColumns, TINT a_iStride)
{
    const TUINT8 *p = a_pData + (a_iStride - 1);
    TINT n = 0;
    for (TINT row = 0; row < a_iRows; row++) {
        n = 0;
        if (n < a_iColumns) do {
            TUINT8 c = *p;
            if (c != 0 && c != 0xFF)
                return TFALSE;
            n += a_iStride;
            p += a_iStride;
        } while (n < a_iColumns);
    }
    return TTRUE;
}
