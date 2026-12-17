// Unit 0x7F2B44F8-0x7F2B5844: the renderer's dither tables: TUnk7F2B45F4, an
// 0xA4-byte texture-like object, and TUnk7F2B5658, which allocates them
// (include/toshi/TUnk7F2B45F4.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TVertexFactoryResource.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TUnk7F2B38EC.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TUnk7F2B45F4.h"
#include "toshi/TUtil.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "dolphin/gx.h"

// DMA and the GX calls this unit makes; address names, as no Toshi
// decompilation gives them one.
extern TUnk7F2B5658 *lbl_80196130 __asm__("lbl_80196130");

void TUnk7F2B45F4::Unk7F2B44F8(TINT a_iFlag)
{
    if (!(m_uiFlags & 0x08000000)) {
        if (m_pData)
            TFree(m_pData);
        if (m_pUnk64)
            TFree(m_pUnk64);
        if (m_pUnk68)
            TFree(m_pUnk68);
    }
    if (a_iFlag & 1)
        TFree(this);
}

void TUnk7F2B45F4::Unk7F2B4570()
{
    if (this)
        Unk7F2B44F8(3);
}

void TUnk7F2B45F4::Unk7F2B459C(TUINT a_ui0, TUINT a_ui1)
{
    m_uiUnk78 = a_ui0;
    m_uiUnk7C = a_ui1;
    Unk7F2B484C();
}

void TUnk7F2B45F4::Unk7F2B45C8(TUINT a_ui0, TUINT a_ui1)
{
    m_uiUnk84 = a_ui0;
    m_uiUnk88 = a_ui1;
    Unk7F2B484C();
}

TUnk7F2B45F4::TUnk7F2B45F4(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4, TUINT a_ui5,
                            void *a_pData, void *a_pUnk0, void *a_pUnk1)
{
    TUINT32 uiFlags = a_ui4;
    m_iUnk74 = a_ui1;
    m_pData = TNULL;
    m_uiUnk60 = 0;
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_uiUnk6C = 0;
    m_iUnk70 = a_ui0;
    m_uiUnk80 = 0;
    m_uiUnk78 = 1;
    m_uiUnk7C = 1;
    if ((TUINT)(a_ui0 - 8) <= 2U)
        uiFlags |= 0x20000000;
    if (a_ui5 != 0)
        uiFlags |= 0x10000000;
    m_uiFlags = uiFlags | 0x80000000;
    m_auiSize98[0] = (TUINT16)a_ui2;
    m_auiSize98[1] = (TUINT16)a_ui3;
    m_uiUnk9C = a_ui5;
    m_uiUnk84 = 1;
    m_uiUnk88 = a_ui5 != 0 ? 3 : 1;
    m_fUnk8C = 0.0f;
    m_fUnk90 = (TFLOAT)(a_ui5 + 1);
    m_fUnk94 = 0.0f;

    TUINT uiBytes = Unk7F2B499C(a_ui0);
    TUINT uiW = a_ui2, uiH = a_ui3;
    Unk7F2B4A44(&uiW, &uiH, uiBytes);
    TUINT uiSize = (uiW * uiH * uiBytes) >> 3;
    {
        TUINT16 uiMipW = m_auiSize98[0];
        TUINT16 uiMipH = m_auiSize98[1];
        for (TUINT i = 0; i < a_ui5; i++) {
            uiMipW >>= 1;
            uiMipH >>= 1;
            uiW = uiMipW;
            uiH = uiMipH;
            Unk7F2B4A44(&uiW, &uiH, uiBytes);
            uiSize += (uiW * uiH * uiBytes) >> 3;
        }
    }
    m_uiSize = uiSize;
    if (a_pData == TNULL) {
        m_pData = (TUINT8 *)TMemalign(0x20, uiSize, TNULL);
    } else {
        m_pData = (TUINT8 *)a_pData;
        m_uiFlags |= 0x08000000;
        if (m_uiFlags & 0x20000000) {
            m_pUnk64 = a_pUnk0;
            m_pUnk68 = a_pUnk1;
            switch ((TINT)m_iUnk70) {
                case 8: m_uiUnk6C = 0x10; break;
                case 9: m_uiUnk6C = 0x100; break;
                case 10: m_uiUnk6C = 0x4000; break;
            }
        }
        if (m_uiFlags & 4)
            Unk7F2B4DB8();
        Unk80015714(m_pData, m_uiSize);
    }
    Unk7F2B484C();
}

