#ifndef TOSHI_TVIEWPORT_H
#define TOSHI_TVIEWPORT_H

#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"

// The render context at TViewport+0x20 (0x410 bytes), made by fn_7F2B3F60:
// it calls TRenderContext's constructor and stores its own vtable at 0x3C4.
class TUnk7F2B3F60 : public TRenderContext {
public:
    TUnk7F2B3F60(TRenderInterface *a_pRenderer);
    ~TUnk7F2B3F60();

    void Update();
    void Unk7F2B4038();
    void Unk7F2B4158();
    void Unk7F2B42E4();
    void Unk7F2B43C4();
    void Unk7F2B44B4();

    TUINT8 m_aUnk[0x8];    // 0x3C8
    // The projection matrix (transposed from the one the two projection
    // functions build; passed to fn_8003E340 with 0 or 1). It is 16-byte
    // aligned: that makes TViewport 0x440 bytes, as the original's new asks
    // (vptr at 0x430, then padding), and its subclass's data starts at 0x440.
    TMatrix44 m_oUnk3D0 __attribute__((aligned(16))); // 0x3D0
};

class TViewportBase {
public:
    TViewportBase()
    {
        m_pUnk00 = TNULL;
        m_pRenderCtx = TNULL;
        m_aColour[0] = 0;
        m_aColour[1] = 0;
        m_aColour[2] = 0;
        m_aColour[3] = 0;
    }
    void *m_pUnk00;
    TRenderContext *m_pRenderCtx;
    TUINT8 m_aColour[4];
};

// The GameCube TViewport (OpenBarnyard's TViewport: the same members at
// 0x0-0x10 and the same viewport getters, setters and Begin/End). The object
// at AGUIRenderObject+0x34 is one of these; its vtable pointer is at 0x430,
// after the data of this class. The code is in src/toshi/TViewport.cpp.
class TViewport : public TViewportBase {
public:
    typedef TUINT32 ChangeEvent;
    // The codes in this game have MinZ and MaxZ swapped relative to
    // OpenBarnyard's enum.
    enum ChangeEvent_ {
        ChangeEvent_BackgroundColor = 0,
        ChangeEvent_MaxZ = 1,
        ChangeEvent_MinZ = 2,
        ChangeEvent_Height = 3,
        ChangeEvent_Width = 4,
        ChangeEvent_X = 5,
        ChangeEvent_Y = 6,
    };

    TViewport(TBOOL a_bFlag) __asm__("fn_7F2B1F6C");
    virtual ~TViewport();

    virtual void Unk01();                           // slot 1
    // Doesn't match yet (src/toshi/TViewport_GC.cpp).
    virtual void BeginSKU() __asm__("fn_7F2B6150"); // slot 2
    virtual void EndSKU();                          // slot 3
    virtual void ChangeSKU(ChangeEvent *a_pEvent);  // slot 4
    virtual void Unk05();                           // slot 5
    virtual void Unk06();                           // slot 6

    TFLOAT GetX() __asm__("fn_7F2B2504");
    TFLOAT GetY() __asm__("fn_7F2B2510");
    TFLOAT GetWidth() __asm__("fn_7F2B251C");
    TFLOAT GetHeight() __asm__("fn_7F2B2528");
    TFLOAT GetMinZ() __asm__("fn_7F2B2534");
    TFLOAT GetMaxZ() __asm__("fn_7F2B2540");

    void Begin() __asm__("fn_7F2B25A0");
    void End() __asm__("fn_7F2B25DC");

    TBOOL AllowBackgroundClear(TBOOL a_bAllow) __asm__("fn_7F2B2570");
    TBOOL AllowDepthClear(TBOOL a_bAllow) __asm__("fn_7F2B2580");
    TBOOL EnableDefaultBeginRender(TBOOL a_bEnable) __asm__("fn_7F2B2590");

    TFLOAT SetX(TFLOAT a_fValue) __asm__("fn_7F2B20DC");
    TFLOAT SetY(TFLOAT a_fValue) __asm__("fn_7F2B2180");
    TFLOAT SetWidth(TFLOAT a_fValue) __asm__("fn_7F2B2224");
    TFLOAT SetHeight(TFLOAT a_fValue) __asm__("fn_7F2B22C8");
    TFLOAT SetMinZ(TFLOAT a_fValue) __asm__("fn_7F2B236C");
    TFLOAT SetMaxZ(TFLOAT a_fValue) __asm__("fn_7F2B2410");

    TRenderContext *GetRenderContext() const;

    void SetBackgroundColor(TUINT8 a_cR, TUINT8 a_cG, TUINT8 a_cB, TUINT8 a_cA) __asm__("fn_7F2B24B4");
    void GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA) __asm__("fn_7F2B254C");

    // The floats at 0x1C and 0x20 of the object at 0x4.
    TFLOAT Unk7F2B251C() __asm__("fn_7F2B251C");
    TFLOAT Unk7F2B2528() __asm__("fn_7F2B2528");

    TBOOL m_bAllowBackgroundClear; // 0xC
    TBOOL m_aUnk10;             // 0x10
    TBOOL m_aUnk14;             // 0x14
    TBOOL m_aUnk18;             // 0x18
    TBOOL m_bInViewport;        // 0x1C
    TUnk7F2B3F60 m_oRenderContext; // 0x20
};

#endif
