// Unit 0x7F03800C-0x7F038698: AGUIBackdrop.
#include <new>
#include "game/A2GUIRenderer.h"
#include "game/ALoadingScreenState.h"
#include "game/ASpriteMaterial.h"
#include "game/T2GUIPolygon.h"
#include "game/AFreeCamera.h"

// The picture's offsets (1.0 each; their use is unknown).
extern TFLOAT lbl_80195700;

extern TFLOAT lbl_80195704;

// Never set (0): with 1, LoadLibrary loads the "16" libraries.
extern TINT lbl_80195708 __asm__("lbl_80195708");

// ---- AGUIBackdrop: a picture ----

AGUIBackdrop::AGUIBackdrop() : m_uiTextureLibrary(0)
{
    TUtil::MemClear(m_aUnk50, 0x18);
}

AGUIBackdrop::~AGUIBackdrop()
{
    DestroyPictures();
}

// External, so it is written here (a static one waits for the end of the unit).
extern const TINT s_aiTUnk7F03800CColumnWidths[3] = { 256, 256, 128 };
static const TINT s_aiTUnk7F03800CRowHeights[2] = { 256, 192 };

// Fills the element with its texture "<a_szName>_1.tga" to "_6.tga", cut in
// three columns and two rows of 256 x 256 (the last column 128 wide, the
// last row 192 high) and scaled to the root element's size.
void AGUIBackdrop::SetTexture(const TCHAR *a_szName)
{
    DestroyPictures();
    LoadLibrary(a_szName);
    SetAttachment(0, 0);
    TINT iY = 0;
    TINT iTile = 0;
    TString8 strName;
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    TFLOAT fTotalHeight = 0.0f;
    TFLOAT fTotalWidth = 0.0f;
    for (TINT i = 0; i < 2; i++)
        fTotalHeight += s_aiTUnk7F03800CRowHeights[i];
    for (TINT i = 0; i < 3; i++)
        fTotalWidth += s_aiTUnk7F03800CColumnWidths[i];
    for (TINT iRow = 0; iRow < 2; iRow++) {
        TINT iHeight = TMath::Round(fHeight * (s_aiTUnk7F03800CRowHeights[iRow] / fTotalHeight));
        TINT iX = 0;
        for (TINT iColumn = 0; iColumn < 3; iColumn++) {
            TINT iWidth = TMath::Round(fWidth * (s_aiTUnk7F03800CColumnWidths[iColumn] / fTotalWidth));
            strName.Format("%s_%d.tga", a_szName, iTile + 1);
            m_apPictures[iTile] = new T2GUIPolygon();
            m_apPictures[iTile]->CreateBuffers(4);
            m_apPictures[iTile]->SetAttachment(0, 0);
            ASpriteMaterial *pMaterial =
                (ASpriteMaterial *)lbl_80196140->GetUnk00()->CreateMaterialFromName(strName.m_pBuffer);
            pMaterial->SetBlendMode(6);
            m_apPictures[iTile]->m_pMaterial = pMaterial;
            TFLOAT fV = 1.0f;
            TVector2 *pUVs = (TVector2 *)m_apPictures[iTile]->m_pFloats58;
            if (iRow > 0)
                fV = 0.75f;
            pUVs[0].Set(0.0f, 0.0f);
            pUVs[1].Set(1.0f, 0.0f);
            pUVs[2].Set(0.0f, fV);
            pUVs[3].Set(1.0f, fV);
            TINT iRight = iX + iWidth;
            TFLOAT fLeft = iX - lbl_80195700;
            TFLOAT fTop = iY - lbl_80195704;
            TFLOAT fRight = iRight;
            TINT iBottom = iY + iHeight;
            TFLOAT fBottom = iBottom;
            TVector2 *pPositions = (TVector2 *)m_apPictures[iTile]->m_pFloats54;
            pPositions[0].Set(fLeft, fTop);
            pPositions[1].Set(fRight, fTop);
            pPositions[2].Set(fLeft, fBottom);
            pPositions[3].Set(fRight, fBottom);
            AddChildTail(m_apPictures[iTile]);
            iX = iRight;
            iTile++;
        }
        iY += iHeight;
    }
}

void AGUIBackdrop::DestroyPictures()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apPictures[i] != TNULL) {
            lbl_80196140->GetUnk00()->DestroyMaterial(m_apPictures[i]->m_pMaterial);
            m_apPictures[i]->RemoveFromParent();
            delete m_apPictures[i];
            m_apPictures[i] = TNULL;
        }
    }
    if (m_uiTextureLibrary != 0) {
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_uiTextureLibrary);
        m_uiTextureLibrary = 0;
    }
}

void AGUIBackdrop::LoadLibrary(const TCHAR *a_szName)
{
    TString8 strSuffix("16");
    TString8 strName(a_szName);
    ATextureLibraryManager *pLibs = ATextureLibraryManager::ms_pSingleton;
    TCHAR szPath[0x100];
    if (lbl_80195708 == 1) {
        TINT iDot = strName.FindReverse('.', -1);
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s%s%s.ttl", strName.Mid(0, iDot).m_pBuffer,
                                      strSuffix.m_pBuffer, strName.Mid(iDot, strName.Length()).m_pBuffer);
        m_uiTextureLibrary = pLibs->LoadLibrary(szPath);
    } else {
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s.ttl", strName.m_pBuffer);
        m_uiTextureLibrary = pLibs->LoadLibrary(szPath);
    }
}
