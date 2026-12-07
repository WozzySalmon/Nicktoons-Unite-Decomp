// Unit 0x7F03014C-0x7F0346FC: AGUIDisplayContext
// (include/game/AGUIDisplayContext.h).

#include <new>
#include "game/AGUIDisplayContext.h"
#include "game/AGUITextureFactory.h"
#include "game/ASpriteShader.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk7F038FFC.h"
#include "toshi/TGUIFormattedText.h"
#include "toshi/TRenderContext.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "toshi/TGUIFont.h"
#include "toshi/TResource.h"


TDEFINE_CLASS(AGUIDisplayContext, TGUIDisplayContext, 0x10000, 16);

AGUIDisplayContext::AGUIDisplayContext()
    : m_pTextureFactory(TNULL), m_pShader(TNULL), m_pGUIRoot(TNULL), m_fScaleX(1.0f), m_fScaleY(1.0f)
{
    m_iDepth = 0;
}

AGUIDisplayContext::~AGUIDisplayContext()
{
    if (m_pTextureFactory)
        delete m_pTextureFactory;
}

void AGUIDisplayContext::Unk7F030300(AGUITextureFactory *a_pTextureFactory)
{
    m_pTextureFactory = a_pTextureFactory;
    Unk7F03032C();
}

TINT AGUIDisplayContext::Unk31() { return 0; }

void AGUIDisplayContext::Unk7F03032C()
{
    m_pTextureFactory->Create(this);
    m_pGUIRoot = TRenderInterface::GetSingleton()->CreateResource(&TNullResource::ms_oClass, "GUIRoot", TNULL);
    m_pShader = TSingleton<ASpriteShader>::GetSingleton();
}

void AGUIDisplayContext::BeginScene()
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    TRenderContext::PROJECTIONPARAMS oParams;
    oParams.m_Proj.x = m_fScaleX;
    oParams.m_Proj.y = m_fScaleY;
    oParams.m_Centre.x = 0.0f;
    oParams.m_Centre.y = 0.0f;
    oParams.m_fNearClip = -6553.5f;
    oParams.m_fFarClip = 0.0f;
    pContext->SetCameraMode(1);
    pContext->SetProjectionParams(oParams);
    pContext->Update();
    pContext->SetModelViewMatrix(TMatrix44::IDENTITY);

    TRenderDisplayMode *pMode = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    TRenderContext::VIEWPORTPARAMS oViewport;
    oViewport.Set(0.0f, 0.0f, (TFLOAT)pMode->m_iWidth, (TFLOAT)pMode->m_iHeight, 0.0f, 1.0f);
    pContext->SetViewportParameters(oViewport);

    *m_oTransformStack.Unk7F034510() = TMatrix44::IDENTITY;
    *m_oModulateStack.Unk7F034524() = TGUIColour(255, 255, 255, 255);
    *m_oAdditiveStack.Unk7F034524() = TGUIColour(0, 0, 0, 0);
    m_pShader->SetMaterial(TNULL);
    m_pShader->BeginMeshGeneration();
    m_iDepth = -15;
}

void AGUIDisplayContext::EndScene()
{
    m_pShader->EndMeshGeneration();
    TRenderInterface::GetSingleton()->BeginEndSceneHAL();
}

// Moves the origin of a_rMatrix to (a_fX, a_fY, a_fZ) in its own space
// (OpenBarnyard's helper of the same name).
static inline void TranslateMatrix(TMatrix44 &a_rMatrix, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TVector4 vPos(a_fX, a_fY, a_fZ, 1.0f);
    TMatrix44::TransformVector(a_rMatrix.GetTranslation(), a_rMatrix, vPos);
}

