// Unit 0x7F03800C-0x7F038698: TUnk7F03800C.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195710.h"
#include "game/ARandom.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk7F038FFC.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TUtil.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk8019570C.h"
#include "game/ASoundBank.h"
#include "game/TUnk7F037D6C.h"
#include "game/TUnk7F038C88.h"
#include "game/TUnk7F038DD8.h"
#include "game/T2GUIFont.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMaterial.h"
#include "game/ASpriteMaterial.h"
#include "game/TUnk7F2AE338.h"
#include "game/ASpriteShader.h"
#include "game/AGUIDisplayContext.h"
#include "game/TUnk7F20EFA4.h"
#include "game/AFreeCamera.h"
#include "game/AGUITextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TTRB.h"
#include "toshi/PBProperties.h"
#include "toshi/TFile.h"
#include "game/TUnk80195718.h"
#include "game/Unk7F28E5DC.h"
#include "game/TUnk7F2AE5C0.h"

// The picture's offsets (1.0 each; their use is unknown).
extern TFLOAT lbl_80195700;

extern TFLOAT lbl_80195704;

// Never set (0): with 1, Unk7F038550 loads the "16" libraries.
extern TINT lbl_80195708 __asm__("lbl_80195708");

// ---- TUnk7F03800C: a picture ----

TUnk7F03800C::TUnk7F03800C() : m_uiUnk4C(0)
{
    TUtil::MemClear(m_aUnk50, 0x18);
}

TUnk7F03800C::~TUnk7F03800C()
{
    Unk7F038488();
}

// Fills the element with its texture "<a_szName>_1.tga" to "_6.tga", cut in
// three columns and two rows of 256 x 256 (the last column 128 wide, the
// last row 192 high) and scaled to the root element's size.
void TUnk7F03800C::SetTexture(const TCHAR *a_szName)
{
    static const TINT s_aiColumnWidths[3] = { 256, 256, 128 };
    static const TINT s_aiRowHeights[2] = { 256, 192 };

    Unk7F038488();
    Unk7F038550(a_szName);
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
        fTotalHeight += s_aiRowHeights[i];
    for (TINT i = 0; i < 3; i++)
        fTotalWidth += s_aiColumnWidths[i];
    for (TINT iRow = 0; iRow < 2; iRow++) {
        TINT iHeight = TMath::Round(fHeight * (s_aiRowHeights[iRow] / fTotalHeight));
        TINT iX = 0;
        for (TINT iColumn = 0; iColumn < 3; iColumn++) {
            TINT iWidth = TMath::Round(fWidth * (s_aiColumnWidths[iColumn] / fTotalWidth));
            strName.Format("%s_%d.tga", a_szName, iTile + 1);
            m_apUnk50[iTile] = new TUnk7F2AE338();
            m_apUnk50[iTile]->Unk7F2AE3F0(4);
            m_apUnk50[iTile]->SetAttachment(0, 0);
            ASpriteMaterial *pMaterial =
                (ASpriteMaterial *)lbl_80196140->GetUnk00()->CreateMaterialFromName(strName.m_pBuffer);
            pMaterial->SetBlendMode(6);
            m_apUnk50[iTile]->m_pUnk4C = pMaterial;
            TFLOAT fV = 1.0f;
            TVector2 *pUVs = (TVector2 *)m_apUnk50[iTile]->m_pFloats58;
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
            TVector2 *pPositions = (TVector2 *)m_apUnk50[iTile]->m_pFloats54;
            pPositions[0].Set(fLeft, fTop);
            pPositions[1].Set(fRight, fTop);
            pPositions[2].Set(fLeft, fBottom);
            pPositions[3].Set(fRight, fBottom);
            AddChildTail(m_apUnk50[iTile]);
            iX = iRight;
            iTile++;
        }
        iY += iHeight;
    }
}

void TUnk7F03800C::Unk7F038488()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apUnk50[i] != TNULL) {
            lbl_80196140->GetUnk00()->DestroyMaterial(m_apUnk50[i]->m_pUnk4C);
            m_apUnk50[i]->RemoveFromParent();
            delete m_apUnk50[i];
            m_apUnk50[i] = TNULL;
        }
    }
    if (m_uiUnk4C != 0) {
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_uiUnk4C);
        m_uiUnk4C = 0;
    }
}

void TUnk7F03800C::Unk7F038550(const TCHAR *a_szName)
{
    TString8 strSuffix("16");
    TString8 strName(a_szName);
    TUnk7F05A498 *pLibs = TUnk7F05A498::ms_pSingleton;
    TCHAR szPath[0x100];
    if (lbl_80195708 == 1) {
        TINT iDot = strName.FindReverse('.', -1);
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s%s%s.ttl", strName.Mid(0, iDot).m_pBuffer,
                                      strSuffix.m_pBuffer, strName.Mid(iDot, strName.Length()).m_pBuffer);
        m_uiUnk4C = pLibs->Unk7F05A5E4(szPath);
    } else {
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s.ttl", strName.m_pBuffer);
        m_uiUnk4C = pLibs->Unk7F05A5E4(szPath);
    }
}