void TUnk7F2B45F4::Unk7F2B484C()
{
    TUINT32 uiFlags = m_uiFlags;
    if (!(uiFlags & 0x20000000)) {
        Unk8003C1F4(this, m_pData, m_auiSize98[0], m_auiSize98[1], m_iUnk70, m_uiUnk78, m_uiUnk7C,
                    (uiFlags >> 28) & 1);
    } else if (uiFlags & 0x10) {
        Unk8003C7DC(m_aObj48, m_pUnk64, 0, m_uiUnk6C);
        Unk8003C7DC(m_aObj54, m_pUnk68, 0, m_uiUnk6C);
        Unk8003C440(m_aObj00, m_pData, m_auiSize98[0], m_auiSize98[1], 9, m_uiUnk78, m_uiUnk7C, 0, 0);
        Unk8003C440(m_aObj20, m_pData, m_auiSize98[0], m_auiSize98[1], 9, m_uiUnk78, m_uiUnk7C, 0, 1);
    } else {
        Unk8003C440(m_aObj00, m_pData, m_auiSize98[0], m_auiSize98[1], m_iUnk70, m_uiUnk78, m_uiUnk7C,
                    (uiFlags >> 28) & 1, m_uiUnk60);
        Unk8003C7DC(m_aObj48, m_pUnk64, m_iUnk74, m_uiUnk6C);
    }
    TUINT32 uiFlags2 = m_uiFlags;
    Unk8003C488(this, m_uiUnk88, m_uiUnk84, m_fUnk8C, m_fUnk90, m_fUnk94, uiFlags2 & 1, (uiFlags2 >> 1) & 1,
                m_uiUnk80);
}

TUINT TUnk7F2B45F4::Unk7F2B499C(TINT a_uiFormat) const
{
    switch (a_uiFormat) {
        case 0: case 8: case 14: return 4;
        case 1: case 2: case 9: case 17: return 8;
        case 3: case 4: case 5: case 10: case 19: return 16;
        case 6: case 22: return 32;
        default: return 0;
    }
}

void TUnk7F2B45F4::Unk7F2B4A44(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType)
{
    switch (a_uiType) {
        case 16:
        case 32:
            *a_pW = (*a_pW + 3) & ~3;
            *a_pH = (*a_pH + 3) & ~3;
            break;
        case 8:
            *a_pW = (*a_pW + 7) & ~7;
            *a_pH = (*a_pH + 3) & ~3;
            break;
        case 4:
            *a_pW = (*a_pW + 7) & ~7;
            *a_pH = (*a_pH + 7) & ~7;
            break;
    }
}

void TUnk7F2B45F4::Unk7F2B4AC8(TINT a_iUnk0, TINT a_iUnk1)
{
    Unk8003DC70(1);
    Unk8003D93C(0, 0, 0);
    Unk8003D93C(1, 0, 0);
    TUINT32 uiFlags = m_uiFlags;
    if (uiFlags & 0x20000000) {
        if (uiFlags & 0x10) {
            Unk8003C814(m_aObj48, m_uiUnk60);
            Unk8003C814(m_aObj54, 1);
        } else {
            Unk8003C814(m_aObj48, m_uiUnk60);
        }
    }
    if (m_uiFlags & 0x10) {
        Unk8003C788(this, a_iUnk0);
        Unk8003C788(m_aObj20, 1);
        Unk7F2B4B9C(a_iUnk1);
        return;
    }
    Unk8003C788(this, a_iUnk0);
}

void TUnk7F2B45F4::Unk7F2B4B9C(TUINT a_ui0)
{
    GXColor aColor0 = {0xFF, 0xFF, 0, 0};
    GXColor aColor1 = {0, 0, 0xFF, 0xFF};
    Unk8003DC70(2);
    Unk8003D984(1, 0, 3, 3, 3);
    Unk8003D984(2, 2, 2, 2, 3);
    Unk8003D93C(0, 0, 1);
    Unk8003D93C(1, 0, 2);
    Unk8003D824(3, aColor0);
    Unk8003D824(2, aColor1);
    Unk8003D6CC(0, 0xF, 8, 6, 0xF);
    Unk8003D754(0, 0, 0, 0, 0, 0);
    Unk8003DAD4(0, 0, 0, 4);
    Unk8003D6CC(1, 0xF, 8, 4, 0);
    Unk8003D754(1, 0, 0, 0, 1, 0);
    Unk8003D710(1, 7, 6, 4, 7);
    Unk8003D7BC(1, 0, 0, 0, 1, 0);
    Unk8003DAD4(1, 0, 1, 4);
    if (a_ui0 == 0) {
        Unk8003DC70(3);
        Unk8003D6CC(2, 0xF, 0xA, 0, 0xF);
        Unk8003D754(2, 0, 0, 0, 1, 0);
        Unk8003D710(2, 7, 5, 0, 7);
        Unk8003D7BC(2, 0, 0, 0, 1, 0);
        Unk8003DAD4(2, 0, 0, 4);
    }
}

