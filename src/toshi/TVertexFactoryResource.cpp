// Unit 0x7F2B38EC-0x7F2B5AB4: the GameCube TVertexFactoryResource
// (include/toshi/TVertexFactoryResource.h), the GX data buffers its pools use,
// the GameCube render context (TUnk7F2B3F60) and the renderer's dither tables
// (TUnk7F2B5658).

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

TDEFINE_CLASS(TVertexFactoryResource, TVertexFactoryResourceInterface, 0x10000, 4);

//
// The data buffers.
//

TUnk7F2B38EC::TUnk7F2B38EC()
{
    m_pNext = this;
    m_pPrev = this;
}

TUnk7F2B39D4::TUnk7F2B39D4(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
    m_uiUnk0C = 0;
    m_uiSize = uiSize;
    m_uiFlags = a_bFlag;
}

void TUnk7F2B38EC::Unk20() { return; }

void TUnk7F2B38EC::Unk28() {}

TUnk7F2B38EC::~TUnk7F2B38EC()
{
    m_pPrev->m_pNext = m_pNext;
    m_pNext->m_pPrev = m_pPrev;
    m_pNext = this;
    m_pPrev = this;
}

void TUnk7F2B38EC::Unk7F2B3968()
{
    TUINT8 *p = (TUINT8 *)Unk18();
    TUINT8 *pEnd = p + m_uiSize;
    while (p != pEnd) {
        *(long long *)p = 0;
        p += 8;
    }
}

TUnk7F2B39D4::~TUnk7F2B39D4() { TFree(m_pData); }

void *TUnk7F2B39D4::Unk08()
{
    if (m_uiFlags & 1)
        Unk7F2B3968();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TUnk7F2B39D4::Unk10()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    Unk80015714(m_pData, m_uiSize);
}

void *TUnk7F2B39D4::Unk18() { return m_pData; }

TUnk7F2B3B28::TUnk7F2B3B28(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    TUINT uiAlignment = a_uiAlignment;
    TUINT uiStride = (uiSize + uiAlignment - 1) & -uiAlignment;

    m_uiNumBuffers = 2;
    m_uiCurrent = 0;
    TUINT8 *pData = (TUINT8 *)TMemalign((uiAlignment + 0x1F) & ~0x1F, (uiStride << 1) + 0x1F & ~0x1F, TNULL);
    m_uiUnk0C = 0;
    m_uiSize = uiSize;
    m_uiFlags = a_bFlag;
    m_pData = pData;
    TUINT8 *p = pData;
    for (TINT i = 0; i < m_uiNumBuffers; i++) {
        m_aBuffers[i].m_pData = p;
        m_aBuffers[i].m_uiPad = 0;
        p += uiStride;
    }
}

TUnk7F2B3B28::~TUnk7F2B3B28() { TFree(m_pData); }

void *TUnk7F2B3B28::Unk08()
{
    m_uiCurrent++;
    if ((TINT)m_uiCurrent >= (TINT)m_uiNumBuffers)
        m_uiCurrent = 0;
    if (m_uiFlags & 1)
        Unk7F2B3968();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_aBuffers[m_uiCurrent].m_pData;
}

void TUnk7F2B3B28::Unk10()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    Unk80015714(m_pData, m_uiSize);
}

void *TUnk7F2B3B28::Unk18() { return m_aBuffers[m_uiCurrent].m_pData; }

void TUnk7F2B3B28::Unk20()
{
    if (this)
        delete this;
}

void TUnk7F2B3B28::Unk28()
{
    TUnk7F2B38EC::Unk28();
    m_aBuffers[m_uiCurrent].m_uiPad = m_uiUnk0C;
}

TUnk7F2B3DA0::TUnk7F2B3DA0(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_uiFlags = a_bFlag;
    m_uiUnk1C = a_uiAlignment;
    m_pData = TNULL;
    m_uiUnk0C = 0;
    m_uiUnk20 = 0;
    m_uiSize = uiSize;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
}

