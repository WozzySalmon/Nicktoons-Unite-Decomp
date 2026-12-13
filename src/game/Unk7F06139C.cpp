// Unit 0x7F06139C-0x7F062310: TUnk7F0613D4.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AWorldShaderHAL.h"
#include "game/TUnk7F0613D4.h"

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

extern TUINT8 lbl_80125780[] __asm__("lbl_80125780");

extern TUINT8 lbl_801257E0[] __asm__("lbl_801257E0");

extern TUINT8 lbl_801257F0[] __asm__("lbl_801257F0");

// The settings of the screen copy (the loading screen turns it on): the four
// optional blur passes and their offsets.
extern TINT lbl_801958C0 __asm__("lbl_801958C0");

extern TINT lbl_801958C4 __asm__("lbl_801958C4");

extern TINT lbl_801958C8 __asm__("lbl_801958C8");

extern TFLOAT lbl_801958CC __asm__("lbl_801958CC");

extern TINT lbl_801958D0 __asm__("lbl_801958D0");

extern TFLOAT lbl_801958D4 __asm__("lbl_801958D4");

extern TINT lbl_801958D8 __asm__("lbl_801958D8");

extern TFLOAT lbl_801958DC __asm__("lbl_801958DC");

extern TINT lbl_801958E0 __asm__("lbl_801958E0");

extern TFLOAT lbl_801958E4 __asm__("lbl_801958E4");

// The texture region callback EndSKU replaces while it draws.
extern void *lbl_80197354 __asm__("lbl_80197354");

// The two texture objects of the screen's halves and their cache regions.
extern TUINT8 lbl_80125740[2][0x20] __asm__("lbl_80125740");

extern TUINT8 lbl_80125760[] __asm__("lbl_80125760");

void *Unk8003CBD0(void *a_pCallback) __asm__("fn_8003CBD0");

void Unk8003E050(TINT a_iUnk) __asm__("fn_8003E050");

void Unk8003CBF8(void *a_pTexture, void *a_pRegion) __asm__("fn_8003CBF8");

void Unk8003C60C(void *a_pTexture, void *a_pRegion, TINT a_iUnk) __asm__("fn_8003C60C");

void Unk8003CA5C(TUINT8 *a_pRegion) __asm__("fn_8003CA5C");

TUINT8 *TUnk7F0613D4::Unk7F06139C()
{
    TUINT8 *pRegion = lbl_80125780;
    Unk8003CA5C(pRegion);
    return pRegion;
}

TUnk7F0613D4::TUnk7F0613D4()
    : TViewport(TTRUE)
{
    TINT iOffset = 0;
    TINT iSize = 0x80000;
    TUINT8 *pRegion = lbl_80125780;
    do {
        GXInitTexCacheRegion(pRegion, 0, iOffset, 0, iSize, 0);
        pRegion += 0x10;
        iSize += 0x8000;
        iOffset += 0x8000;
    } while (pRegion <= lbl_80125780 + 0x50);
    m_iWidth = 0x280;
    m_iHeight = 0x1C0;
    Unk8003C9A0(lbl_801257E0, 0x4B800, 0x1A400, 0xCB800, 0x1A400);
    Unk8003C9A0(lbl_801257F0, 0x65C00, 0x1A400, 0xE5C00, 0x1A400);
    TINT iWidth = m_iWidth;
    TINT iHeight = m_iHeight;
    TINT iHalfWidth = static_cast<TINT>(static_cast<TFLOAT>(iWidth) * 0.5f);
    m_aiWidth[1] = iHalfWidth;
    m_aiWidth[0] = iHalfWidth;
    m_aiX[0] = 0;
    m_aiX[1] = 0;
    m_aiY[0] = 0;
    m_aiWidth[4] = iWidth;
    m_aiHeight[0] = iHeight;
    m_aiX[1] = 0;
    TINT iHalfHeight = static_cast<TINT>(static_cast<TFLOAT>(iHeight) * 0.5f);
    m_aiY[1] = 0;
    m_aiHeight[1] = iHalfHeight;
    TINT iQuarterWidth = static_cast<TINT>(static_cast<TFLOAT>(iHalfWidth) * 0.5f);
    m_aiWidth[2] = iQuarterWidth;
    TINT iQuarterHeight = static_cast<TINT>(static_cast<TFLOAT>(iHalfHeight) * 0.5f);
    m_aiHeight[2] = iQuarterHeight;
    m_aiHeight[3] = iQuarterHeight;
    m_aiHeight[4] = iQuarterHeight;
    TINT iEighthWidth = static_cast<TINT>(static_cast<TFLOAT>(iQuarterWidth) * 0.5f);
    m_aiX[2] = iHalfWidth + iEighthWidth;
    m_aiY[3] = iEighthWidth;
    TINT iEighthHeight = static_cast<TINT>(static_cast<TFLOAT>(iQuarterHeight) * 0.5f);
    m_aiX[3] = iEighthHeight;
    m_aiY[4] = static_cast<TINT>(static_cast<TFLOAT>(iEighthWidth) * 0.5f);
    m_aiHeight[4] = static_cast<TINT>(static_cast<TFLOAT>(iEighthHeight) * 0.5f);
}