void AGUIDisplayContext::PushRotation(TFLOAT a_fAngle, TINT a_iCentreX, TINT a_iCentreY)
{
    TMatrix44 oTransform = *m_oTransformStack.Unk7F034510();
    a_iCentreX += m_oClipStack.Top().m_iX;
    a_iCentreY += m_oClipStack.Top().m_iY;
    TranslateMatrix(oTransform, (TFLOAT)a_iCentreX, (TFLOAT)a_iCentreY, 0.0f);
    oTransform.RotateZ(a_fAngle);
    TranslateMatrix(oTransform, (TFLOAT)-a_iCentreX, (TFLOAT)-a_iCentreY, 0.0f);
    m_oTransformStack.Unk7F03454C(oTransform);
    m_pShader->SetTransform(*m_oTransformStack.Unk7F034510());
}

void AGUIDisplayContext::PushScale(TFLOAT a_fScaleX, TFLOAT a_fScaleY)
{
    TMatrix44 oMatrix = *m_oTransformStack.Unk7F034510();
    oMatrix.Scale(a_fScaleX, a_fScaleY, 1.0f);
    m_oTransformStack.Unk7F03454C(oMatrix);
    m_pShader->SetTransform(*m_oTransformStack.Unk7F034510());
}

void AGUIDisplayContext::PopTransform()
{
    m_oTransformStack.Unk7F0345D4();
    m_pShader->SetTransform(*m_oTransformStack.Unk7F034510());
}

void AGUIDisplayContext::PushModulateColour(const TGUIColour &a_rcColour) {}
void AGUIDisplayContext::PopModulateColour() {}
void AGUIDisplayContext::PushAdditiveColour(const TGUIColour &a_rcColour) {}
void AGUIDisplayContext::PopAdditiveColour() {}
void AGUIDisplayContext::BeginPostpone() {}
void AGUIDisplayContext::EndPostpone() {}
void AGUIDisplayContext::DrawPostpone() {}

void AGUIDisplayContext::DrawLine(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2, const TGUIColour &a_rcColour)
{
    m_pShader->SetColour(&a_rcColour);

    m_pShader->Unk7F04B5A8(TVector2((TFLOAT)a_iX1 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY1 + (TFLOAT)m_oClipStack.Top().m_iY),
                           TVector2((TFLOAT)a_iX2 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY2 + (TFLOAT)m_oClipStack.Top().m_iY),
                           (TFLOAT)m_iDepth);
    m_iDepth--;
}

// The side of the square (0 right, 1 bottom, 2 left, 3 top) the direction
// a_fAngle (0 to 2 PI) crosses. As in OpenBarnyard's PGUITRDisplayContext.
static inline TINT GetPieSide(TFLOAT a_fAngle)
{
    if (a_fAngle > TMath::PI * 1.75f)
        return 0;
    if (!(a_fAngle > TMath::PI * 0.25f))
        return 0;
    if (!(a_fAngle > TMath::PI * 0.75f))
        return 1;
    return (a_fAngle > TMath::PI * 1.25f) ? 3 : 2;
}

// The point of side a_iSide of the square -1..1 in the direction a_fAngle.
static inline void GetPieSidePoint(TINT a_iSide, TFLOAT a_fAngle, TFLOAT &a_rX, TFLOAT &a_rY)
{
    if (a_iSide == 0) {
        a_rX = 1.0f;
        a_rY = fn_7F3125F4(a_fAngle);
    } else if (a_iSide == 1) {
        a_rX = -fn_7F3125F4(a_fAngle - 0.5f * TMath::PI);
        a_rY = 1.0f;
    } else if (a_iSide == 2) {
        a_rX = -1.0f;
        a_rY = -fn_7F3125F4(a_fAngle - TMath::PI);
    } else {
        a_rX = fn_7F3125F4(a_fAngle - 0.5f * (3.0f * TMath::PI));
        a_rY = -1.0f;
    }
}

void AGUIDisplayContext::DrawTexturePie(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour,
                                        TINT a_iX, TINT a_iY, TFLOAT a_fStartAngle, TFLOAT a_fEndAngle)
{
    // Not decompiled yet: the original is 0xEC0 bytes.
}