void TUnk7F2B45F4::Unk7F2B4DB8()
{
    TUINT16 uiW = m_auiSize98[0];
    TUINT16 uiH = m_auiSize98[1];
    TINT uiBytes = (TINT)Unk7F2B499C(m_iUnk70);
    // The levels are addressed with integers, not pointers.
    TUINT32 uiSrc = (TUINT32)m_pData;
    TUINT32 uiDst = uiSrc + ((((TINT)(m_auiSize98[0] * m_auiSize98[1] * uiBytes) >> 3) + 0x1F) & ~0x1F);
    TINT uiLevel = 0;

    while (uiLevel < (TINT)m_uiUnk9C) {
        uiW >>= 1;
        uiH >>= 1;
        TINT uiDstPos = 0;
        TINT uiY = 0;
        while (uiY < m_auiSize98[1]) {
            TINT uiX = 0;
            while (uiX < m_auiSize98[0]) {
                TINT uiSrcPos = uiX + uiY * m_auiSize98[0];
                switch (uiBytes) {
                    case 32:
                        *(TUINT32 *)(uiDst + uiDstPos * 4) = *(TUINT32 *)(uiSrc + uiSrcPos * 4);
                        break;
                    case 16:
                        *(TUINT16 *)(uiDst + uiDstPos * 2) = *(TUINT16 *)(uiSrc + uiSrcPos * 2);
                        break;
                    case 8:
                        *(TUINT8 *)(uiDst + uiDstPos) = *(TUINT8 *)(uiSrc + uiSrcPos);
                        break;
                    case 4: {
                        TINT uiSrcPos2 = (uiX >> 1) + (uiY >> 1) * m_auiSize98[0];
                        if (uiDstPos & 1)
                            *(TUINT8 *)(uiDst + (uiDstPos >> 1)) =
                                (TUINT8)(*(TUINT8 *)(uiDst + (uiDstPos >> 1)) | ((*(TUINT8 *)(uiSrc + uiSrcPos2) & 0xF) << 4));
                        else
                            *(TUINT8 *)(uiDst + (uiDstPos >> 1)) = (TUINT8)(*(TUINT8 *)(uiSrc + uiSrcPos2) & 0xF);
                        break;
                    }
                }

                uiDstPos++;
                uiX += 1 << (uiLevel + 1);
            }
            uiY += 1 << (uiLevel + 1);
        }
        uiLevel++;
        uiDst += ((((TINT)(uiW * uiH * uiBytes) >> 3) + 0x1F) & ~0x1F);
    }
}

void TUnk7F2B45F4::Unk7F2B4F88()
{
    switch ((TINT)m_iUnk70) {
        case 0:
        case 8:
        case 14:
            Unk7F2B5044();
            break;
        case 1:
        case 2:
        case 9:
        case 17:
            Unk7F2B5154();
            break;
        case 3:
        case 4:
        case 5:
        case 10:
        case 19:
            Unk7F2B5278();
            break;
        case 6:
        case 22:
            Unk7F2B5388();
            break;
    }
}

void TUnk7F2B45F4::Unk7F2B5044()
{
    TUINT8 aLocal[0x800];
    TUINT8 *pDst = m_pData;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 8) {
            TUtil::MemCopy(aLocal, m_pData + ((uiW * uiRow) >> 1), (uiW * 8) >> 1);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                TUINT8 *pSrc = (TUINT8 *)((uiX >> 1) + (TUINT)aLocal);
                for (TUINT i = 0; i < 8; i++) {
                    pDst[0] = pSrc[0];
                    pDst[1] = pSrc[1];
                    pDst[2] = pSrc[2];
                    pDst[3] = pSrc[3];
                    pSrc += (TUINT16)(uiW >> 1);
                    pDst += 4;
                }
            }
        }
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
    }
}

void TUnk7F2B45F4::Unk7F2B5154()
{
    TUINT8 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow, uiW * 4);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                for (TINT i = 0; i < 4; i++) {
                    // Row i of the 8x4 block. Indexed from aLocal each row
                    // (the loop pass makes the walking pointer and sets it
                    // up after the uiX + 8 the global CSE hoists, which
                    // decides their order).
                    TUINT8 *pLine = &aLocal[i * uiW + uiX];
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[1];
                    pDst[2] = pLine[2];
                    pDst[3] = pLine[3];
                    pDst[4] = pLine[4];
                    pDst[5] = pLine[5];
                    pDst[6] = pLine[6];
                    pDst[7] = pLine[7];
                    pDst += 8;
                }
            }
        }
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = pDst;
    }
}

