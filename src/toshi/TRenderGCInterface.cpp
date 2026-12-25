// Unit 0x7F2B9E7C-0x7F2BA68C: the GameCube renderer, TRenderGCInterface
// (include/toshi/TRenderGCInterface.h).

#include <new>
#include "toshi/TRenderGCInterface.h"
#include "toshi/TViewport.h"
// The original's .rodata has "" and "[ERROR] %s is to long..." after
// "bad_alloc" (the "" hides in the padding): TRenderName.h's inline SetName
// writes them. Including it puts our vtable and class name at the same
// offsets.
#include "toshi/TRenderName.h"
#include "dolphin/gx.h"

// Helpers in other units, called directly by the renderer's code. Their
// names are addresses because no Toshi decompilation gives them one.
extern void Unk80041DFC(void) __asm__("fn_80041DFC");
extern void Unk80041F0C(void) __asm__("fn_80041F0C");
extern TINT g_iClearScreen;

// The video start-up's state, with the render mode in it: other units use the
// mode's own label, g_oRenderMode.
struct AVideoState {
    TUINT8 m_aUnk00[0x14];
    GXRenderModeObj m_oRenderMode; // 0x14
};
extern AVideoState g_oVideoMode;

TDEFINE_CLASS(TRenderGCInterface, TRenderInterface, 0x10000, 16);

TRenderGCInterface::TRenderGCInterface()
    : m_p6B4(TNULL)
{
}

TRenderGCInterface::~TRenderGCInterface()
{
    Destroy();
}

TINT TRenderGCInterface::Create()
{
    if (TRenderInterface::Create() != 0) {
        m_p6B4 = new TTextureFactoryHAL();
        return 1;
    }
    return 0;
}

TINT TRenderGCInterface::Destroy()
{
    if (IsCreated() == 0)
        return 1;

    FlushDyingResources();
    DestroySystemResources();
    if (m_p6B4 != TNULL)
        m_p6B4->Destruct(3);
    m_p6B4 = TNULL;
    DestroyDisplay();
    return TRenderInterface::Destroy();
}

TUnk7F2B0E04 *TRenderGCInterface::CreateUnknown(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    return TNULL;
}

TINT TRenderGCInterface::CreateDisplay(const DisplayParams *a_pParams)
{
    m_oMode6A0.m_uiHeight = g_oVideoMode.m_oRenderMode.xfbHeight;
    m_oMode6A0.m_uiWidth = g_oVideoMode.m_oRenderMode.fbWidth;
    m_bDisplayCreated = TTRUE;
    return 1;
}

TINT TRenderGCInterface::DestroyDisplay()
{
    if (IsDisplayCreated() == 0)
        return 1;
    return TRenderInterface::DestroyDisplay();
}

TINT TRenderGCInterface::Update(TFLOAT a_fDeltaTime)
{
    TRenderInterface::Update(a_fDeltaTime);
    return 1;
}

void TRenderGCInterface::WaitForDrawDone() { GXDrawDone(); }

TINT TRenderGCInterface::BeginScene()
{
    if (TRenderInterface::BeginScene() == 1) {
        m_bInScene = TTRUE;
        g_iClearScreen = 1;

        TBeginSceneEvent oData;

        m_BeginSceneEmitter.Throw(&oData);
        Unk80041DFC();
    }
    return 1;
}

TINT TRenderGCInterface::EndScene()
{
    TEndSceneEvent oData;

    m_EndSceneEmitter.Throw(&oData);
    Unk80041F0C();
    m_bInScene = TFALSE;
    TRenderInterface::EndScene();
    return 1;
}

TRenderDevice *TRenderGCInterface::GetCurrentDevice() { return TNULL; }

TRenderDisplayMode *TRenderGCInterface::GetCurrentDisplayParams() { return (TRenderDisplayMode *)&m_oMode6A0; }

void *TRenderGCInterface::CreateCapture() { return new TRenderCaptureGC; }

void TRenderGCInterface::DestroyCapture(void *a_pCapture)
{
    TRenderCaptureGC *pCapture = (TRenderCaptureGC *)a_pCapture;
    pCapture->Unk02(pCapture);
    delete pCapture;
}

TRenderContext *TRenderGCInterface::CreateRenderContext() { return new TRenderContextGC(this); }

void TRenderGCInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
    TRenderInterface::ConnectDefaultViewportHandlers(a_pViewport);
}

TModel *TRenderGCInterface::CreateModel(const TCHAR *a_szName, TINT a_iLoad)
{
    TModelHAL *p = new TModelHAL();
    if (p != TNULL && p->Create(a_szName, a_iLoad) == 0) {
        p->Delete();
        return TNULL;
    }
    return p;
}

TModel *TRenderGCInterface::CreateModel2(void *a_pTMD, TINT a_iLoad)
{
    TModelHAL *p = new TModelHAL();
    TModelHAL *pResult = p;
    if (p->Create((TTMD *)a_pTMD, a_iLoad) == 0) {
        p->Delete();
        pResult = TNULL;
    }
    return pResult;
}

TModel *TRenderGCInterface::CreateModelTRB(const TCHAR *a_szName, TINT a_iLoad)
{
    TModelHAL *p = new TModelHAL();
    TModelHAL *pResult = p;
    if (p->CreateTRB(a_szName, a_iLoad) == 0) {
        p->Delete();
        pResult = TNULL;
    }
    return pResult;
}

void TRenderGCInterface::CreateDebugText() {}

void TRenderGCInterface::DestroyDebugText() {}

void MakeGXMatrix(TGXMatrix *a_pOut, const TMatrix44 *a_pMatrix)
{
    for (TINT i = 0; i <= 2; i++) {
        for (TINT j = 0; j < 4; j++)
            *((TFLOAT *)a_pOut + i * 4 + j) = *((const TFLOAT *)a_pMatrix + i + j * 4);
    }
    a_pOut->m_af[1][0] = -a_pOut->m_af[1][0];
    a_pOut->m_af[1][1] = -a_pOut->m_af[1][1];
    a_pOut->m_af[1][2] = -a_pOut->m_af[1][2];
    a_pOut->m_af[1][3] = -a_pOut->m_af[1][3];
    a_pOut->m_af[2][0] = -a_pOut->m_af[2][0];
    a_pOut->m_af[2][1] = -a_pOut->m_af[2][1];
    a_pOut->m_af[2][2] = -a_pOut->m_af[2][2];
    a_pOut->m_af[2][3] = -a_pOut->m_af[2][3];

}
void TRenderGCInterface::FlushOrderTables()
{
    TGenericDList::TNode *pNode = m_oOrderTables.Begin();
    TGenericDList::TNode *pEnd = m_oOrderTables.End();

    if (pNode != pEnd) {
        do {
            static_cast<TOrderTable *>(pNode)->Flush();
            pNode = pNode->m_pNext;
        } while (pNode != pEnd);
    }
}