TUnk7F2B3DA0::~TUnk7F2B3DA0() { TFree(m_pData); }

void *TUnk7F2B3DA0::Unk08()
{
    if (m_uiFlags & 1)
        Unk7F2B3968();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TUnk7F2B3DA0::Unk10()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    Unk80015714(m_pData, m_uiSize);
}

void *TUnk7F2B3DA0::Unk18() { return m_pData; }

void TUnk7F2B3DA0::Unk20()
{
    if (this)
        delete this;
}

void TUnk7F2B3DA0::Unk28() { TUnk7F2B38EC::Unk28(); }

//
// TVertexFactoryResource.
//

TVertexFactoryResource::TVertexFactoryResource() {}

TVertexFactoryResource::~TVertexFactoryResource() {}

TBOOL TVertexFactoryResource::Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices,
                                     TUINT32 a_uiFlags)
{
    return TVertexFactoryResourceInterface::Create(a_pVertexFormat, a_uiMaxStaticVertices, a_uiFlags);
}

TVertexPoolResourceInterface *TVertexFactoryResource::CreatePoolResource(TUINT16 a_uiMaxStaticVertices,
                                                                         TUINT16 a_uiFlags)
{
    TVertexPoolResourceInterface *pPool = (TVertexPoolResourceInterface *)GetRenderer()->CreateResource(
        &TVertexPoolResource::ms_oClass, TNULL, this);
    pPool->Create(this, a_uiMaxStaticVertices, a_uiFlags);
    CreatePool(a_uiMaxStaticVertices, a_uiFlags);
    return pPool;
}

//
// The GameCube render context (the vtable slot 4 calls Update).
//

TUnk7F2B3F60::TUnk7F2B3F60(TRenderInterface *a_pRenderer) : TRenderContext(a_pRenderer) {}

TUnk7F2B3F60::~TUnk7F2B3F60() {}

void TUnk7F2B3F60::Update()
{
    if (IsDirty() == 1) {
        if (m_eCameraMode == 0) {
            Unk7F2B4038();
            Unk7F2B4158();
        } else {
            Unk7F2B42E4();
            Unk7F2B43C4();
        }
    }
    Unk7F2B44B4();
}

void TUnk7F2B3F60::Unk7F2B4038()
{
    TFLOAT fNear = m_ProjParams.m_fNearClip;
    TFLOAT fFar = m_ProjParams.m_fFarClip;
    TFLOAT fHeight = m_oParams.fHeight;
    TFLOAT fWidth = m_oParams.fWidth;
    TFLOAT fDiff = fNear - fFar;

    struct Header {
        TFLOAT m_af[6];
    } oHeader;
    oHeader.m_af[0] = m_ProjParams.m_Centre.x;
    oHeader.m_af[1] = m_ProjParams.m_Centre.y;
    oHeader.m_af[2] = m_ProjParams.m_Proj.x;
    oHeader.m_af[3] = m_ProjParams.m_Proj.y;
    oHeader.m_af[4] = fNear;
    oHeader.m_af[5] = fFar;

    TFLOAT a[16];
    a[0] = 2.0f * m_ProjParams.m_Proj.x / fWidth;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[3] = 0.0f;
    a[4] = 2.0f * m_ProjParams.m_Proj.y / fHeight;
    a[5] = 0.0f;
    a[6] = 0.0f;
    a[7] = fNear / fDiff;
    a[8] = 2.0f * m_ProjParams.m_Centre.x / fWidth - 1.0f;
    a[9] = fNear * fFar / fDiff;
    a[10] = -1.0f;
    a[11] = 0.0f;
    a[12] = 0.0f;
    a[13] = 2.0f * m_ProjParams.m_Centre.y / fHeight - 1.0f;
    a[14] = 0.0f;

    Unk7F292C28(m_aUnk3D0, a, fNear, m_ProjParams.m_Proj.y,
                m_ProjParams.m_Proj.x, m_ProjParams.m_Centre.x,
                &m_ProjParams, &oHeader);
}

