// Unit 0x7F03014C-0x7F0346FC: AGUIDisplayContext
// (include/game/AGUIDisplayContext.h).
#include <new>
#include "game/AGUIDisplayContext.h"
#include "game/AGUITextureFactory.h"
#include "game/ASpriteShader.h"
#include "game/T2GUIElement.h"
#include "game/A2GUIRenderer.h"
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

// TMath::PI, read from memory (not folded into the constants).
extern const TFLOAT lbl_801984C8;

// The side of the square (0 right, 1 bottom, 2 left, 3 top) the direction
// a_fAngle (0 to 2 PI) crosses. As in OpenBarnyard's PGUITRDisplayContext.
static inline TINT GetPieSide(TFLOAT a_fAngle)
{
    if (a_fAngle >= lbl_801984C8 * 1.75f || a_fAngle <= lbl_801984C8 * 0.25f)
        return 0;
    if (a_fAngle <= lbl_801984C8 * 0.75f)
        return 1;
    if (a_fAngle <= lbl_801984C8 * 1.25f)
        return 2;
    return 3;
}

// Draws the triangle (a_fX0, a_fY0), (a_fX1, a_fY1), (a_fX2, a_fY2) of the
// square -1..1 scaled to the section around its centre (OpenBarnyard's
// RenderPieTriangle): the texture coordinates are divided by the texture's
// size. They go through the caller's variables: the original keeps them in
// the same registers for all five triangles.
static inline void RenderPieTriangle(ASpriteShader *a_pShader, TFLOAT a_fCentreX, TFLOAT a_fCentreY, TFLOAT a_fWidth,
                                     TFLOAT a_fHeight, TFLOAT a_fCentreU, TFLOAT a_fCentreV, TFLOAT a_fTexWidth,
                                     TFLOAT a_fTexHeight, TFLOAT a_fDepth, TFLOAT a_fX0, TFLOAT a_fY0, TFLOAT a_fX1,
                                     TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT &a_rU0, TFLOAT &a_rV0,
                                     TFLOAT &a_rU1, TFLOAT &a_rV1, TFLOAT &a_rU2, TFLOAT &a_rV2)
{
    TFLOAT fHalfWidth = a_fWidth * 0.5f;
    TFLOAT fHalfHeight = a_fHeight * 0.5f;
    a_rU0 = (a_fCentreU + a_fX0 * fHalfWidth) / a_fTexWidth;
    a_rV0 = (a_fCentreV + a_fY0 * fHalfHeight) / a_fTexHeight;
    a_rU1 = (a_fCentreU + a_fX1 * fHalfWidth) / a_fTexWidth;
    a_rV1 = (a_fCentreV + a_fY1 * fHalfHeight) / a_fTexHeight;
    a_rU2 = (a_fCentreU + a_fX2 * fHalfWidth) / a_fTexWidth;
    a_rV2 = (a_fCentreV + a_fY2 * fHalfHeight) / a_fTexHeight;
    a_pShader->RenderTriangle(a_fCentreX + a_fX0 * fHalfWidth, a_fCentreY + a_fY0 * fHalfHeight,
                           a_fCentreX + a_fX1 * fHalfWidth, a_fCentreY + a_fY1 * fHalfHeight,
                           a_fCentreX + a_fX2 * fHalfWidth, a_fCentreY + a_fY2 * fHalfHeight, a_fDepth, a_rU0, a_rV0,
                           a_rU1, a_rV1, a_rU2, a_rV2);
}