void AGUIDisplayContext::DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont,
                                   const TGUIColour &a_rcColour, const TWCHAR *a_wszLabel)
{
    if (a_wszLabel) {
        TINT i = 0;
        TGUIFontGlyph *pMissingGlyph = TNULL;
        TUnk7F038FFC *pFactory = lbl_80196140->GetUnk00();
        TINT iY = a_pRect->m_iY;
        // The original fills this colour (opaque black) and never uses it.
        TGUIColour oShadow(0, 0, 0, 255);
        TINT iDepth = m_iDepth - 1;
        TINT iX = a_pRect->m_iX;
        m_pShader->SetColour(&a_rcColour);
        m_pShader->SetMaterial((ASpriteMaterial *)a_pFont->m_pMaterial);

        TINT iLength = TStringManager::String16Length(a_wszLabel);
        for (; i < iLength; i++) {
            TUINT16 wcChar = a_wszLabel[i];
            TGUIFontGlyph *pGlyph;
            if (a_pFont->IsCharacterDefined(wcChar)) {
                pGlyph = a_pFont->GetGlyph(wcChar);
            } else {
                if (!pMissingGlyph || wcChar == '\r' || wcChar == '\n')
                    continue;
                pGlyph = pMissingGlyph;
            }

            TFLOAT fTexWidth = (TFLOAT)pFactory->GetWidth(a_pFont->m_pMaterial);
            TFLOAT fTexHeight = (TFLOAT)pFactory->GetHeight(a_pFont->m_pMaterial);
            TFLOAT fU1 = (TFLOAT)pGlyph->m_uiX / fTexWidth;
            TFLOAT fV1 = (TFLOAT)pGlyph->m_uiY / fTexHeight;
            TFLOAT fU2 = (TFLOAT)(pGlyph->m_uiX + pGlyph->m_uiWidth + 1) / fTexWidth;
            TFLOAT fV2 = (TFLOAT)(pGlyph->m_uiY + pGlyph->m_uiHeight + 1) / fTexHeight;
            TFLOAT fX1 = (TFLOAT)(iX + pGlyph->m_iKerningLeft);
            TFLOAT fY1 = (TFLOAT)(iY + a_pFont->GetFontHeight() - pGlyph->m_uiHeight + pGlyph->m_iBaseline);
            Unk7F032008(0, fX1, fY1, fX1 + (TFLOAT)pGlyph->m_uiWidth + 1.0f, fY1 + (TFLOAT)pGlyph->m_uiHeight + 1.0f,
                        (TFLOAT)iDepth, fU1, fV1, fU2, fV2);
            iX += pGlyph->m_uiWidth + a_pFont->GetSpacing() + pGlyph->m_iKerningLeft + pGlyph->m_iKerningRight;
        }

        m_iDepth -= 2;
        m_pShader->SetMaterial(TNULL);
    }
}