void TUnk7F2B38EC::Unk7F2B3964() {}

void TUnk7F2B3F60::Unk7F2B4158()
{
    TVector4 v0, v1, v2, v3;
    TFLOAT fA = 1.0f / m_ProjParams.m_Proj.x;
    TFLOAT fB = 1.0f / m_ProjParams.m_Proj.y;
    TFLOAT fC = -m_ProjParams.m_Centre.x * fA;
    TFLOAT fD = -m_ProjParams.m_Centre.y * fB;
    TFLOAT fE = (m_oParams.fWidth - m_ProjParams.m_Centre.x) * fA;
    TFLOAT fF = (m_oParams.fHeight - m_ProjParams.m_Centre.y) * fB;

    v0.Set(fC, fD, 1.0f, 0.0f);
    v1.Set(fE, fD, 1.0f, 0.0f);
    v2.Set(fC, fF, 1.0f, 0.0f);
    v3.Set(fE, fF, 1.0f, 0.0f);

    TPlane *pPlanes = m_aFrustumPlanes;
    TVector4 oPlane;
    oPlane.CrossProduct(v0, v2);
    oPlane.AsVector3().Normalize();
    pPlanes[0].m_Normal.Set(oPlane.x, oPlane.y, oPlane.z);
    pPlanes[0].m_fDistance = oPlane.w;
    oPlane.CrossProduct(v3, v1);
    oPlane.AsVector3().Normalize();
    pPlanes[1].m_Normal.Set(oPlane.x, oPlane.y, oPlane.z);
    pPlanes[1].m_fDistance = oPlane.w;
    oPlane.CrossProduct(v1, v0);
    oPlane.AsVector3().Normalize();
    pPlanes[2].m_Normal.Set(oPlane.x, oPlane.y, oPlane.z);
    pPlanes[2].m_fDistance = oPlane.w;
    oPlane.CrossProduct(v2, v3);
    oPlane.AsVector3().Normalize();
    pPlanes[3].m_Normal.Set(oPlane.x, oPlane.y, oPlane.z);
    pPlanes[3].m_fDistance = oPlane.w;

    pPlanes[4].m_Normal.Set(0.0f, -m_ProjParams.m_fNearClip, -1.0f);
    pPlanes[4].m_fDistance = 0.0f;
    pPlanes[5].m_Normal.Set(0.0f, m_ProjParams.m_fFarClip, 1.0f);
    pPlanes[5].m_fDistance = 0.0f;
}

void TUnk7F2B3F60::Unk7F2B42E4()
{
    TFLOAT fNear = m_ProjParams.m_fNearClip;
    TFLOAT fFar = m_ProjParams.m_fFarClip;
    TFLOAT fDiff = fFar - fNear;
    TFLOAT fWidth = m_oParams.fWidth;
    TFLOAT fHeight = m_oParams.fHeight;
    TFLOAT a[0x12];
    a[0] = 2.0f * m_ProjParams.m_Proj.x / fWidth;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[3] = 0.0f;
    a[4] = 2.0f * m_ProjParams.m_Proj.y / fHeight;
    a[5] = 0.0f;
    a[6] = 0.0f;
    a[7] = 0.0f;
    a[8] = 2.0f * m_ProjParams.m_Centre.x / fWidth;
    a[9] = 0.0f;
    a[10] = 2.0f * m_ProjParams.m_Centre.y / fHeight;
    a[11] = 0.0f;
    a[12] = 0.0f;
    a[13] = -fFar / fDiff;
    a[14] = 0.0f;
    a[15] = -1.0f / fDiff;
    a[16] = 1.0f - fNear / fDiff;
    a[17] = fNear - 1.0f;
    Unk7F292C28(m_aUnk3D0, a, m_ProjParams.m_Proj.x,
                m_ProjParams.m_Proj.y, m_ProjParams.m_Centre.x,
                m_ProjParams.m_Centre.y, &m_ProjParams, a);
}

