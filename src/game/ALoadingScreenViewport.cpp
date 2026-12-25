// Unit 0x7F06139C-0x7F062310: ALoadingScreenViewport.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AWorldShaderHAL.h"
#include "game/ALoadingScreenViewport.h"

// --- The copy-out viewport (the loading screen's) and the renderer's resources.

// More of Nintendo's GX library; no names are known.
void Unk8003C9A0(TUINT8 *a_pRegion, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_8003C9A0");

void Unk8003E728(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5, TFLOAT a_f6) __asm__("fn_8003E728");

void Unk8001FBC0(void *a_pMatrix, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5, TFLOAT a_f6) __asm__("fn_8001FBC0");

void Unk8003E340(void *a_pMatrix, TINT a_iType) __asm__("fn_8003E340");

void Unk8001FA40(void *a_pMatrix) __asm__("fn_8001FA40");

void Unk8003E508(void *a_pMatrix, TINT a_iUnk) __asm__("fn_8003E508");

void Unk8003D93C(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_8003D93C");

void Unk8003A6FC() __asm__("fn_8003A6FC");

void Unk8003A720() __asm__("fn_8003A720");

void Unk8003AF68(TUINT16 a_uiLeft, TUINT16 a_uiTop, TUINT16 a_uiWidth, TUINT16 a_uiHeight) __asm__("fn_8003AF68");

void Unk8003B018(TUINT16 a_i0, TUINT16 a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003B018");

void Unk8003B8C4(TINT a_i0, TINT a_i1) __asm__("fn_8003B8C4");

void Unk8003C1F4(void *a_p0, TINT a_i1, TUINT16 a_i2, TUINT16 a_i3, TINT a_i4, TINT a_i5, TINT a_i6, TINT a_i7) __asm__("fn_8003C1F4");

void Unk8003C488(void *a_p0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("fn_8003C488");

void Unk8003C788(void *a_p0, TINT a_i1) __asm__("fn_8003C788");

void Unk8003DFD0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3);

extern "C" void GXInitTexCacheRegion(TUINT8 *a_pRegion, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5);

extern TUINT8 g_aTexCacheRegions[] __asm__("g_aTexCacheRegions");

extern TUINT8 g_aFrameTexRegions[] __asm__("g_aFrameTexRegions");

extern TUINT8 g_aBackFrameTexRegion[] __asm__("g_aBackFrameTexRegion");

// The settings of the screen copy (the loading screen turns it on): the four
// optional blur passes and their offsets.
extern TINT g_iScreenEffectsOn __asm__("g_iScreenEffectsOn");

extern TINT g_iScreenEffectsAlt __asm__("g_iScreenEffectsAlt");

extern TINT g_iBlurOn __asm__("g_iBlurOn");

extern TFLOAT g_fBlurOffset4 __asm__("g_fBlurOffset4");

extern TINT g_iBlurPass3On __asm__("g_iBlurPass3On");

extern TFLOAT g_fBlurOffset3 __asm__("g_fBlurOffset3");

extern TINT g_iBlurPass2On __asm__("g_iBlurPass2On");

extern TFLOAT g_fBlurOffset2 __asm__("g_fBlurOffset2");

extern TINT g_iBlurPass1On __asm__("g_iBlurPass1On");

extern TFLOAT g_fBlurOffset1 __asm__("g_fBlurOffset1");

// The texture region callback EndSKU replaces while it draws.
void *g_pfnOldTexRegionCallback;

// The two texture objects of the screen's halves and their cache regions.
extern TUINT8 s_aFrameTextures[2][0x20] __asm__("s_aFrameTextures");

extern TUINT8 g_aBackFrameTexture[] __asm__("g_aBackFrameTexture");

void *Unk8003CBD0(void *a_pCallback) __asm__("fn_8003CBD0");

void Unk8003E050(TINT a_iUnk) __asm__("fn_8003E050");

void Unk8003CBF8(void *a_pTexture, void *a_pRegion) __asm__("fn_8003CBF8");

void Unk8003C60C(void *a_pTexture, void *a_pRegion, TINT a_iUnk) __asm__("fn_8003C60C");

void Unk8003CA5C(TUINT8 *a_pRegion) __asm__("fn_8003CA5C");

TUINT8 *ALoadingScreenViewport::ResetTextureRegions()
{
    TUINT8 *pRegion = g_aTexCacheRegions;
    Unk8003CA5C(pRegion);
    return pRegion;
}

ALoadingScreenViewport::ALoadingScreenViewport()
    : TViewport(TTRUE)
{
    for (TINT i = 0; i <= 5; i++)
        GXInitTexCacheRegion(g_aTexCacheRegions + i * 0x10, 0, i * 0x8000, 0, 0x80000 + i * 0x8000, 0);
    m_iWidth = 0x280;
    m_iHeight = 0x1C0;
    // DEADCODE: nothing uses the ratio. The original loads the int-to-float
    // constants here, before the calls, so an unused conversion was here; what
    // it computed and its name are guesses (docs/prodg/floats_math.md).
    TFLOAT fAspect = (TFLOAT)m_iWidth / (TFLOAT)m_iHeight;
    Unk8003C9A0(g_aFrameTexRegions, 0x4B800, 0x1A400, 0xCB800, 0x1A400);
    Unk8003C9A0(g_aBackFrameTexRegion, 0x65C00, 0x1A400, 0xE5C00, 0x1A400);
    m_aiX[0] = 0;
    m_aiY[0] = 0;
    m_aiWidth[0] = m_iWidth;
    m_aiHeight[0] = m_iHeight;
    m_aiX[1] = 0;
    m_aiY[1] = 0;
    m_aiWidth[1] = m_aiWidth[0] * 0.5f;
    m_aiHeight[1] = m_aiHeight[0] * 0.5f;
    m_aiX[2] = m_aiWidth[1];
    m_aiY[2] = 0;
    m_aiWidth[2] = m_aiWidth[1] * 0.5f;
    m_aiHeight[2] = m_aiHeight[1] * 0.5f;
    m_aiX[3] = m_aiX[2];
    m_aiY[3] = m_aiHeight[2];
    m_aiWidth[3] = m_aiWidth[2] * 0.5f;
    m_aiHeight[3] = m_aiHeight[2] * 0.5f;
    m_aiX[4] = m_aiX[3] + m_aiWidth[3];
    m_aiY[4] = m_aiY[3];
    m_aiWidth[4] = m_aiWidth[3] * 0.5f;
    m_aiHeight[4] = m_aiHeight[3] * 0.5f;
}

// The empty overrides are in the order of the vtable slots they fill
// (Unk05, Unk06, BeginSKU; ChangeSKU after EndSKU).
void ALoadingScreenViewport::InitialiseSKU()
{
}

void ALoadingScreenViewport::DeinitialiseSKU()
{
}

void ALoadingScreenViewport::BeginSKU()
{
}

// Slot 3: copies the screen out in two halves, blurs it in up to four
// smaller passes and draws it back.
void ALoadingScreenViewport::EndSKU()
{
    if (g_iScreenEffectsOn != 0) {
        m_iFrameBuffer = ((TINT)TOrderTable::TakePacketMemory(0x3C020) + 0x1F) & ~0x1F;
        g_pfnOldTexRegionCallback = Unk8003CBD0((void *)ResetTextureRegions);
        Unk8003A720();
        Unk8003E050(1);
        for (TINT i = 0; i < 2; i++) {
            Unk8003AF68((TUINT16)i * 0xF0, 0, 0xF0, m_iHeight * 0.5f);
            Unk8003B018(0xF0, m_iHeight * 0.5f, 6, 0);
            Unk8003B8C4(m_iFrameBuffer, 0);
            Unk8003A6FC();
            Unk8003C1F4(s_aFrameTextures[i], m_iFrameBuffer, 0xF0, m_iHeight * 0.5f, 6, 0, 0, 0);
            Unk8003C488(s_aFrameTextures[i], 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            Unk8003CBF8(s_aFrameTextures[i], g_aFrameTexRegions + i * 0x10);
        }
        SetUpPieceDrawing();
        CopyPiece(0, 0, 1);
        Unk8003DFD0(1, 4, 0, 0xF);
        if (g_iScreenEffectsAlt != 0) {
            DrawPiece(1, 0.0f, 0.0f, 0xFF);
            Unk8003CBD0(g_pfnOldTexRegionCallback);
            Unk8003A67C();
            TOrderTable::ReturnPacketMemory();
            return;
        }
        for (TINT j = 0; j < 4; j++)
            DrawPiece(j + 1, 0.0f, 0.0f, 0xFF);
        Unk8003DFD0(1, 4, 1, 0xF);
        if (g_iBlurOn != 0) {
            CopyPiece(4, 1, 0);
            DrawPiece(4, g_fBlurOffset4, 0.0f, 0x7F);
            DrawPiece(4, -g_fBlurOffset4, -g_fBlurOffset4, 0x55);
            DrawPiece(5, -g_fBlurOffset4, g_fBlurOffset4, 0x3F);
        }
        if (g_iBlurPass3On != 0) {
            CopyPiece(4, 0, 0);
            DrawPiece(3, g_fBlurOffset3, 0.0f, 0x7F);
            DrawPiece(3, -g_fBlurOffset3, -g_fBlurOffset3, 0x55);
            DrawPiece(3, -g_fBlurOffset3, g_fBlurOffset3, 0x3F);
        }
        if (g_iBlurPass2On != 0) {
            CopyPiece(3, 0, 0);
            DrawPiece(2, g_fBlurOffset2, 0.0f, 0x7F);
            DrawPiece(2, -g_fBlurOffset2, -g_fBlurOffset2, 0x55);
            DrawPiece(2, -g_fBlurOffset2, g_fBlurOffset2, 0x3F);
        }
        if (g_iBlurPass1On != 0) {
            CopyPiece(2, 0, 0);
            DrawPiece(1, g_fBlurOffset1, 0.0f, 0x7F);
            DrawPiece(1, -g_fBlurOffset1, -g_fBlurOffset1, 0x55);
            DrawPiece(1, -g_fBlurOffset1, g_fBlurOffset1, 0x3F);
        }
        CopyPiece(1, 1, 0);
        Unk8003DFD0(1, 1, 0, 0xF);
        Unk8003C60C(s_aFrameTextures, g_aFrameTexRegions, 0);
        DrawQuad(0, 0, 0xF0, m_iHeight * 0.5f, 0.0f, 0.0f, 0xFF);
        Unk8003C60C(g_aBackFrameTexture, g_aBackFrameTexRegion, 0);
        DrawQuad(0xF0, 0, 0xF0, m_iHeight * 0.5f, 0.0f, 0.0f, 0xFF);
        Unk8003C788(m_aObjects[1], 0);
        Unk8003DFD0(1, 1, 1, 0xF);
        DrawQuad(0, 0, 0x280, m_iHeight, 0.0f, 0.0f, 0xFF);
        Unk8003CBD0(g_pfnOldTexRegionCallback);
        TOrderTable::ReturnPacketMemory();
    }
}

void ALoadingScreenViewport::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void ALoadingScreenViewport::SetUpPieceDrawing()
{
    TINT iWidth = 640;
    Unk8003AD0C(0);
    Unk8003DA04(7, 0x80, 1, 0, 0);
    Unk8003D93C(0, 0, 0);
    Unk8003D93C(1, 0, 0);
    TINT iHeight = m_iHeight;
    Unk8003BEBC(0, 0, 0, 1, 1, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);
    TFLOAT fWidth = static_cast<TFLOAT>(iWidth);
    TFLOAT fHeight = static_cast<TFLOAT>(iHeight);
    Unk8003E728(1.0f, 1.0f, fWidth, fHeight, 0.0f, 1.0f);
    TUINT8 aProjection[0x40];
    TUINT8 aIdentity[0x30];
    Unk8001FBC0(aProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    Unk8003E340(aProjection, 1);
    Unk8001FA40(aIdentity);
    Unk8003E508(aIdentity, 0);
    Unk8003E4B8(reinterpret_cast<TGXMatrix *>(aIdentity), 0);
    Unk80039764(1, 9, 1, 3, 0);
    Unk80039764(1, 0xD, 1, 4, 0);
    Unk80039764(1, 0xB, 1, 5, 0);
    Unk8003A21C(1);
    Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
    Unk8003BE80(1);
    Unk8003DC70(1);
    Unk8003D640(0, 0);
    Unk8003DAD4(0, 0, 0, 4);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk80038EA4(0xD, 1);
}

void ALoadingScreenViewport::DrawPiece(TINT a_iIndex, TFLOAT a_fU, TFLOAT a_fV, TUINT8 a_ucAlpha)
{
    DrawQuad(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex], a_fU, a_fV, a_ucAlpha);
}

void ALoadingScreenViewport::DrawQuad(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TFLOAT a_fU, TFLOAT a_fV, TINT a_iAlpha)
{
    TINT16 iLeft = a_iX - 1;
    TINT16 iRight = (a_iX + a_iWidth) - 1;
    TINT16 iTop = a_iY - 1;
    TINT16 iBottom = (a_iY + a_iHeight) - 1;
    TFLOAT fV2 = a_fV + 1.0f;
    TFLOAT fU2 = a_fU + 1.0f;

    Unk8003A6FC();
    Unk8003A720();
    Unk8003AAEC(0x80, 1, 4);
    TUINT8 uiAlpha = a_iAlpha;
#define GX_VERTEX(X, Y, U, V) \
    *reinterpret_cast<volatile TINT16 *>(&GXWGFifo[0]) = X; \
    *reinterpret_cast<volatile TINT16 *>(&GXWGFifo[0]) = Y; \
    *reinterpret_cast<volatile TINT16 *>(&GXWGFifo[0]) = 0; \
    *reinterpret_cast<volatile signed char *>(&GXWGFifo[0]) = -1; \
    *reinterpret_cast<volatile signed char *>(&GXWGFifo[0]) = -1; \
    *reinterpret_cast<volatile signed char *>(&GXWGFifo[0]) = -1; \
    *reinterpret_cast<volatile TUINT8 *>(&GXWGFifo[0]) = uiAlpha; \
    GXWGFifo[0].m_fValue = U; \
    GXWGFifo[0].m_fValue = V;
    GX_VERTEX(iLeft, iTop, a_fU, a_fV)
    GX_VERTEX(iRight, iTop, fU2, a_fV)
    GX_VERTEX(iRight, iBottom, fU2, fV2)
    GX_VERTEX(iLeft, iBottom, a_fU, fV2)
#undef GX_VERTEX
}

void ALoadingScreenViewport::CopyPiece(TINT a_iIndex, TINT a_iObject, TINT a_iMode)
{
    TINT iFormat = 5;
    TINT iWidth;
    TINT iHeight;
    TINT iFlag;
    if (a_iIndex != 0)
        iFormat = 4;
    if (a_iMode == 1) {
        iFlag = 1;
        iWidth = static_cast<TINT>(static_cast<TFLOAT>(m_aiWidth[a_iIndex]) * 0.5f);
        iHeight = static_cast<TINT>(static_cast<TFLOAT>(m_aiHeight[a_iIndex]) * 0.5f);
    } else {
        iWidth = m_aiWidth[a_iIndex];
        iHeight = m_aiHeight[a_iIndex];
        iFlag = 0;
    }
    Unk8003AF68(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex]);
    Unk8003B018(iWidth, iHeight, iFormat, iFlag);
    Unk8003B8C4(m_iFrameBuffer, 0);
    Unk8003A6FC();
    TUINT8 *pObject = &m_aObjects[a_iObject][0];
    Unk8003C1F4(pObject, m_iFrameBuffer, iWidth, iHeight, iFormat, 0, 0, 0);
    Unk8003C488(pObject, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    Unk8003C788(pObject, 0);
}
