#ifndef TOSHI_TRENDERGCINTERFACE_H
#define TOSHI_TRENDERGCINTERFACE_H

#include "toshi/TRenderInterface.h"
#include "toshi/TDList.h"
#include "toshi/TOrderTable.h"
#include "toshi/TEvent.h"
#include "toshi/TBeginSceneEvent.h"
#include "toshi/TEndSceneEvent.h"

// The GameCube renderer: the concrete TRenderInterface. Its constructor calls
// the abstract renderer's constructor and then fills the last
// 0x20 bytes of the 0x6C0-byte object. The code is in
// src/toshi/TRenderGCInterface.cpp.

// The two 16-bit video mode values the renderer reads at TRenderGCInterface::CreateDisplay.
struct AVideoModeView {
    TUINT8 m_aUnk00[0x18];
    TUINT16 m_uFrameBufferWidth;
    TUINT8 m_aUnk1A[2];
    TUINT16 m_uFrameBufferHeight;
};
extern AVideoModeView g_oVideoMode;

// A 0xC-byte object made by TRenderGCInterface::Create and released by TRenderGCInterface::Destroy.
class TTextureFactoryHAL {
public:
    TTextureFactoryHAL();
    void Destruct(TINT a_iFlag);
    class TTextureResourceHAL *CreateTexture(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                                    TUINT a_ui5, void *a_p6, void *a_p7, void *a_p8);

    TUINT8 *m_pUnk00; // 0x0
    class TTextureResourceHAL *m_pUnk04; // 0x4
    class TTextureResourceHAL *m_pDefaultTexture; // 0x8

    static TTextureFactoryHAL *ms_pSingleton __asm__("g_pTextureFactory");
};

class TRenderCaptureGC {
public:
    TRenderCaptureGC() __asm__("fn_7F2BD170");

    TUINT8 m_aUnk00[0x1C];
};

// The 0xE0-byte object made by the three model factories. Its vtable pointer
// is at 0xDC, after 0xDC bytes of data from an earlier base class.
class TStubBaseDC {
public:
    TUINT8 m_aUnk00[0xDC];
};

class TModelGCView : public TStubBaseDC {
public:
    TModelGCView() __asm__("fn_7F2BCCAC");

    virtual TBOOL Unk00(TINT a_i1, TINT a_i2);
    virtual TBOOL Unk01(TINT a_i1, TINT a_i2);
    virtual void Unk02();

    TBOOL Unk7F2BCE00(TINT a_i1, TINT a_i2) __asm__("fn_7F2BCE00");
};

// The object TRenderGCInterface::DestroyCapture releases: its vtable pointer is at 0.
class TRenderCaptureView {
public:
    virtual void Unk00(TINT a_iFlag);
    virtual void Unk01();
    virtual void Unk02(void *a_pUnk);
};

// The 0x20 bytes at the end of the renderer: five words, then a pointer and
// the intrusive list of things released by TRenderGCInterface::FlushOrderTables.
struct TRenderGCMode {
    TRenderGCMode() : m_uiWidth(0x280), m_uiHeight(0x1E0), m_uiColourDepth(0x20), m_uiDepthFormat(0), m_bWindowed(1) {}

    TUINT32 m_uiWidth; // 0x280 by default
    TUINT32 m_uiHeight; // 0x1E0 by default
    TUINT32 m_uiColourDepth; // 0x20 by default
    TUINT32 m_uiDepthFormat; // 0 by default
    TUINT32 m_bWindowed; // 1 by default
};

class TRenderGCInterface : public TRenderInterface {
    TDECLARE_CLASS();

public:
    TRenderGCInterface();
    virtual ~TRenderGCInterface();

    virtual TINT CreateDisplay(const DisplayParams *a_pParams);
    virtual TINT DestroyDisplay();
    virtual TINT Update(TFLOAT a_fDeltaTime);
    virtual TINT BeginScene();
    virtual TINT EndScene();
    virtual TRenderDevice *GetCurrentDevice();
    virtual TRenderDisplayMode *GetCurrentDisplayParams();
    virtual TINT Create();
    virtual TINT Destroy();
    virtual TRenderContext *CreateRenderContext();
    virtual void *CreateCapture();
    virtual void DestroyCapture(void *a_pCapture);
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport);
    virtual TUnk7F2B0E04 *CreateUnknown(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3);
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk);
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk);
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk);
    virtual void CreateDebugText();
    virtual void DestroyDebugText();

    void Unk8003A67C() __asm__("fn_8003A67C");
    void Unk7F2BA138();
    // Flushes every order table (OpenBarnyard's FlushOrderTables).
    void FlushOrderTables();

    TRenderGCMode m_oMode6A0;    // 0x6A0
    TTextureFactoryHAL *m_p6B4;        // 0x6B4
    TPriList<TOrderTable> m_oOrderTables; // 0x6B8
};

#endif