void AGUIDisplayContext::DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont,
                                   const TGUIColour &a_rcColour, const TWCHAR *a_wszLabel,
                                   const TGUIRectangle *a_pOffset)
{
    TINT i = 0;
    TGUIFontGlyph *pMissingGlyph = TNULL;
    TUnk7F038FFC *pFactory = lbl_80196140->GetUnk00();
    TINT iY = a_pRect->m_iY;
    TINT iOffsetX = a_pOffset->m_iX;
    // The original fills this colour (opaque black) and never uses it.
    TGUIColour oShadow(0, 0, 0, 255);
    TINT iDepth = m_iDepth - 1;
    TINT iX = a_pRect->m_iX;
    TINT iOffsetY = a_pOffset->m_iY + a_pFont->GetFontHeight();
    m_pShader->SetColour(&a_rcColour);
    m_pShader->SetMaterial((ASpriteMaterial *)a_pFont->m_pMaterial);

    for (; i < TStringManager::String16Length(a_wszLabel); i++) {
        TUINT16 wcChar = a_wszLabel[i];
        TGUIFontGlyph *pGlyph;
        if (a_pFont->IsCharacterDefined(wcChar)) {
            pGlyph = a_pFont->GetGlyph(wcChar);
        } else {
            if (!pMissingGlyph || wcChar == '\r' || wcChar == '\n')
                continue;
            pGlyph = pMissingGlyph;
        }

        TFLOAT fTexWidth = (TFLOAT)pFactory->GetWidth(a_pFont->m_pMaterial);
        TFLOAT fTexHeight = (TFLOAT)pFactory->GetHeight(a_pFont->m_pMaterial);
        TFLOAT fU1 = (TFLOAT)pGlyph->m_uiX / fTexWidth;
        TFLOAT fV1 = (TFLOAT)pGlyph->m_uiY / fTexHeight;
        TFLOAT fU2 = (TFLOAT)(pGlyph->m_uiX + pGlyph->m_uiWidth + 1) / fTexWidth;
        TFLOAT fV2 = (TFLOAT)(pGlyph->m_uiY + pGlyph->m_uiHeight + 1) / fTexHeight;
        TFLOAT fX1 = (TFLOAT)iX + (TFLOAT)iOffsetX + (TFLOAT)pGlyph->m_iKerningLeft;
        TFLOAT fY1 = (TFLOAT)iY + (TFLOAT)iOffsetY - (TFLOAT)pGlyph->m_uiHeight + (TFLOAT)pGlyph->m_iBaseline;
        Unk7F032008(0, fX1, fY1, fX1 + (TFLOAT)a_pOffset->m_iWidth + (TFLOAT)pGlyph->m_uiWidth + 1.0f,
                    fY1 + (TFLOAT)a_pOffset->m_iHeight + (TFLOAT)pGlyph->m_uiHeight + 1.0f, (TFLOAT)iDepth, fU1, fV1,
                    fU2, fV2);
        iX += pGlyph->m_uiWidth + a_pFont->GetSpacing() + pGlyph->m_iKerningLeft + pGlyph->m_iKerningRight;
    }

    m_iDepth -= 2;
    m_pShader->SetMaterial(TNULL);
}

void AGUIDisplayContext::Imp_DrawTextureSection(const TGUITextureSection *a_pTextureSection,
                                                const TGUIColour &a_rcColour, TINT a_iX, TINT a_iY, TINT a_iWidth,
                                                TINT a_iHeight, TGUIAlignment a_eAlignX, TGUIAlignment a_eAlignY)
{
    TUINT16 uiX, uiY, uiWidth, uiHeight;
    a_pTextureSection->GetBBox(uiX, uiY, uiWidth, uiHeight, m_fTime);

    // Only the width is kept in a local: the original reads the height
    // from memory again in each branch.
    TINT iSectionWidth = uiWidth;
    TINT iNumX = a_iWidth / iSectionWidth;
    TINT iNumY = a_iHeight / uiHeight;
    TINT iOffsetX = 0;
    TINT iOffsetY = 0;

    if (a_eAlignX == TGUIAlignment_Center) {
        iOffsetX = (a_iWidth % iSectionWidth) / 2;
        if (iNumX > 0 && (iNumX & 1) == 0)
            iOffsetX += iSectionWidth / 2;
    } else if (a_eAlignX == TGUIAlignment_Left) {
        // Nothing: the sections start at the left edge.
    } else if (a_eAlignX == TGUIAlignment_Right) {
        iOffsetX = a_iWidth % iSectionWidth;
    } else if (a_eAlignX == TGUIAlignment_NUMOF) {
        iOffsetX = -1;
    }

    if (a_eAlignY == TGUIAlignment_Center) {
        iOffsetY = (a_iHeight % uiHeight) / 2;
        if (iNumY > 0 && (iNumY & 1) == 0)
            iOffsetY += uiHeight / 2;
    } else if (a_eAlignY == TGUIAlignment_Top) {
        iOffsetY = 0;
    } else if (a_eAlignY == TGUIAlignment_Bottom) {
        iOffsetY = a_iHeight % uiHeight;
    } else if (a_eAlignY == TGUIAlignment_NUMOF) {
        iOffsetY = -1;
    }

    Unk7F032BCC(a_pTextureSection, a_rcColour, a_iX, a_iY, a_iWidth, a_iHeight, iOffsetX, iOffsetY);
    m_iDepth--;
}