void TUnk7F2B3F60::Unk7F2B43C4()
{
    TPlane *pPlanes = m_aFrustumPlanes;
    TFLOAT fA = 1.0f / m_ProjParams.m_Proj.x;
    TFLOAT fB = 1.0f / m_ProjParams.m_Proj.y;
    TFLOAT fC = m_ProjParams.m_Centre.x;
    TFLOAT fD = m_ProjParams.m_Centre.y;
    TFLOAT fE = (m_oParams.fWidth - fC) * fA;
    TFLOAT fF = (m_oParams.fHeight - fD) * fB;
    pPlanes[0].m_Normal.Set(0.0f, 0.0f, fC * fA);
    pPlanes[0].m_fDistance = 0.0f;
    pPlanes[1].m_Normal.Set(0.0f, 0.0f, fE);
    pPlanes[1].m_fDistance = 0.0f;
    pPlanes[2].m_Normal.Set(0.0f, 0.0f, fD * fB);
    pPlanes[2].m_fDistance = 0.0f;
    pPlanes[3].m_Normal.Set(0.0f, 0.0f, fF);
    pPlanes[3].m_fDistance = 0.0f;
    pPlanes[4].m_Normal.Set(0.0f, 0.0f, -m_ProjParams.m_fNearClip);
    pPlanes[4].m_fDistance = 0.0f;
    pPlanes[5].m_Normal.Set(0.0f, 0.0f, m_ProjParams.m_fFarClip);
    pPlanes[5].m_fDistance = 0.0f;
}

void TUnk7F2B3F60::Unk7F2B44B4()
{
    if (m_eCameraMode == 0)
        Unk8003E340(m_aUnk3D0, 0);
    else
        Unk8003E340(m_aUnk3D0, 1);
}

//
// The dither tables' objects: an 0xA4-byte texture-like object allocated by
// TUnk7F2B5658::Unk7F2B57C0.
//

TUnk7F2B45F4::TUnk7F2B45F4(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4, TUINT a_ui5,
                            void *a_pData, void *a_pUnk0, void *a_pUnk1)
{
    TUINT32 uiFlags = a_ui4;
    m_iUnk74 = a_ui1;
    m_uiUnk80 = 0;
    m_pData = TNULL;
    m_uiUnk60 = 0;
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_uiUnk6C = 0;
    m_iUnk70 = a_ui0;
    m_uiUnk78 = 1;
    m_uiUnk7C = 1;
    if ((TUINT)(a_ui0 - 8) <= 2U)
        uiFlags |= 0x20000000;
    if (a_ui5 != 0)
        uiFlags |= 0x10000000;
    uiFlags |= 0x80000000;
    m_uiFlags = uiFlags;
    m_uiUnk98 = a_ui2;
    m_uiUnk9C = a_ui5;
    m_uiUnk84 = 1;
    m_uiUnk88 = a_ui5 != 0 ? 3 : 1;
    m_fUnk94 = 0.0f;
    m_fUnk90 = (TFLOAT)(a_ui5 + 1);
    m_fUnk8C = 0.0f;

    TUINT uiBytes = Unk7F2B499C(m_iUnk70);
    TUINT uiW = a_ui2, uiH = a_ui3;
    Unk7F2B4A44(&uiW, &uiH, uiBytes);
    TUINT uiSize = (uiW * uiH * uiBytes) >> 3;
    for (TUINT i = 0; i < a_ui5; i++) {
        uiW >>= 1;
        uiH >>= 1;
        Unk7F2B4A44(&uiW, &uiH, uiBytes);
        uiSize += (uiW * uiH * uiBytes) >> 3;
    }
    m_uiSize = uiSize;
    if (a_ui5 == 0) {
        m_pData = (TUINT8 *)TMemalign(0x20, uiSize, TNULL);
    } else {
        m_pData = (TUINT8 *)a_pData;
        m_uiFlags |= 0x08000000;
        m_pUnk64 = a_pUnk0;
        m_pUnk68 = a_pUnk1;
        switch (m_iUnk70) {
            case 8: m_uiUnk6C = 0x10; break;
            case 9: m_uiUnk6C = 0x100; break;
            case 10: m_uiUnk6C = 0x4000; break;
        }
        if (m_uiFlags & 4)
            Unk7F2B4DB8();
        Unk80015714(m_pData, m_uiSize);
    }
    Unk7F2B484C();
}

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
    this->Unk7F2B44F8(3);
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

