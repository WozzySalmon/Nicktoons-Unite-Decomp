#ifndef TOSHI_TRENDERINTERFACE_H
#define TOSHI_TRENDERINTERFACE_H

#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector2.h"

class TCameraObject;
class TModel;
class TPlane;

// A bounding sphere.
struct TSphere {
    TFLOAT x, y, z; // 0x0
    TFLOAT m_fRadius; // 0xC
};

// The renderer's state for one view (OpenBarnyard's TRenderContext), with
// only what the camera and scene objects use. Its vtable pointer is at
// 0x3C4. The code is in game/Unk7F2A4DB4.cpp, not decompiled yet: the
// functions keep their address names.
class TRenderContext {
public:
    struct VIEWPORTPARAMS {
        TFLOAT fX;      // 0x0
        TFLOAT fY;      // 0x4
        TFLOAT fWidth;  // 0x8
        TFLOAT fHeight; // 0xC
        TFLOAT fMinZ;   // 0x10
        TFLOAT fMaxZ;   // 0x14
    };

    struct PROJECTIONPARAMS {
        TVector2 m_Centre;  // 0x0
        TVector2 m_Proj;    // 0x8
        TFLOAT m_fNearClip; // 0x10
        TFLOAT m_fFarClip;  // 0x14
    };

    const VIEWPORTPARAMS &GetViewportParams() const { return m_oParams; }
    TFLOAT GetWidth() const { return m_oParams.fWidth; }
    TFLOAT GetHeight() const { return m_oParams.fHeight; }
    const PROJECTIONPARAMS &GetProjectionParams() const { return m_ProjParams; }

    void SetProjectionParams(const PROJECTIONPARAMS &a_rParams) __asm__("fn_7F2A61D0");
    void SetCameraMode(TINT a_eMode) __asm__("fn_7F2A6230");
    // The frustum planes in world space and another set (the names are
    // guesses).
    const TPlane *GetWorldPlanes() __asm__("fn_7F2A62C0");
    const TPlane *GetUnkPlanes() __asm__("fn_7F2A6338");
    // < 0: outside, 0: inside every plane, > 0: the planes it crosses.
    static TINT CullSphereToFrustum(const TSphere &a_rSphere, const TPlane *a_pPlanes, TINT a_iClipFlags,
                                    TINT a_iUnk) __asm__("fn_7F2A641C");

    virtual ~TRenderContext();
    virtual void SetModelViewMatrix(const TMatrix44 &a_rMatrix);
    virtual void SetWorldViewMatrix(const TMatrix44 &a_rMatrix);
    virtual void Update();

    TUINT8 m_aUnk00[4];             // 0x0
    TUINT32 m_eFlags;               // 0x4
    TUINT32 m_uiClipFlags;          // 0x8
    TINT m_iUnkClip;                // 0xC
    TUINT8 m_aUnk10[4];             // 0x10
    VIEWPORTPARAMS m_oParams;       // 0x14
    PROJECTIONPARAMS m_ProjParams;  // 0x2C
    TUINT8 m_aUnk44[0x138];         // 0x44
    TFLOAT m_fUnk17C;               // 0x17C
    TUINT8 m_aUnk180[0x230];        // 0x180
    TFLOAT m_fUnk3B0;               // 0x3B0
    TFLOAT m_fUnk3B4;               // 0x3B4
    TFLOAT m_fUnk3B8;               // 0x3B8
    TUINT8 m_aUnk3BC[4];            // 0x3BC
    TCameraObject *m_pCamera;       // 0x3C0
};

// The renderer (OpenBarnyard's TRenderInterface), with only what the camera
// and model code use: the virtual functions before them are placeholders.
// Its one instance is in lbl_80197BCC.
class TRenderInterface : public TObject {
public:
    TRenderContext *GetCurrentContext() __asm__("fn_7F2B1440");

    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual TFLOAT GetPixelAspectRatio(); // 0x90
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    // Three ways to make a model (0xE8, 0xF0, 0xF8); the names are unknown.
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk);
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk);
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk);

    static TRenderInterface *GetSingleton() { return ms_pSingleton; }

    static TRenderInterface *ms_pSingleton __asm__("lbl_80197BCC");
};

#endif
