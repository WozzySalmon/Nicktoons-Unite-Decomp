// Unit 0x7F2B6120-0x7F2B66C0: the GameCube part of TViewport
// (include/toshi/TViewport.h), as OpenBarnyard's TViewport_DX8.cpp: the
// SKU hooks. BeginSKU sets the GX viewport and scissor box and clears the
// viewport, either through the copy clear colour (on the first viewport of
// a frame) or by drawing a quad in the background colour.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TViewport.h"
#include "dolphin/gx.h"

// Nintendo's video mode description (GXRenderModeObj), with only the sizes
// BeginSKU reads.
struct GXRenderModeObj {
    TUINT32 viTVmode;    // 0x0
    TUINT16 fbWidth;     // 0x4
    TUINT16 efbHeight;   // 0x6
    TUINT16 xfbHeight;   // 0x8
    TUINT8 m_aUnkA[0x36]; // 0xA
};
extern GXRenderModeObj lbl_800E8564 __asm__("lbl_800E8564");

// Set by the GameCube renderer's BeginScene: the next viewport clears the
// frame through the copy clear colour (toshi/TRenderGCInterface.cpp).
extern TINT lbl_80196138 __asm__("lbl_80196138");
// The depth of the clear quad.
extern TFLOAT lbl_8019613C __asm__("lbl_8019613C");

// More of Nintendo's GX and matrix libraries; no names are known.
void Unk8003E728(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight, TFLOAT a_fMinZ, TFLOAT a_fMaxZ)
    __asm__("fn_8003E728");
void Unk8003E770(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight) __asm__("fn_8003E770");
void Unk8003B4C8(GXColor a_oColour, TUINT32 a_uiZ) __asm__("fn_8003B4C8");
void Unk8001FBC0(void *a_pMatrix, TFLOAT a_fTop, TFLOAT a_fBottom, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fNear,
                 TFLOAT a_fFar) __asm__("fn_8001FBC0");
void Unk8003E470(TFLOAT *a_pProjection) __asm__("fn_8003E470");
void Unk8003E3E4(const TFLOAT *a_pProjection) __asm__("fn_8003E3E4");
void Unk8001FA40(TUnk30 *a_pMatrix) __asm__("fn_8001FA40");

void TViewport::Unk05()
{
    m_oRenderContext.SetCameraMode(1);
}

void TViewport::Unk06()
{
}

void TViewport::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void TViewport::BeginSKU()
{
    if (m_aUnk14 != TTRUE)
        return;

    TFLOAT fScale = (TFLOAT)lbl_800E8564.efbHeight / (TFLOAT)lbl_800E8564.xfbHeight;
    TINT iX = (TINT)GetX();
    TINT iY = (TINT)GetY();
    TINT iWidth = (TINT)GetWidth();
    TINT iHeight = (TINT)(GetHeight() * fScale);

    if (iX < 0) {
        iWidth += iX;
        iX = 0;
    }
    if (iY < 0) {
        iHeight += iY;
        iY = 0;
    }
    if (iWidth < 0)
        iWidth = 0;
    if (iHeight < 0)
        iHeight = 0;
    if (iX + iWidth > 0x6AB) {
        if (iX > 0x6AB)
            iX = 0;
        iWidth = 0x6AC - iX;
    }
    if (iY + iHeight > 0x6AB) {
        if (iY > 0x6AB)
            iY = 0;
        iHeight = 0x6AC - iY;
    }

    TFLOAT fX = (TFLOAT)iX;
    TFLOAT fY = (TFLOAT)iY;
    TFLOAT fWidth = (TFLOAT)iWidth;
    TFLOAT fHeight = (TFLOAT)iHeight;
    Unk8003E728(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    Unk8003E770(iX, iY, iWidth, iHeight);

    TINT iClear = (m_bAllowBackgroundClear == TTRUE);
    if (m_aUnk10 == TTRUE)
        iClear |= 2;
    if (iClear == 0)
        return;

    if (lbl_80196138) {
        TUINT8 r, g, b, a;
        GetBackgroundColor(r, g, b, a);
        GXColor oColour = { r, g, b };
        Unk8003B4C8(oColour, 0xFFFFFF);
        lbl_80196138 = 0;
        return;
    }

    TUINT8 r, g, b, a;
    GetBackgroundColor(r, g, b, a);
    TMatrix44 oProjection;
    TFLOAT afSavedProjection[8];
    TUnk30 oIdentity;

    Unk8003AD0C(0);
    Unk8003E024((TUINT8)m_bAllowBackgroundClear);
    Unk8003E07C(1, 7, (TUINT8)m_aUnk10);
    Unk8003DA04(7, 0x80, 1, 0, 0);
    Unk8003BEBC(0, 0, 0, 1, 1, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);
    Unk8003E728(fX, fY, fWidth, fHeight, 0.0f, 1.0f);
    Unk8001FBC0(&oProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    Unk8003E470(afSavedProjection);
    Unk8003E340(&oProjection, 1);
    Unk8001FA40(&oIdentity);
    Unk8003E508(&oIdentity, 0);
    Unk8003E4B8(&oIdentity, 0);
    Unk80039764(1, 9, 1, 4, 0);
    Unk80039764(1, 0xB, 1, 5, 0);
    Unk8003A21C(1);
    Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
    Unk8003BE80(1);
    Unk8003DC70(1);
    Unk8003D640(0, 4);
    Unk8003DAD4(0, 0, 0, 4);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk8003AAEC(0x80, 1, 4);

    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    TUINT32 uiColour = (r << 24) | (g << 16) | (b << 8);
    pFIFO->m_oData.m_fValue = 0.0f;
    pFIFO->m_oData.m_fValue = 0.0f;
    pFIFO->m_oData.m_fValue = lbl_8019613C;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = fWidth;
    pFIFO->m_oData.m_fValue = 0.0f;
    pFIFO->m_oData.m_fValue = lbl_8019613C;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = fWidth;
    pFIFO->m_oData.m_fValue = fHeight;
    pFIFO->m_oData.m_fValue = lbl_8019613C;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = 0.0f;
    pFIFO->m_oData.m_fValue = fHeight;
    pFIFO->m_oData.m_fValue = lbl_8019613C;
    pFIFO->m_oData.m_uiValue = uiColour;

    Unk8003E3E4(afSavedProjection);
    Unk8003E07C(1, 3, 1);
    Unk8003E024(1);
    Unk8003E728(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    m_pRenderCtx->Update();
}

void TViewport::EndSKU()
{
}

void TViewport::Unk01()
{
}