// The triangle of a pie on the square -1..1 between the directions a_fFrom
// and a_fTo, which cross side a_iSide: the centre, then the point at a_fTo,
// then the one at a_fFrom (OpenBarnyard's two GetPieSidePoint calls).
static inline void GetPieTriangle(TINT a_iSide, TFLOAT a_fFrom, TFLOAT a_fTo, TFLOAT &a_rX0, TFLOAT &a_rY0,
                                  TFLOAT &a_rX1, TFLOAT &a_rY1, TFLOAT &a_rX2, TFLOAT &a_rY2)
{
    if (a_fFrom < 0.0f)
        a_fFrom += 2.0f * lbl_801984C8;
    if (a_fTo < 0.0f)
        a_fTo += 2.0f * lbl_801984C8;

    switch (a_iSide) {
        case 0:
            a_rX0 = 0.0f;
            a_rY0 = 0.0f;
            a_rX1 = 1.0f;
            a_rY1 = fn_7F3125F4(a_fTo);
            a_rX2 = 1.0f;
            a_rY2 = fn_7F3125F4(a_fFrom);
            break;
        case 1:
            a_rX0 = 0.0f;
            a_rY0 = 0.0f;
            a_rX1 = -fn_7F3125F4(a_fTo - lbl_801984C8 * 0.5f);
            a_rY1 = 1.0f;
            a_rX2 = -fn_7F3125F4(a_fFrom - lbl_801984C8 * 0.5f);
            a_rY2 = 1.0f;
            break;
        case 2:
            a_rX0 = 0.0f;
            a_rY0 = 0.0f;
            a_rX1 = -1.0f;
            a_rY1 = -fn_7F3125F4(a_fTo - lbl_801984C8);
            a_rX2 = -1.0f;
            a_rY2 = -fn_7F3125F4(a_fFrom - lbl_801984C8);
            break;
        default:
            a_rX0 = 0.0f;
            a_rY0 = 0.0f;
            a_rX1 = fn_7F3125F4(a_fTo - lbl_801984C8 * 1.5f);
            a_rY1 = -1.0f;
            a_rX2 = fn_7F3125F4(a_fFrom - lbl_801984C8 * 1.5f);
            a_rY2 = -1.0f;
            break;
    }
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

void AGUIDisplayContext::Create(AGUITextureFactory *a_pTextureFactory)
{
    m_pTextureFactory = a_pTextureFactory;
    CreateResources();
}

TINT AGUIDisplayContext::Unk31() { return 0; }

void AGUIDisplayContext::CreateResources()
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

    *m_oTransformStack.Top() = TMatrix44::IDENTITY;
    *m_oModulateStack.Top() = TGUIColour(255, 255, 255, 255);
    *m_oAdditiveStack.Top() = TGUIColour(0, 0, 0, 0);
    m_pShader->SetMaterial(TNULL);
    m_pShader->BeginMeshGeneration();
    m_iDepth = -15;
}

void AGUIDisplayContext::EndScene()
{
    m_pShader->EndMeshGeneration();
    TRenderInterface::GetSingleton()->BeginEndSceneHAL();
}

void AGUIDisplayContext::PushRotation(TFLOAT a_fAngle, TINT a_iCentreX, TINT a_iCentreY)
{
    TMatrix44 oTransform = *m_oTransformStack.Top();
    a_iCentreX += m_oClipStack.Top().m_iX;
    a_iCentreY += m_oClipStack.Top().m_iY;
    oTransform.Translate((TFLOAT)a_iCentreX, (TFLOAT)a_iCentreY, 0.0f);
    oTransform.RotateZ(a_fAngle);
    oTransform.Translate((TFLOAT)-a_iCentreX, (TFLOAT)-a_iCentreY, 0.0f);
    m_oTransformStack.Push(oTransform);
    m_pShader->SetTransform(*m_oTransformStack.Top());
}

void AGUIDisplayContext::PushScale(TFLOAT a_fScaleX, TFLOAT a_fScaleY)
{
    TMatrix44 oMatrix = *m_oTransformStack.Top();
    oMatrix.Scale(a_fScaleX, a_fScaleY, 1.0f);
    m_oTransformStack.Push(oMatrix);
    m_pShader->SetTransform(*m_oTransformStack.Top());
}

void AGUIDisplayContext::PopTransform()
{
    m_oTransformStack.Pop();
    m_pShader->SetTransform(*m_oTransformStack.Top());
}

void AGUIDisplayContext::PushModulateColour(const TGUIColour &a_rcColour) {}

void AGUIDisplayContext::PopModulateColour() {}

void AGUIDisplayContext::PushAdditiveColour(const TGUIColour &a_rcColour) {}

void AGUIDisplayContext::PopAdditiveColour() {}

void AGUIDisplayContext::BeginPostpone() {}

void AGUIDisplayContext::EndPostpone() {}

void AGUIDisplayContext::DrawPostpone() {}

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

    DrawTiledSection(a_pTextureSection, a_rcColour, a_iX, a_iY, a_iWidth, a_iHeight, iOffsetX, iOffsetY);
    m_iDepth--;
}