void AGUIDisplayContext::Imp_DrawFilledRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2,
                                                 const TGUIColour &a_rcColour)
{
    m_pShader->SetColour(&a_rcColour);
    m_pShader->Unk7F04B810(TVector2((TFLOAT)a_iX1 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY1 + (TFLOAT)m_oClipStack.Top().m_iY),
                           TVector2((TFLOAT)a_iX2 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY2 + (TFLOAT)m_oClipStack.Top().m_iY),
                           (TFLOAT)m_iDepth);
    m_iDepth--;
}

void AGUIDisplayContext::Imp_DrawOutlineRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2,
                                                  const TGUIColour &a_rcColour)
{
    m_pShader->SetColour(&a_rcColour);
    m_pShader->Unk7F04B6F8(TVector2((TFLOAT)a_iX1 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY1 + (TFLOAT)m_oClipStack.Top().m_iY),
                           TVector2((TFLOAT)a_iX2 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY2 + (TFLOAT)m_oClipStack.Top().m_iY),
                           (TFLOAT)m_iDepth);
    m_iDepth--;
}

TFLOAT AGUIDisplayContext::GetBackDepth() { return -15.0f; }
TFLOAT AGUIDisplayContext::GetFrontDepth() { return -6551.5f; }
TFLOAT AGUIDisplayContext::GetDepthIncrement() { return -1.0f; }

void AGUIDisplayContext::Unk7F032008(TINT a_iDirection, TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2,
                                     TFLOAT a_fDepth, TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2)
{
    TFLOAT fX1 = a_fX1 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY1 = a_fY1 + (TFLOAT)m_oClipStack.Top().m_iY;
    TFLOAT fX2 = a_fX2 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY2 = a_fY2 + (TFLOAT)m_oClipStack.Top().m_iY;
    m_pShader->Unk7F04AEA0(fX1, fY1, fX2, fY2, a_fDepth, a_fU1, a_fV1, a_fU2, a_fV2);
}

void AGUIDisplayContext::Unk7F032190(TINT a_iDirection, TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2,
                                     TFLOAT a_fDepth, TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2)
{
    TFLOAT fX1 = a_fX1 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY1 = a_fY1 + (TFLOAT)m_oClipStack.Top().m_iY;
    TFLOAT fX2 = a_fX2 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY2 = a_fY2 + (TFLOAT)m_oClipStack.Top().m_iY;
    m_pShader->Unk7F04AEA0(fX1, fY1, fX2, fY2, a_fDepth, a_fU1, a_fV1, a_fU2, a_fV2);
}

// Swaps the texture coordinates of a mirrored section (OpenBarnyard's
// PGUITRDisplayContext::MirrorUV, inlined in this game).
static inline void MirrorUV(TFLOAT &a_rU1, TFLOAT &a_rV1, TFLOAT &a_rU2, TFLOAT &a_rV2, TBOOL a_bMirrorX,
                            TBOOL a_bMirrorY)
{
    if (a_bMirrorX) {
        TFLOAT fTemp = a_rU1;
        a_rU1 = a_rU2;
        a_rU2 = fTemp;
    }
    if (a_bMirrorY) {
        TFLOAT fTemp = a_rV1;
        a_rV1 = a_rV2;
        a_rV2 = fTemp;
    }
}