void TUnk7F2B45F4::Unk7F2B484C()
{
    TUINT32 uiFlags = m_uiFlags;
    if (!(uiFlags & 0x20000000)) {
        Unk8003C1F4(this, m_pData, (TUINT16)m_uiUnk78, (TUINT16)m_uiUnk9C, m_iUnk70, m_uiUnk78, m_uiUnk7C,
                    (uiFlags >> 28) & 1);
    } else if (uiFlags & 0x10) {
        Unk8003C7DC(m_pUnk64, m_pUnk64, 0, m_uiUnk6C);
        Unk8003C7DC(m_aObj54, m_pUnk68, 0, m_uiUnk6C);
        TUINT32 uiZero = 0;
        Unk8003C440(m_aObj00, m_pData, (TUINT16)m_uiUnk78, (TUINT16)m_uiUnk9C, 9, m_uiUnk78, m_uiUnk7C, uiZero, uiZero);
        uiZero = 1;
        Unk8003C440(m_aObj20, m_pData, (TUINT16)m_uiUnk78, (TUINT16)m_uiUnk9C, 9, m_uiUnk78,
                    m_uiUnk7C, uiZero, uiZero);
    } else {
        Unk8003C440(m_aObj00, m_pData, (TUINT16)m_uiUnk78, (TUINT16)m_uiUnk9C, m_iUnk70, m_uiUnk78, m_uiUnk7C,
                    (uiFlags >> 28) & 1, m_uiUnk60);
        Unk8003C7DC(m_pUnk64, m_pUnk64, m_iUnk74, m_uiUnk6C);
    }
    TUINT32 uiFlags2 = m_uiFlags;
    Unk8003C488(this, m_uiUnk88, m_uiUnk84, uiFlags2 & 1, (uiFlags2 >> 1) & 1, m_uiUnk80, m_fUnk8C, m_fUnk90,
                m_fUnk94);
}