void AGUIDisplayContext::DrawTexturePie(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour,
                                        TINT a_iX, TINT a_iY, TFLOAT a_fStartAngle, TFLOAT a_fEndAngle)
{
    TMath::NormaliseAngle(a_fStartAngle);
    TMath::NormaliseAngle(a_fEndAngle);

    if (a_fStartAngle < 0.0f)
        a_fStartAngle += 2.0f * lbl_801984C8;
    if (a_fEndAngle < 0.0f)
        a_fEndAngle += 2.0f * lbl_801984C8;

    TINT iStartSide = GetPieSide(a_fStartAngle);
    TINT iEndSide = GetPieSide(a_fEndAngle);
    TFLOAT fStartSide = (TFLOAT)iStartSide;
    // The side of the end before it goes round
    TFLOAT fEndSideFirstTurn = (TFLOAT)iEndSide;

    if (a_fEndAngle < a_fStartAngle)
        iEndSide += 4;

    AGUITextureFactory::Texture *pTexture = m_pTextureFactory->GetTexture(a_pTextureSection->GetTexture());
    if (!pTexture->m_pMaterial)
        return;

    TUINT16 uiX, uiY, uiWidth, uiHeight;
    a_pTextureSection->GetBBox(uiX, uiY, uiWidth, uiHeight, m_fTime);

    // The original converts the size as unsigned 32-bit values (and the
    // position as signed ones).
    TFLOAT fWidth = (TFLOAT)(TUINT32)uiWidth;
    TFLOAT fHeight = (TFLOAT)(TUINT32)uiHeight;
    TFLOAT fTexWidth = (TFLOAT)pTexture->m_iWidth;
    TFLOAT fTexHeight = (TFLOAT)pTexture->m_iHeight;
    TFLOAT fDepth = (TFLOAT)m_iDepth;

    // DEADSTORE: nothing reads fU2's 0.0f and fV2's 1.0f. The original loads both
    // just before SetColour, into the registers that hold fU2 and fV2 in every
    // triangle below (f28 and f26), and its constants show a line with 1.0f
    // between fWidth's conversion and fCentreU's 0.5f. That it was these two
    // starting values is a guess; the other way round doesn't match.
    TFLOAT fU0, fV0, fU1, fV1, fU2 = 0.0f, fV2 = 1.0f;

    TFLOAT fCentreU = (TFLOAT)(TINT)uiX + fWidth * 0.5f;
    TFLOAT fCentreV = (TFLOAT)(TINT)uiY + fHeight * 0.5f;

    m_pShader->SetColour(&a_rcColour);
    m_pShader->SetMaterial(pTexture->m_pMaterial);

    TFLOAT fCentreX = (TFLOAT)a_iX + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fCentreY = (TFLOAT)a_iY + (TFLOAT)m_oClipStack.Top().m_iY;

    TFLOAT fX0, fY0, fX1, fY1, fX2, fY2;

    if (iEndSide != iStartSide) {
        // From the start to the corner that ends its side
        GetPieTriangle(iStartSide, a_fStartAngle, lbl_801984C8 * (fStartSide + fStartSide + 1.0f) * 0.25f,
                       fX0, fY0, fX1, fY1, fX2, fY2);
        RenderPieTriangle(m_pShader, fCentreX, fCentreY, fWidth, fHeight, fCentreU, fCentreV, fTexWidth, fTexHeight,
                          fDepth, fX0, fY0, fX1, fY1, fX2, fY2, fU0, fV0, fU1, fV1, fU2, fV2);

        // From the corner that starts the side of the end to the end
        GetPieTriangle(iEndSide & 3,
                       lbl_801984C8 * (fEndSideFirstTurn + fEndSideFirstTurn + -1.0f) * 0.25f,
                       a_fEndAngle, fX0, fY0, fX1, fY1, fX2, fY2);
        RenderPieTriangle(m_pShader, fCentreX, fCentreY, fWidth, fHeight, fCentreU, fCentreV, fTexWidth, fTexHeight,
                          fDepth, fX0, fY0, fX1, fY1, fX2, fY2, fU0, fV0, fU1, fV1, fU2, fV2);

        // The whole sides between them
        for (TINT i = iStartSide + 1; i < iEndSide; i++) {
            TINT iSide = i & 3;
            GetPieTriangle(iSide, lbl_801984C8 * ((TFLOAT)iSide + (TFLOAT)iSide + 1.0f) * 0.25f,
                           lbl_801984C8 * ((TFLOAT)iSide + (TFLOAT)iSide + 3.0f) * 0.25f, fX0, fY0, fX1, fY1, fX2,
                           fY2);
            RenderPieTriangle(m_pShader, fCentreX, fCentreY, fWidth, fHeight, fCentreU, fCentreV, fTexWidth,
                              fTexHeight, fDepth, fX0, fY0, fX1, fY1, fX2, fY2, fU0, fV0, fU1, fV1, fU2, fV2);
        }
    } else if (iStartSide == 0) {
        // Both on the right side, which the angle 0 crosses: one triangle
        // to the end a turn later
        GetPieTriangle(0, a_fStartAngle, a_fEndAngle + 2.0f * lbl_801984C8, fX0, fY0, fX1, fY1, fX2, fY2);
        RenderPieTriangle(m_pShader, fCentreX, fCentreY, fWidth, fHeight, fCentreU, fCentreV, fTexWidth, fTexHeight,
                          fDepth, fX0, fY0, fX1, fY1, fX2, fY2, fU0, fV0, fU1, fV1, fU2, fV2);
    } else {
        // Both on the same side: one triangle
        GetPieTriangle(iStartSide, a_fStartAngle, a_fEndAngle, fX0, fY0, fX1, fY1, fX2, fY2);
        RenderPieTriangle(m_pShader, fCentreX, fCentreY, fWidth, fHeight, fCentreU, fCentreV, fTexWidth, fTexHeight,
                          fDepth, fX0, fY0, fX1, fY1, fX2, fY2, fU0, fV0, fU1, fV1, fU2, fV2);
    }

    m_iDepth--;
}

