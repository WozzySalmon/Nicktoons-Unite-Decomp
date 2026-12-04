#ifndef TOSHI_TRENDERGCINTERFACE_H
#define TOSHI_TRENDERGCINTERFACE_H

#include "toshi/TRenderInterface.h"
#include "toshi/TDList.h"
#include "toshi/TOrderTable.h"
#include "toshi/TEvent.h"
#include "toshi/TUnk7F2BA158.h"
#include "toshi/TUnk7F2BA1AC.h"

// The GameCube renderer: the concrete TRenderInterface. Its constructor calls
// the abstract renderer's constructor and then fills the last
// 0x20 bytes of the 0x6C0-byte object. The code is in
// src/game/TRenderGCInterface.cpp.

// The two 16-bit video mode values the renderer reads at fn_7F2BA0A8.
struct TUnk800E8550 {
    TUINT8 m_aUnk00[0x18];
    TUINT16 m_uUnk18;
    TUINT8 m_aUnk1A[2];
    TUINT16 m_uUnk1C;
};
extern TUnk800E8550 lbl_800E8550 __asm__("lbl_800E8550");

// A 0xC-byte object made by fn_7F2B9FB4 and released by fn_7F2BA00C.
class TUnk7F2B5658 {
public:
    TUnk7F2B5658();
    void Unk7F2B5790(TINT a_iFlag);
    class TUnk7F2B45F4 *Unk7F2B57C0(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                                    TUINT a_ui5, void *a_p6, void *a_p7, void *a_p8);

    TUINT8 *m_pUnk00; // 0x0
    class TUnk7F2B45F4 *m_pUnk04; // 0x4
    class TUnk7F2B45F4 *m_pUnk08; // 0x8
};

class TUnk7F2BD170 {
public:
    TUnk7F2BD170() __asm__("fn_7F2BD170");

    TUINT8 m_aUnk00[0x1C];
};

// The 0xE0-byte object made by the three model factories. Its vtable pointer
// is at 0xDC, after 0xDC bytes of data from an earlier base class.
class TStubBaseDC {
public:
    TUINT8 m_aUnk00[0xDC];
};

class TUnk7F2BCCAC : public TStubBaseDC {
public:
    TUnk7F2BCCAC() __asm__("fn_7F2BCCAC");

    virtual TBOOL Unk00(TINT a_i1, TINT a_i2);
    virtual TBOOL Unk01(TINT a_i1, TINT a_i2);
    virtual void Unk02();

    TBOOL Unk7F2BCE00(TINT a_i1, TINT a_i2) __asm__("fn_7F2BCE00");
};

// The object fn_7F2BA23C releases: its vtable pointer is at 0.
class TUnk7F2BA23C {
public:
    virtual void Unk00(TINT a_iFlag);
    virtual void Unk01();
    virtual void Unk02(void *a_pUnk);
};

// The 0x20 bytes at the end of the renderer: five words, then a pointer and
// the intrusive list of things released by fn_7F2BA554.
struct TRenderGCMode {
    TRenderGCMode() : m_ui00(0x280), m_ui04(0x1E0), m_ui08(0x20), m_ui0C(0), m_ui10(1) {}

    TUINT32 m_ui00; // 0x280 by default
    TUINT32 m_ui04; // 0x1E0 by default
    TUINT32 m_ui08; // 0x20 by default
    TUINT32 m_ui0C; // 0 by default
    TUINT32 m_ui10; // 1 by default
};

class TRenderGCInterface : public TRenderInterface {
    TDECLARE_CLASS();

public:
    TRenderGCInterface();
    virtual ~TRenderGCInterface();

    virtual TINT CreateDisplay() __asm__("fn_7F2BA0A8");
    virtual TINT DestroyDisplay() __asm__("fn_7F2BA0D4");
    virtual TINT Update(TFLOAT a_fDeltaTime) __asm__("fn_7F2BA114");
    virtual TINT BeginScene() __asm__("fn_7F2BA158");
    virtual TINT EndScene() __asm__("fn_7F2BA1AC");
    virtual TRenderDevice *GetCurrentDevice() __asm__("fn_7F2BA1F8");
    virtual TRenderDisplayMode *GetCurrentDisplayParams() __asm__("fn_7F2BA200");
    virtual TINT Create() __asm__("fn_7F2B9FB4");
    virtual TINT Destroy() __asm__("fn_7F2BA00C");
    virtual TRenderContext *CreateRenderContext() __asm__("fn_7F2BA2A0");
    virtual void *CreateCapture() __asm__("fn_7F2BA208");
    virtual void DestroyCapture(void *a_pCapture) __asm__("fn_7F2BA23C");
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport) __asm__("fn_7F2BA2E4");
    virtual TUnk7F2B0E04 *CreateUnknown(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
        __asm__("fn_7F2BA0A0");
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk) __asm__("fn_7F2BA304");
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk) __asm__("fn_7F2BA39C");
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk) __asm__("fn_7F2BA42C");
    virtual void CreateDebugText() __asm__("fn_7F2BA4A8");
    virtual void DestroyDebugText() __asm__("fn_7F2BA4AC");

    void Unk8003A67C() __asm__("fn_8003A67C");
    void Unk7F2BA138() __asm__("fn_7F2BA138");
    // Flushes every order table (OpenBarnyard's FlushOrderTables).
    void Unk7F2BA554() __asm__("fn_7F2BA554");

    TRenderGCMode m_oMode6A0;    // 0x6A0
    TUnk7F2B5658 *m_p6B4;        // 0x6B4
    TPriList<TOrderTable> m_oOrderTables; // 0x6B8
};

#endif