TUINT TUnk7F2B45F4::Unk7F2B499C(TINT a_uiFormat) const
{
    switch (a_uiFormat) {
        case 0: case 8: case 14: return 4;
        case 1: case 9: case 17: return 8;
        case 2: case 3: case 4: case 5: case 10: case 19: return 16;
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
    TUINT8 aColor0[4] = {0xFF, 0, 0, 0};
    TUINT8 aColor1[4] = {0, 0, 0, 0};
    aColor0[1] = 0xFF;
    aColor1[3] = 0xFF;
    aColor1[2] = 0xFF;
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

void *TUnk7F2B45F4::Unk7F2B54BC()
{
    Unk800156E8(m_pData, m_uiSize);
    m_uiFlags = (m_uiFlags | 0x40000000) & 0x7FFFFFFF;
    return m_pData;
}

void TUnk7F2B45F4::Unk7F2B5504(void *a_pOut)
{
    TUINT32 *pOut = (TUINT32 *)a_pOut;
    TUINT uiBytes = Unk7F2B499C(m_iUnk70);
    pOut[0] = (TUINT32)Unk7F2B54BC();
    pOut[1] = m_uiUnk9C;
    TUINT uiLevels = m_uiUnk9C;
    if (uiLevels <= 5) {
        TUINT32 *p = pOut + 2;
        while (uiLevels <= 5) {
            *p++ = 0;
            uiLevels++;
        }
    }
    TUINT uiW = (TUINT16)m_uiUnk78;
    TUINT uiH = (TUINT16)m_uiUnk9C;
    TUINT32 *pLevel = pOut + 2;
    TUINT32 uiPtr = pOut[0] + (((uiW * uiH * uiBytes) >> 3) + 0x1F & ~0x1F);
    for (TUINT i = 0; i < (TUINT)m_uiUnk9C; i++) {
        uiW >>= 1;
        uiH >>= 1;
        *pLevel++ = uiPtr;
        uiPtr += (((uiW * uiH * uiBytes) >> 3) + 0x1F) & ~0x1F;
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
    m_pUnk04 = Unk7F2B57C0(4, 1, 8, 8, 0, 0, TNULL, TNULL);
    m_pUnk08 = Unk7F2B57C0(4, 1, 8, 8, 0, 0, TNULL, TNULL);
    TUINT16 *p0 = (TUINT16 *)m_pUnk04->Unk7F2B54BC();
    TUINT16 *p1 = (TUINT16 *)m_pUnk08->Unk7F2B54BC();
    for (TUINT i = 0; i < 8; i++) {
        for (TUINT j = 0; j < 8; j++) {
            *p0++ = 0xFFFF;
            if ((i & 1) != (j & 1))
                *p1++ = 0xF81F;
            else
                *p1++ = 0x4008;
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
                                          TUINT a_ui5, void *a_p6, void *a_p7)
{
    TUnk7F2B45F4 *p = (TUnk7F2B45F4 *)TMalloc(0xA4, TNULL, TNULL, -1);
    return new (p) TUnk7F2B45F4(a_ui0, a_ui1, a_ui2, a_ui3, a_ui4, a_ui5, a_p6, a_p7, TNULL);
}

void TUnk7F2B45F4::Unk7F2B4DB8()
{
    TUINT uiBytes = Unk7F2B499C(m_iUnk70);
    TUINT16 uiW = (TUINT16)m_uiUnk78;
    TUINT16 uiH = (TUINT16)m_uiUnk9C;
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc + ((((TUINT)uiW * uiH * uiBytes) >> 3) + 0x1F & ~0x1F);
    TUINT uiLevel = 0;

    while (uiLevel < m_uiUnk9C) {
        TUINT uiYStep = 1 << (uiLevel + 1);
        TUINT uiXStep = 1 << (uiLevel + 1);
        uiW >>= 1;
        uiH >>= 1;
        TUINT uiY = 0;
        if (m_uiUnk9C > 0) {
            TUINT uiDstX = 0;
            TUINT uiDstY = 0;
            while (uiY < m_uiUnk9C) {
                TUINT uiX = 0;
                if ((TUINT)m_uiUnk78 > 0) {
                    while (uiX < (TUINT)m_uiUnk78) {
                        TUINT uiSrcIdx = uiY * m_uiUnk78 + uiX;
                        switch (uiBytes) {
                            case 4:
                                *(TUINT32 *)(pDst + uiDstX) = *(TUINT32 *)(pSrc + uiSrcIdx * 4);
                                break;
                            case 8:
                                *(TUINT16 *)(pDst + uiDstY) = *(TUINT16 *)(pSrc + uiSrcIdx * 2);
                                break;
                            case 16:
                                pDst[uiDstX / 2] = (TUINT8)((*(pSrc + uiSrcIdx) & 0xF) << 4) |
                                                                (*(pSrc + uiDstX / 2) & 0xF);
                                break;
                            case 32:
                                *(TUINT32 *)(pDst + uiDstX) = *(TUINT32 *)(pSrc + uiSrcIdx * 4);
                                break;
                        }
                        uiX += uiXStep;
                        uiDstX += 4;
                        uiDstY += 2;
                    }
                }
                uiY += uiYStep;
            }
        }
        uiLevel++;
        pDst += ((((TUINT)uiW * uiH * uiBytes) >> 3) + 0x1F) & ~0x1F;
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
        case 9:
        case 17:
            Unk7F2B5154();
            break;
        case 2:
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
    TUINT32 uiLevel = 0;
    TUINT8 *pDst = m_pData;
    TUINT uiW = (TUINT16)m_uiUnk78;
    TUINT uiH = (TUINT16)m_uiUnk9C;

    while (uiLevel <= m_uiUnk9C) {
        TUINT uiRow = 0;
        TUINT uiStride = uiW >> 1;
        while (uiRow < uiH) {
            TUtil::MemCopy(aLocal, m_pData + ((uiW * uiRow) >> 1), (uiW * 8) >> 1);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                TUINT8 *pSrc = aLocal + (uiX >> 1);
                for (TUINT i = 0; i < 8; i++) {
                    pDst[0] = pSrc[0];
                    pDst[1] = pSrc[1];
                    pDst[2] = pSrc[2];
                    pDst[3] = pSrc[3];
                    pSrc += uiStride;
                    pDst += 4;
                }
            }
            uiRow += 8;
        }
        uiLevel++;
        uiW >>= 1;
        uiH >>= 1;
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
    }
}

void TUnk7F2B45F4::Unk7F2B5154()
{
    TUINT8 aLocal[0x2000];
    TUINT32 uiLevel = 0;
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc;
    TUINT uiW = (TUINT16)m_uiUnk78;
    TUINT uiH = (TUINT16)m_uiUnk9C;

    while (uiLevel <= m_uiUnk9C) {
        TUINT uiRow = 0;
        while (uiRow < uiH) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow, uiW * 4);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                TUINT8 *pLine = aLocal + uiX;
                for (TUINT i = 0; i < 4; i++) {
                    for (TUINT j = 0; j < 8; j++)
                        pDst[j] = pLine[j];
                    pLine += uiW;
                    pDst += 8;
                }
            }
            uiRow += 4;
        }
        uiLevel++;
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiW >>= 1;
        uiH >>= 1;
        pSrc = pDst;
    }
}

void TUnk7F2B45F4::Unk7F2B5278()
{
    TUINT8 aLocal[0x2000];
    TUINT32 uiLevel = 0;
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc;
    TUINT uiW = (TUINT16)m_uiUnk78;
    TUINT uiH = (TUINT16)m_uiUnk9C;

    while (uiLevel <= m_uiUnk9C) {
        TUINT uiRow = 0;
        while (uiRow < uiH) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 2, uiW * 8);
            for (TUINT uiX = 0; uiX < uiW; uiX += 4) {
                TUINT8 *pLine = aLocal + uiX * 2;
                for (TUINT i = 0; i < 4; i++) {
                    for (TUINT j = 0; j < 8; j++)
                        pDst[j] = pLine[j];
                    pLine += uiW * 2;
                    pDst += 8;
                }
            }
            uiRow += 4;
        }
        uiLevel++;
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiW >>= 1;
        uiH >>= 1;
        pSrc = pDst;
    }
}

void TUnk7F2B45F4::Unk7F2B5388()
{
    TUINT8 aLocal[0x4000];
    TUINT32 uiLevel = 0;
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc;
    TUINT uiW = (TUINT16)m_uiUnk78;
    TUINT uiH = (TUINT16)m_uiUnk9C;

    while (uiLevel <= m_uiUnk9C) {
        TUINT uiRow = 0;
        while (uiRow < uiH) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 4, uiW * 0x10);
            for (TUINT uiX = 0; uiX < uiW; uiX += 4) {
                TUINT8 *pLine = aLocal + uiX * 4;
                for (TUINT i = 0; i < 4; i++) {
                    for (TUINT j = 0; j < 8; j++)
                        pDst[j] = pLine[j];
                    for (TUINT j = 0; j < 8; j++)
                        pDst[0x20 + j] = pLine[j + 8];
                    pLine += uiW * 4;
                    pDst += 8;
                }
                pDst += 0x20;
            }
            uiRow += 4;
        }
        uiLevel++;
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiW >>= 1;
        uiH >>= 1;
        pSrc = pDst;
    }
}