void AGUIDisplayContext::Imp_DrawOutlineRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2,
                                                  const TGUIColour &a_rcColour)
{
    m_pShader->SetColour(&a_rcColour);
    m_pShader->RenderOutlineRectangle(TVector2((TFLOAT)a_iX1 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY1 + (TFLOAT)m_oClipStack.Top().m_iY),
                           TVector2((TFLOAT)a_iX2 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY2 + (TFLOAT)m_oClipStack.Top().m_iY),
                           (TFLOAT)m_iDepth);
    m_iDepth--;
}

void AGUIDisplayContext::Imp_DrawFilledRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2,
                                                 const TGUIColour &a_rcColour)
{
    m_pShader->SetColour(&a_rcColour);
    m_pShader->RenderFilledRectangle(TVector2((TFLOAT)a_iX1 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY1 + (TFLOAT)m_oClipStack.Top().m_iY),
                           TVector2((TFLOAT)a_iX2 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY2 + (TFLOAT)m_oClipStack.Top().m_iY),
                           (TFLOAT)m_iDepth);
    m_iDepth--;
}

void AGUIDisplayContext::DrawLine(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2, const TGUIColour &a_rcColour)
{
    m_pShader->SetColour(&a_rcColour);

    m_pShader->RenderLine(TVector2((TFLOAT)a_iX1 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY1 + (TFLOAT)m_oClipStack.Top().m_iY),
                           TVector2((TFLOAT)a_iX2 + (TFLOAT)m_oClipStack.Top().m_iX,
                                    (TFLOAT)a_iY2 + (TFLOAT)m_oClipStack.Top().m_iY),
                           (TFLOAT)m_iDepth);
    m_iDepth--;
}

void AGUIDisplayContext::DrawTexturedRectangle(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fDepth,
                                     TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2, TINT a_iDirection)
{
    TFLOAT fX1 = a_fX1 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY1 = a_fY1 + (TFLOAT)m_oClipStack.Top().m_iY;
    TFLOAT fX2 = a_fX2 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY2 = a_fY2 + (TFLOAT)m_oClipStack.Top().m_iY;
    m_pShader->RenderRectangle(fX1, fY1, fX2, fY2, a_fDepth, a_fU1, a_fV1, a_fU2, a_fV2);
}

void AGUIDisplayContext::DrawTexturedQuad(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fDepth,
                                     TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2, TINT a_iDirection)
{
    TFLOAT fX1 = a_fX1 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY1 = a_fY1 + (TFLOAT)m_oClipStack.Top().m_iY;
    TFLOAT fX2 = a_fX2 + (TFLOAT)m_oClipStack.Top().m_iX;
    TFLOAT fY2 = a_fY2 + (TFLOAT)m_oClipStack.Top().m_iY;
    m_pShader->RenderRectangle(fX1, fY1, fX2, fY2, a_fDepth, a_fU1, a_fV1, a_fU2, a_fV2);
}

TFLOAT AGUIDisplayContext::GetBackDepth() { return -15.0f; }

TFLOAT AGUIDisplayContext::GetFrontDepth() { return -6551.5f; }

TFLOAT AGUIDisplayContext::GetDepthIncrement() { return -1.0f; }

// A character of a string. The name is a guess: the first DrawLabel's loop
// steps a pointer instead of indexing the string without this small inline
// (the loop is then 2 instructions too small for the compiler to leave the
// index alone); the second matches with it too.
static inline TWCHAR GetChar(const TWCHAR *a_wszString, TINT a_iIndex) { return a_wszString[a_iIndex]; }

