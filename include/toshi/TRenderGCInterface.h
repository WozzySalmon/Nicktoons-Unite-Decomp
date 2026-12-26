#ifndef TOSHI_TRENDERGCINTERFACE_H
#define TOSHI_TRENDERGCINTERFACE_H

#include "toshi/TRenderInterface.h"
#include "toshi/TDList.h"
#include "toshi/TOrderTable.h"
#include "toshi/TEvent.h"
#include "toshi/TBeginSceneEvent.h"
#include "toshi/TEndSceneEvent.h"
#include "toshi/TModel.h"

// The GameCube renderer: the concrete TRenderInterface. Its constructor calls
// the abstract renderer's constructor and then fills the last
// 0x20 bytes of the 0x6C0-byte object. The code is in
// src/toshi/TRenderGCInterface.cpp.

// A 0xC-byte object made by TRenderGCInterface::Create and released by TRenderGCInterface::Destroy.
class TTextureFactoryHAL {
public:
    TTextureFactoryHAL();
    void Destruct(TINT a_iFlag);
    class TTextureResourceHAL *CreateTexture(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiFlags,
                                    TUINT a_uiNumMipLevels, void *a_pData, void *a_pPalette, void *a_pPalette2);

    TUINT8 *m_pUnk00; // 0x0
    class TTextureResourceHAL *m_pUnk04; // 0x4
    class TTextureResourceHAL *m_pDefaultTexture; // 0x8

    static TTextureFactoryHAL *ms_pSingleton;
};

// The renderer's screen capture (0x1C bytes; its code, up to 0x7F2BD260, isn't
// written yet). OpenJPOG's TRenderCapture has the virtual destructor first too.
class TRenderCapture {
public:
    virtual ~TRenderCapture();
    virtual void Unk01();
    // DestroyCapture passes the capture itself.
    virtual void Unk02(void *a_pCapture);
};

class TRenderCaptureGC : public TRenderCapture {
public:
    TRenderCaptureGC() __asm__("fn_7F2BD170");

    TUINT8 m_aUnk04[0x18];
};

// The GameCube's TModel (0xE0 bytes; its code, from fn_7F2BCCAC, isn't
// written yet).
class TModelHAL : public TModel {
public:
    TModelHAL() __asm__("fn_7F2BCCAC");

    virtual TBOOL Create(const TCHAR *a_szFileName, TBOOL a_bLoad);
    virtual TBOOL Create(TTMD *a_pTMD, TBOOL a_bLoad);
    virtual void Delete();
    virtual TBOOL LoadFromFile(const TCHAR *a_szFileName);
    virtual void Unload();
    virtual TBOOL GetUnknownFlag();

    TBOOL CreateTRB(const TCHAR *a_szFileName, TBOOL a_bLoad) __asm__("fn_7F2BCE00");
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
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iLoad);
    virtual TModel *CreateModel2(void *a_pTMD, TINT a_iLoad);
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iLoad);
    virtual void CreateDebugText();
    virtual void DestroyDebugText();

    void GXDrawDone() __asm__("GXDrawDone");
    void WaitForDrawDone();
    // Flushes every order table (OpenBarnyard's FlushOrderTables).
    void FlushOrderTables();

    TRenderGCMode m_oMode6A0;    // 0x6A0
    TTextureFactoryHAL *m_p6B4;        // 0x6B4
    TPriList<TOrderTable> m_oOrderTables; // 0x6B8
};

#endif