// Declared C style at the top: the order of the declarations gives the
// pseudo registers' order, and with it which saved registers the halved
// sizes and the destination get.
void TUnk7F2B45F4::Unk7F2B5278()
{
    TINT iLevel;
    TUINT uiRow;
    TUINT uiX;
    TINT i;
    TUINT16 aLocal[0x1000];
    TUINT8 *pSrc = m_pData;
    TUINT16 *pDst = (TUINT16 *)pSrc;
    TUINT16 *pLine;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
        for (uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 2, uiW * 8);
            for (uiX = 0; uiX < uiW; uiX += 4) {
                for (i = 0; i < 4; i++) {
                    pLine = &aLocal[i * uiW + uiX];
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[1];
                    pDst[2] = pLine[2];
                    pDst[3] = pLine[3];
                    pDst += 4;
                }
            }
        }
        pDst = (TUINT16 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = (TUINT8 *)pDst;
    }
}

void TUnk7F2B45F4::Unk7F2B5388()
{
    TUINT16 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT16 *pDst = (TUINT16 *)pSrc;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 4, uiW * 0x10);
            for (TUINT uiX = 0; uiX < uiW; uiX += 4) {
                TUINT16 *pLine = (TUINT16 *)((uiX << 2) + (TUINT)aLocal);
                for (TINT i = 0; i < 4; i++) {
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[2];
                    pDst[2] = pLine[4];
                    pDst[3] = pLine[6];
                    pDst[0x10] = pLine[1];
                    pDst[0x11] = pLine[3];
                    pDst[0x12] = pLine[5];
                    pDst[0x13] = pLine[7];
                    pLine += uiW * 2;
                    pDst += 4;
                }
                pDst += 0x10;
            }
        }
        pDst = (TUINT16 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = (TUINT8 *)pDst;
    }
}

void *TUnk7F2B45F4::Unk7F2B54BC()
{
    Unk800156E8(m_pData, m_uiSize);
    m_uiFlags = (m_uiFlags | 0x40000000) & 0x7FFFFFFF;
    return m_pData;
}

void TUnk7F2B45F4::Unk7F2B5504(void *a_pOut)
{
    TUINT32 *pOut = (TUINT32 *)a_pOut;
    TINT iBytes = (TINT)Unk7F2B499C(m_iUnk70);
    pOut[0] = (TUINT32)Unk7F2B54BC();
    pOut[1] = m_uiUnk9C;
    for (TUINT i = m_uiUnk9C; i <= 5; i++)
        pOut[i + 2] = 0;
    TUINT32 uiPtr = pOut[0] + (((TINT)(m_auiSize98[0] * m_auiSize98[1] * iBytes) >> 3) + 0x1F & ~0x1F);
    TUINT16 uiW = m_auiSize98[0];
    TUINT16 uiH = m_auiSize98[1];
    for (TINT i = 0; i < (TINT)m_uiUnk9C; i++) {
        uiW >>= 1;
        uiH >>= 1;
        pOut[i + 2] = uiPtr;
        uiPtr += (((TINT)(uiW * uiH * iBytes) >> 3) + 0x1F) & ~0x1F;
    }
}

void TUnk7F2B45F4::Unk7F2B55F4()
{
    m_uiFlags = (m_uiFlags & 0xBFFFFFFF) | 0x80000000;
    if (m_uiFlags & 4)
        Unk7F2B4DB8();
    if (!(m_uiFlags & 8))
        Unk7F2B4F88();
    Unk80015714(m_pData, m_uiSize);
}

TUnk7F2B5658::TUnk7F2B5658()
{
    lbl_80196130 = this;
    m_pUnk04 = Unk7F2B57C0(4, 1, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    m_pUnk08 = Unk7F2B57C0(4, 1, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    TUINT16 *p0 = (TUINT16 *)m_pUnk04->Unk7F2B54BC();
    TUINT16 *p1 = (TUINT16 *)m_pUnk08->Unk7F2B54BC();
    TUINT16 uiColor0 = 0xFFFF;
    TUINT16 uiColor1 = 0xF81F;
    TUINT16 uiColor2 = 0x4008;
    for (TINT i = 0; i < 8; i++) {
        for (TUINT j = 0; j < 8; j++) {
            *p0 = uiColor0;
            if ((i & 1) != (j & 1))
                *p1 = uiColor1;
            else
                *p1 = uiColor2;
            p0++;
            p1++;
        }
    }
    m_pUnk04->Unk7F2B55F4();
    m_pUnk08->Unk7F2B55F4();
    m_pUnk08->Unk7F2B45C8(0, 0);
    m_pUnk04->Unk7F2B45C8(0, 0);
}

void TUnk7F2B5658::Unk7F2B5790(TINT a_iFlag)
{
    lbl_80196130 = TNULL;
    if (a_iFlag & 1)
        TFree(this);
}

TUnk7F2B45F4 *TUnk7F2B5658::Unk7F2B57C0(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                                          TUINT a_ui5, void *a_p6, void *a_p7, void *a_p8)
{
    return new TUnk7F2B45F4(a_ui0, a_ui1, a_ui2, a_ui3, a_ui4, a_ui5, a_p6, a_p7, a_p8);
}