void AGUIDisplayContext::DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont,
                                   const TGUIColour &a_rcColour, const TWCHAR *a_wszLabel)
{
    if (a_wszLabel) {
        A2GUIRenderer *pFactory = lbl_80196140->GetUnk00();
        TINT iY = a_pRect->m_iY;
        // Filled (opaque black) and never used, as in the original.
        TGUIColour oShadow(0, 0, 0, 255);
        TINT i = 0;
        TGUIFontGlyph *pMissingGlyph = TNULL;
        TINT iDepth = m_iDepth - 1;
        TINT iX = a_pRect->m_iX;
        m_pShader->SetColour(&a_rcColour);
        m_pShader->SetMaterial((ASpriteMaterial *)a_pFont->m_pMaterial);

        TINT iLength = TStringManager::String16Length(a_wszLabel);
        // CONSTLOCAL: the original's .rodata has this constant before the ones the loop
        // uses first, so it was made before the loop; the name is a guess.
        const TFLOAT fOne = 1.0f;
        for (; i < iLength; i++) {
            TUINT16 wcChar = GetChar(a_wszLabel, i);
            TGUIFontGlyph *pGlyph;
            if (!a_pFont->IsCharacterDefined(wcChar)) {
                if (!pMissingGlyph || wcChar == '\r' || wcChar == '\n')
                    continue;
                pGlyph = pMissingGlyph;
            } else {
                pGlyph = a_pFont->GetGlyph(wcChar);
            }

            TFLOAT fTexWidth = (TFLOAT)pFactory->GetWidth(a_pFont->m_pMaterial);
            TFLOAT fTexHeight = (TFLOAT)pFactory->GetHeight(a_pFont->m_pMaterial);
            TFLOAT fU1 = (TFLOAT)pGlyph->GetX() / fTexWidth;
            TFLOAT fV1 = (TFLOAT)pGlyph->GetY() / fTexHeight;
            TFLOAT fU2 = (TFLOAT)(pGlyph->GetX() + pGlyph->GetWidth() + 1) / fTexWidth;
            TFLOAT fV2 = (TFLOAT)(pGlyph->GetY() + pGlyph->GetHeight() + 1) / fTexHeight;
            TFLOAT fX1 = (TFLOAT)(iX + pGlyph->GetKerningLeft());
            TFLOAT fY1 = (TFLOAT)(iY + a_pFont->GetFontHeight() - pGlyph->GetHeight() + pGlyph->GetBaseline());
            DrawTexturedRectangle(fX1, fY1, fX1 + (TFLOAT)(TINT)pGlyph->GetWidth() + fOne,
                        fY1 + (TFLOAT)(TINT)pGlyph->GetHeight() + fOne, (TFLOAT)iDepth, fU1, fV1, fU2, fV2, 0);
            iX += pGlyph->GetWidth() + a_pFont->GetSpacing() + pGlyph->GetKerningLeft() + pGlyph->GetKerningRight();
        }

        m_iDepth -= 2;
        m_pShader->SetMaterial(TNULL);
    }
}

void AGUIDisplayContext::DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont,
                                   const TGUIColour &a_rcColour, const TWCHAR *a_wszLabel,
                                   const TGUIRectangle *a_pOffset)
{
    A2GUIRenderer *pFactory = lbl_80196140->GetUnk00();
    TINT iX = a_pRect->m_iX;
    TINT iY = a_pRect->m_iY;
    TGUIColour oShadow(0, 0, 0, 255);
    TINT i = 0;
    TGUIFontGlyph *pMissingGlyph = TNULL;
    TINT iDepth = m_iDepth - 1;
    TINT iOffsetX = a_pOffset->m_iX;
    TINT iOffsetY = a_pOffset->GetY() + a_pFont->GetFontHeight();
    m_pShader->SetColour(&a_rcColour);
    m_pShader->SetMaterial((ASpriteMaterial *)a_pFont->m_pMaterial);

    // CONSTLOCAL: the original's .rodata has this constant before the ones the loop
    // uses first, so it was made before the loop; the name is a guess.
    const TFLOAT fOne = 1.0f;
    for (; i < TStringManager::String16Length(a_wszLabel); i++) {
        TUINT16 wcChar = GetChar(a_wszLabel, i);
        TGUIFontGlyph *pGlyph;
        if (!a_pFont->IsCharacterDefined(wcChar)) {
            if (!pMissingGlyph || wcChar == '\r' || wcChar == '\n')
                continue;
            pGlyph = pMissingGlyph;
        } else {
            pGlyph = a_pFont->GetGlyph(wcChar);
        }

        TFLOAT fTexWidth = (TFLOAT)pFactory->GetWidth(a_pFont->m_pMaterial);
        TFLOAT fTexHeight = (TFLOAT)pFactory->GetHeight(a_pFont->m_pMaterial);
        TFLOAT fU1 = (TFLOAT)pGlyph->GetX() / fTexWidth;
        TFLOAT fV1 = (TFLOAT)pGlyph->GetY() / fTexHeight;
        TFLOAT fU2 = (TFLOAT)(pGlyph->GetX() + pGlyph->GetWidth() + 1) / fTexWidth;
        TFLOAT fV2 = (TFLOAT)(pGlyph->GetY() + pGlyph->GetHeight() + 1) / fTexHeight;
        TFLOAT fX1 = (TFLOAT)iX + (TFLOAT)iOffsetX + (TFLOAT)pGlyph->GetKerningLeft();
        TFLOAT fY1 = (TFLOAT)iY + (TFLOAT)iOffsetY - (TFLOAT)(TINT)pGlyph->GetHeight() + (TFLOAT)pGlyph->GetBaseline();
        DrawTexturedRectangle(fX1, fY1, fX1 + (TFLOAT)a_pOffset->m_iWidth + (TFLOAT)(TINT)pGlyph->GetWidth() + fOne,
                    fY1 + (TFLOAT)a_pOffset->m_iHeight + (TFLOAT)(TINT)pGlyph->GetHeight() + fOne, (TFLOAT)iDepth, fU1, fV1,
                    fU2, fV2, 0);
        iX += pGlyph->GetWidth() + a_pFont->GetSpacing() + pGlyph->GetKerningLeft() + pGlyph->GetKerningRight();
    }

    m_iDepth -= 2;
    m_pShader->SetMaterial(TNULL);
}