void TUnk7F0613D4::BeginSKU()
{
}

void TUnk7F0613D4::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void TUnk7F0613D4::Unk05()
{
}

// Slot 3: copies the screen out in two halves, blurs it in up to four
// smaller passes and draws it back.
void TUnk7F0613D4::EndSKU()
{
    if (lbl_801958C0 != 0) {
        m_iUnk530 = ((TINT)TOrderTable::Unk7F2B30A4(0x3C020) + 0x1F) & ~0x1F;
        lbl_80197354 = Unk8003CBD0((void *)Unk7F06139C);
        Unk8003A720();
        Unk8003E050(1);
        for (TINT i = 0; i < 2; i++) {
            Unk8003AF68((TUINT16)i * 0xF0, 0, 0xF0, (TINT)(m_iHeight * 0.5f));
            Unk8003B018(0xF0, (TINT)(m_iHeight * 0.5f), 6, 0);
            Unk8003B8C4(m_iUnk530, 0);
            Unk8003A6FC();
            Unk8003C1F4(lbl_80125740[i], m_iUnk530, 0xF0, (TINT)(m_iHeight * 0.5f), 6, 0, 0, 0);
            Unk8003C488(lbl_80125740[i], 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            Unk8003CBF8(lbl_80125740[i], lbl_801257E0 + i * 0x10);
        }
        Unk7F061CC8();
        Unk7F0620B0(0, 0, 1);
        Unk8003DFD0(1, 4, 0, 0xF);
        if (lbl_801958C4 != 0) {
            Unk7F061F18(1, 0xFF, 0.0f, 0.0f);
            Unk8003CBD0(lbl_80197354);
            Unk8003A67C();
            TOrderTable::Unk7F2B30F8();
            return;
        }
        for (TINT j = 0; j < 4; j++)
            Unk7F061F18(j + 1, 0xFF, 0.0f, 0.0f);
        Unk8003DFD0(1, 4, 1, 0xF);
        if (lbl_801958C8 != 0) {
            Unk7F0620B0(4, 1, 0);
            Unk7F061F18(4, 0x7F, lbl_801958CC, 0.0f);
            Unk7F061F18(4, 0x55, -lbl_801958CC, -lbl_801958CC);
            Unk7F061F18(5, 0x3F, -lbl_801958CC, lbl_801958CC);
        }
        if (lbl_801958D0 != 0) {
            Unk7F0620B0(4, 0, 0);
            Unk7F061F18(3, 0x7F, lbl_801958D4, 0.0f);
            Unk7F061F18(3, 0x55, -lbl_801958D4, -lbl_801958D4);
            Unk7F061F18(3, 0x3F, -lbl_801958D4, lbl_801958D4);
        }
        if (lbl_801958D8 != 0) {
            Unk7F0620B0(3, 0, 0);
            Unk7F061F18(2, 0x7F, lbl_801958DC, 0.0f);
            Unk7F061F18(2, 0x55, -lbl_801958DC, -lbl_801958DC);
            Unk7F061F18(2, 0x3F, -lbl_801958DC, lbl_801958DC);
        }
        if (lbl_801958E0 != 0) {
            Unk7F0620B0(2, 0, 0);
            Unk7F061F18(1, 0x7F, lbl_801958E4, 0.0f);
            Unk7F061F18(1, 0x55, -lbl_801958E4, -lbl_801958E4);
            Unk7F061F18(1, 0x3F, -lbl_801958E4, lbl_801958E4);
        }
        Unk7F0620B0(1, 1, 0);
        Unk8003DFD0(1, 1, 0, 0xF);
        Unk8003C60C(lbl_80125740, lbl_801257E0, 0);
        Unk7F061F68(0, 0, 0xF0, (TINT)(m_iHeight * 0.5f), 0xFF, 0.0f, 0.0f);
        Unk8003C60C(lbl_80125760, lbl_801257F0, 0);
        Unk7F061F68(0xF0, 0, 0xF0, (TINT)(m_iHeight * 0.5f), 0xFF, 0.0f, 0.0f);
        Unk8003C788(m_aObjects[1], 0);
        Unk8003DFD0(1, 1, 1, 0xF);
        Unk7F061F68(0, 0, 0x280, m_iHeight, 0xFF, 0.0f, 0.0f);
        Unk8003CBD0(lbl_80197354);
        TOrderTable::Unk7F2B30F8();
    }
}

void TUnk7F0613D4::Unk06()
{
}

void TUnk7F0613D4::Unk7F061CC8()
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
    Unk8003E4B8(reinterpret_cast<TUnk30 *>(aIdentity), 0);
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

void TUnk7F0613D4::Unk7F061F18(TINT a_iIndex, TUINT8 a_ucAlpha, TFLOAT a_fU, TFLOAT a_fV)
{
    Unk7F061F68(m_aiX[a_iIndex], m_aiY[a_iIndex], m_aiWidth[a_iIndex], m_aiHeight[a_iIndex], a_ucAlpha, a_fU, a_fV);
}

void TUnk7F0613D4::Unk7F061F68(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TINT a_iAlpha, TFLOAT a_fU, TFLOAT a_fV)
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
    GXFIFO *pFIFO = reinterpret_cast<GXFIFO *>(0xCC000000);
#define GX_VERTEX(X, Y, U, V) \
    *reinterpret_cast<volatile TINT16 *>(&pFIFO->m_oData) = X; \
    *reinterpret_cast<volatile TINT16 *>(&pFIFO->m_oData) = Y; \
    *reinterpret_cast<volatile TINT16 *>(&pFIFO->m_oData) = 0; \
    *reinterpret_cast<volatile signed char *>(&pFIFO->m_oData) = -1; \
    *reinterpret_cast<volatile signed char *>(&pFIFO->m_oData) = -1; \
    *reinterpret_cast<volatile signed char *>(&pFIFO->m_oData) = -1; \
    *reinterpret_cast<volatile TUINT8 *>(&pFIFO->m_oData) = uiAlpha; \
    pFIFO->m_oData.m_fValue = U; \
    pFIFO->m_oData.m_fValue = V;
    GX_VERTEX(iLeft, iTop, a_fU, a_fV)
    GX_VERTEX(iRight, iTop, fU2, a_fV)
    GX_VERTEX(iRight, iBottom, fU2, fV2)
    GX_VERTEX(iLeft, iBottom, a_fU, fV2)
#undef GX_VERTEX
}

void TUnk7F0613D4::Unk7F0620B0(TINT a_iIndex, TINT a_iObject, TINT a_iMode)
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
    Unk8003B8C4(m_iUnk530, 0);
    Unk8003A6FC();
    TUINT8 *pObject = &m_aObjects[a_iObject][0];
    Unk8003C1F4(pObject, m_iUnk530, iWidth, iHeight, iFormat, 0, 0, 0);
    Unk8003C488(pObject, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    Unk8003C788(pObject, 0);
}