void AGUIDisplayContext::Unk7F032BCC(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour,
                                     TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TINT a_iOffsetX,
                                     TINT a_iOffsetY)
{
    if (!a_pTextureSection)
        return;

    TUINT16 uiX, uiY, uiWidth, uiHeight;
    a_pTextureSection->GetBBox(uiX, uiY, uiWidth, uiHeight, m_fTime);

    if (a_iWidth % uiWidth != 0 || a_iHeight % uiHeight != 0) {
        Unk7F0330B4(a_pTextureSection, a_rcColour, a_iX, a_iY, a_iWidth, a_iHeight, a_iOffsetX, a_iOffsetY);
        return;
    }

    AGUITextureFactory::Texture *pTexture = m_pTextureFactory->GetTexture(a_pTextureSection->GetTexture());
    ASpriteMaterial *pMaterial = pTexture->m_pMaterial;
    if (!pMaterial)
        return;

    TFLOAT fTexWidth = (TFLOAT)pTexture->m_iWidth;
    TFLOAT fTexHeight = (TFLOAT)pTexture->m_iHeight;
    TINT iNumX = a_iWidth / uiWidth;
    TINT iNumY = a_iHeight / uiHeight;

    TFLOAT fU1 = (TFLOAT)uiX / fTexWidth;
    TFLOAT fV1 = (TFLOAT)uiY / fTexHeight;
    TFLOAT fU2 = (TFLOAT)(uiX + uiWidth) / fTexWidth;
    TFLOAT fV2 = (TFLOAT)(uiY + uiHeight) / fTexHeight;
    MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());

    // Stretched
    if (a_iOffsetX == -1) {
        uiWidth = a_iWidth;
        iNumX = 1;
    }
    if (a_iOffsetY == -1) {
        uiHeight = a_iHeight;
        iNumY = 1;
    }

    TFLOAT fZ = (TFLOAT)m_iDepth;
    TFLOAT fX = (TFLOAT)a_iX;
    TFLOAT fY = (TFLOAT)a_iY;
    TFLOAT fTileWidth = (TFLOAT)uiWidth;
    TFLOAT fTileHeight = (TFLOAT)uiHeight;
    m_pShader->SetMaterial(pMaterial);
    m_pShader->SetColour(&a_rcColour);

    TFLOAT fX1, fX2, fY1, fY2;
    if (iNumX < iNumY) {
        // Columns
        fX1 = fX;
        fX2 = fX1 + fTileWidth;
        for (TINT iColumn = 0; iColumn < iNumX; iColumn++) {
            fY1 = fY;
            fY2 = fY1 + fTileHeight;
            Unk7F032008(1, fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2);
            fY1 += fTileHeight;
            fY2 += fTileHeight;
            for (TINT iRow = 1; iRow < iNumY; iRow++) {
                Unk7F032190(1, fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2);
                fY1 += fTileHeight;
                fY2 += fTileHeight;
            }
            fX1 += fTileWidth;
            fX2 += fTileWidth;
        }
    } else {
        // Rows
        fY1 = fY;
        fY2 = fY1 + fTileHeight;
        for (TINT iRow = 0; iRow < iNumY; iRow++) {
            fX1 = fX;
            fX2 = fX1 + fTileWidth;
            Unk7F032008(0, fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2);
            fX1 += fTileWidth;
            fX2 += fTileWidth;
            for (TINT iColumn = 1; iColumn < iNumX; iColumn++) {
                Unk7F032190(0, fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2);
                fX1 += fTileWidth;
                fX2 += fTileWidth;
            }
            fY1 += fTileHeight;
            fY2 += fTileHeight;
        }
    }
}

void AGUIDisplayContext::Unk7F0330B4(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour,
                                     TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TINT a_iOffsetX,
                                     TINT a_iOffsetY)
{
    // Not decompiled yet: the original is 0x145C bytes.
}

TGUIRectangle &TGUIDisplayContext::ClipStack::Top()
{
    return m_aRects[m_iTop];
}

TMatrix44 *AGUIDisplayContextTransformStack::Unk7F034510()
{
    return &m_aMatrices[m_iTop];
}

TGUIColour *AGUIDisplayContextColourStack::Unk7F034524()
{
    return &m_aColours[m_iTop];
}

void AGUIDisplayContextTransformStack::Unk7F03454C(const TMatrix44 &a_rcMatrix)
{
    TINT iTop = m_iTop + 1;
    m_iTop = iTop;
    if (iTop <= 31)
        m_aMatrices[iTop] = a_rcMatrix;
}

TMatrix44 *AGUIDisplayContextTransformStack::Unk7F0345D4()
{
    TINT iTop = m_iTop - 1;
    m_iTop = iTop;
    if (iTop < 0)
        m_iTop = 0;
    return &m_aMatrices[m_iTop];
}