void AGUIDisplayContext::DrawTiledSection(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour,
                                     TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TINT a_iOffsetX,
                                     TINT a_iOffsetY)
{
    if (!a_pTextureSection)
        return;

    TUINT16 uiX, uiY, uiWidth, uiHeight;
    a_pTextureSection->GetBBox(uiX, uiY, uiWidth, uiHeight, m_fTime);

    if (a_iWidth % uiWidth != 0 || a_iHeight % uiHeight != 0) {
        DrawPartialTiledSection(a_pTextureSection, a_rcColour, a_iX, a_iY, a_iWidth, a_iHeight, a_iOffsetX, a_iOffsetY);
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
            DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
            fY1 += fTileHeight;
            fY2 += fTileHeight;
            for (TINT iRow = 1; iRow < iNumY; iRow++) {
                DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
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
            DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
            fX1 += fTileWidth;
            fX2 += fTileWidth;
            for (TINT iColumn = 1; iColumn < iNumX; iColumn++) {
                DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
                fX1 += fTileWidth;
                fX2 += fTileWidth;
            }
            fY1 += fTileHeight;
            fY2 += fTileHeight;
        }
    }
}

void AGUIDisplayContext::DrawPartialTiledSection(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour,
                                     TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TINT a_iOffsetX,
                                     TINT a_iOffsetY)
{
    AGUITextureFactory::Texture *pTexture = m_pTextureFactory->GetTexture(a_pTextureSection->GetTexture());
    if (!pTexture->m_pMaterial)
        return;

    TFLOAT fTexWidth = (TFLOAT)pTexture->m_iWidth;
    TFLOAT fTexHeight = (TFLOAT)pTexture->m_iHeight;

    TUINT16 uiX, uiY, uiWidth, uiHeight;
    a_pTextureSection->GetBBox(uiX, uiY, uiWidth, uiHeight, m_fTime);

    TINT iTileWidth = TMath::Min((TINT)uiWidth, a_iWidth);
    TINT iTileHeight = TMath::Min((TINT)uiHeight, a_iHeight);

    // The number of whole sections and the sizes of the partial ones at the
    // edges (the left and top ones are the offset).
    TINT iNumX, iNumY, iRight, iBottom;

    TINT iLeft, iTop;
    if (a_iOffsetX >= 0) {
        iNumX = (a_iWidth - a_iOffsetX) / uiWidth;
        iLeft = a_iOffsetX;
        iRight = a_iWidth - uiWidth * iNumX - iLeft;
    } else {
        iTileWidth = a_iWidth;
        iNumX = 1;
        iLeft = 0;
        iRight = 0;
    }

    if (a_iOffsetY >= 0) {
        iNumY = (a_iHeight - a_iOffsetY) / uiHeight;
        iTop = a_iOffsetY;
        iBottom = a_iHeight - uiHeight * iNumY - iTop;
    } else {
        iTileHeight = a_iHeight;
        iNumY = 1;
        iTop = 0;
        iBottom = 0;
    }

    TFLOAT fStartX = (TFLOAT)(a_iX + iLeft);
    TFLOAT fStartY = (TFLOAT)(a_iY + iTop);
    TFLOAT fZ = (TFLOAT)m_iDepth;

    TFLOAT fU1 = (TFLOAT)uiX / fTexWidth;
    TFLOAT fV1 = (TFLOAT)uiY / fTexHeight;
    TFLOAT fU2 = (TFLOAT)(uiX + uiWidth) / fTexWidth;
    TFLOAT fV2 = (TFLOAT)(uiY + uiHeight) / fTexHeight;
    MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());

    TFLOAT fX = (TFLOAT)a_iX;
    TFLOAT fY = (TFLOAT)a_iY;
    TFLOAT fWidth = (TFLOAT)a_iWidth;
    TFLOAT fHeight = (TFLOAT)a_iHeight;
    m_pShader->SetMaterial(pTexture->m_pMaterial);
    m_pShader->SetColour(&a_rcColour);

    // The whole sections
    TFLOAT fX1, fX2, fY1, fY2;
    if (iNumX < iNumY) {
        // Columns
        fX1 = fStartX;
        fX2 = fX1 + (TFLOAT)iTileWidth;
        for (TINT iColumn = 0; iColumn < iNumX; iColumn++) {
            fY1 = fStartY;
            fY2 = fY1 + (TFLOAT)iTileHeight;
            DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
            fY1 += (TFLOAT)iTileHeight;
            fY2 += (TFLOAT)iTileHeight;
            for (TINT iRow = 1; iRow < iNumY; iRow++) {
                DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
                fY1 += (TFLOAT)iTileHeight;
                fY2 += (TFLOAT)iTileHeight;
            }
            fX1 += (TFLOAT)iTileWidth;
            fX2 += (TFLOAT)iTileWidth;
        }
    } else {
        // Rows
        fY1 = fStartY;
        fY2 = fY1 + (TFLOAT)iTileHeight;
        for (TINT iRow = 0; iRow < iNumY; iRow++) {
            fX1 = fStartX;
            fX2 = fX1 + (TFLOAT)iTileWidth;
            DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
            fX1 += (TFLOAT)iTileWidth;
            fX2 += (TFLOAT)iTileWidth;
            for (TINT iColumn = 1; iColumn < iNumX; iColumn++) {
                DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
                fX1 += (TFLOAT)iTileWidth;
                fX2 += (TFLOAT)iTileWidth;
            }
            fY1 += (TFLOAT)iTileHeight;
            fY2 += (TFLOAT)iTileHeight;
        }
    }

    // The left column
    if (iLeft > 0) {
        fX1 = fX;
        fY1 = fStartY;
        fX2 = fX1 + (TFLOAT)iLeft;
        fY2 = TMath::Min(fY1 + (TFLOAT)iTileHeight, (TFLOAT)(a_iY + a_iHeight - iBottom));
        fU1 = (TFLOAT)(uiX + uiWidth - iLeft) / fTexWidth;
        fV1 = (TFLOAT)uiY / fTexHeight;
        fU2 = (TFLOAT)(uiX + uiWidth) / fTexWidth;
        fV2 = (TFLOAT)(uiY + uiHeight) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
        fY1 += (TFLOAT)iTileHeight;
        fY2 += (TFLOAT)iTileHeight;
        for (TINT iRow = 1; iRow < iNumY; iRow++) {
            DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
            fY1 += (TFLOAT)iTileHeight;
            fY2 += (TFLOAT)iTileHeight;
        }
    }

    // The right column
    if (iRight > 0) {
        fX1 = fX + fWidth - (TFLOAT)iRight;
        fX2 = fX + fWidth;
        fY1 = fStartY;
        fY2 = TMath::Min(fY1 + (TFLOAT)iTileHeight, fY + fHeight - (TFLOAT)iBottom);
        fU1 = (TFLOAT)uiX / fTexWidth;
        fV1 = (TFLOAT)uiY / fTexHeight;
        fU2 = (TFLOAT)(uiX + iRight) / fTexWidth;
        fV2 = (TFLOAT)(uiY + iTileHeight) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
        fY1 += (TFLOAT)iTileHeight;
        fY2 += (TFLOAT)iTileHeight;
        for (TINT iRow = 1; iRow < iNumY; iRow++) {
            DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 1);
            fY1 += (TFLOAT)iTileHeight;
            fY2 += (TFLOAT)iTileHeight;
        }
    }

    // The top row
    if (iTop > 0) {
        fX1 = fStartX;
        fY1 = fY;
        fX2 = TMath::Min(fX1 + (TFLOAT)iTileWidth, fX + fWidth - (TFLOAT)iRight);
        fY2 = fY1 + (TFLOAT)iTop;
        fU1 = (TFLOAT)uiX / fTexWidth;
        fV1 = (TFLOAT)(uiY + uiHeight - iTop) / fTexHeight;
        fU2 = (TFLOAT)(uiX + uiWidth) / fTexWidth;
        fV2 = (TFLOAT)(uiY + uiHeight) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
        fX1 += (TFLOAT)iTileWidth;
        fX2 += (TFLOAT)iTileWidth;
        for (TINT iColumn = 1; iColumn < iNumX; iColumn++) {
            DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
            fX1 += (TFLOAT)iTileWidth;
            fX2 += (TFLOAT)iTileWidth;
        }
    }

    // The bottom row
    if (iBottom > 0) {
        fX1 = fStartX;
        fX2 = TMath::Min(fX1 + (TFLOAT)iTileWidth, fX + fWidth - (TFLOAT)iRight);
        fY1 = fY + fHeight - (TFLOAT)iBottom;
        fY2 = fY + fHeight;
        fU1 = (TFLOAT)uiX / fTexWidth;
        fV1 = (TFLOAT)uiY / fTexHeight;
        fU2 = (TFLOAT)(uiX + uiWidth) / fTexWidth;
        fV2 = (TFLOAT)(uiY + iBottom) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
        fX1 += (TFLOAT)iTileWidth;
        fX2 += (TFLOAT)iTileWidth;
        for (TINT iColumn = 1; iColumn < iNumX; iColumn++) {
            DrawTexturedQuad(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
            fX1 += (TFLOAT)iTileWidth;
            fX2 += (TFLOAT)iTileWidth;
        }
    }

    // The corners
    if (iLeft > 0 && iTop > 0) {
        // Top left
        fX1 = fX;
        fY1 = fY;
        fX2 = fX1 + (TFLOAT)iLeft;
        fY2 = fY1 + (TFLOAT)iTop;
        fU1 = (TFLOAT)(uiX + uiWidth - iLeft) / fTexWidth;
        fV1 = (TFLOAT)(uiY + uiHeight - iTop) / fTexHeight;
        fU2 = (TFLOAT)(uiX + uiWidth) / fTexWidth;
        fV2 = (TFLOAT)(uiY + uiHeight) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
    }
    if (iLeft > 0 && iBottom > 0) {
        // Bottom left
        fX1 = fX;
        fX2 = fX1 + (TFLOAT)iLeft;
        fY1 = fY + fHeight - (TFLOAT)iBottom;
        fY2 = fY + fHeight;
        fU1 = (TFLOAT)(uiX + uiWidth - iLeft) / fTexWidth;
        fV1 = (TFLOAT)uiY / fTexHeight;
        fU2 = (TFLOAT)(uiX + uiWidth) / fTexWidth;
        fV2 = (TFLOAT)(uiY + iBottom) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
    }

    if (iRight > 0 && iBottom > 0) {
        // Bottom right
        fX1 = fX + fWidth - (TFLOAT)iRight;
        fX2 = fX + fWidth;
        fY1 = fY + fHeight - (TFLOAT)iBottom;
        fY2 = fY + fHeight;
        fU1 = (TFLOAT)uiX / fTexWidth;
        fV1 = (TFLOAT)uiY / fTexHeight;
        fU2 = (TFLOAT)(uiX + iRight) / fTexWidth;
        fV2 = (TFLOAT)(uiY + iBottom) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
    }
    if (iRight > 0 && iTop > 0) {
        // Top right
        fX1 = fX + fWidth - (TFLOAT)iRight;
        fX2 = fX + fWidth;
        fY1 = fY;
        fY2 = fY1 + (TFLOAT)iTop;
        fU1 = (TFLOAT)uiX / fTexWidth;
        fV1 = (TFLOAT)(uiY + uiHeight - iTop) / fTexHeight;
        fU2 = (TFLOAT)(uiX + iRight) / fTexWidth;
        fV2 = (TFLOAT)(uiY + uiHeight) / fTexHeight;
        MirrorUV(fU1, fV1, fU2, fV2, a_pTextureSection->GetMirrorX(), a_pTextureSection->GetMirrorY());
        DrawTexturedRectangle(fX1, fY1, fX2, fY2, fZ, fU1, fV1, fU2, fV2, 0);
    }
}

TMatrix44 *AGUIDisplayContextTransformStack::Top()
{
    return &m_aMatrices[m_iTop];
}

TGUIColour *AGUIDisplayContextColourStack::Top()
{
    return &m_aColours[m_iTop];
}

TGUIRectangle &TGUIDisplayContext::ClipStack::Top()
{
    return m_aRects[m_iTop];
}

void AGUIDisplayContextTransformStack::Push(const TMatrix44 &a_rcMatrix)
{
    TINT iTop = m_iTop + 1;
    m_iTop = iTop;
    if (iTop <= 31)
        m_aMatrices[iTop] = a_rcMatrix;
}

TMatrix44 *AGUIDisplayContextTransformStack::Pop()
{
    TINT iTop = m_iTop - 1;
    m_iTop = iTop;
    if (iTop < 0)
        m_iTop = 0;
    return &m_aMatrices[m_iTop];
}
