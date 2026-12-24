#ifndef TOSHI_TVIEWPORT_H
#define TOSHI_TVIEWPORT_H

#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"

// The render context at TViewport+0x20 (0x410 bytes), made by fn_7F2B3F60:
// it calls TRenderContext's constructor and stores its own vtable at 0x3C4.
class TRenderContextGC : public TRenderContext {
public:
    TRenderContextGC(TRenderInterface *a_pRenderer);
    ~TRenderContextGC();

    void Update();
    void ComputePerspectiveMatrix();
    void ComputePerspectiveFrustum();
    void ComputePerspectiveProjection();
    void ComputeOrthographicFrustum();
    void LoadProjection();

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

    TViewport(TBOOL a_bFlag);
    virtual ~TViewport();

    virtual void Unk01();                           // slot 1
    // Doesn't match yet (src/toshi/TViewport_GC.cpp).
    virtual void BeginSKU() __asm__("fn_7F2B6150"); // slot 2
    virtual void EndSKU();                          // slot 3
    virtual void ChangeSKU(ChangeEvent *a_pEvent);  // slot 4
    virtual void InitialiseSKU();                           // slot 5
    virtual void DeinitialiseSKU();                           // slot 6

    TFLOAT GetX();
    TFLOAT GetY();
    TFLOAT GetWidth();
    TFLOAT GetHeight();
    TFLOAT GetMinZ();
    TFLOAT GetMaxZ();

    void Begin();
    void End();

    TBOOL AllowBackgroundClear(TBOOL a_bAllow);
    TBOOL AllowDepthClear(TBOOL a_bAllow);
    TBOOL EnableDefaultBeginRender(TBOOL a_bEnable);

    TFLOAT SetX(TFLOAT a_fValue);
    TFLOAT SetY(TFLOAT a_fValue);
    TFLOAT SetWidth(TFLOAT a_fValue);
    TFLOAT SetHeight(TFLOAT a_fValue);
    TFLOAT SetMinZ(TFLOAT a_fValue);
    TFLOAT SetMaxZ(TFLOAT a_fValue);

    TRenderContext *GetRenderContext() const;

    void SetBackgroundColor(TUINT8 a_cR, TUINT8 a_cG, TUINT8 a_cB, TUINT8 a_cA);
    void GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA);

    // The floats at 0x1C and 0x20 of the object at 0x4.
    TFLOAT Unk7F2B251C() __asm__("GetWidth__9TViewport");
    TFLOAT Unk7F2B2528() __asm__("GetHeight__9TViewport");

    TBOOL m_bAllowBackgroundClear; // 0xC
    TBOOL m_aUnk10;             // 0x10
    TBOOL m_aUnk14;             // 0x14
    TBOOL m_aUnk18;             // 0x18
    TBOOL m_bInViewport;        // 0x1C
    TRenderContextGC m_oRenderContext; // 0x20
};

#endif
