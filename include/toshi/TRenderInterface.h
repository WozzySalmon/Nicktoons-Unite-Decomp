#ifndef TOSHI_TRENDERINTERFACE_H
#define TOSHI_TRENDERINTERFACE_H

#include "toshi/TObject.h"
#include "toshi/TRenderContext.h"
#include "toshi/TMatrix44.h"
#include "toshi/TTransformObject.h"
#include "toshi/TVector2.h"
#include "toshi/TKeyframeLibraryManager.h"

class TCameraObject;
class TResource;
class TUnk7F046A64;
class TModel;
class TPlane;

// A display mode of the render device, with only what TRenderContext's
// constructor uses: its vtable pointer is at 0xC.
class TRenderDisplayMode {
public:
    TUINT8 m_aUnk00[0xC]; // 0x0

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual TUINT32 GetWidth();
    virtual TUINT32 GetHeight();
};

// The render device, with only GetMode: its vtable pointer is at 0xC.
class TKeyframeLibraryManager;

class TRenderDevice {
public:
    TUINT8 m_aUnk00[0xC]; // 0x0

    virtual void Unk00();
    virtual TRenderDisplayMode *GetMode();
};

// The renderer (OpenBarnyard's TRenderInterface), with only what the camera
// and model code use: the virtual functions before them are placeholders.
// Its one instance is in lbl_80197BCC.
class TRenderInterface : public TObject {
public:
    // The renderer is built in fn_7F2B0890; it fills most of its 0x6A0 bytes
    // directly, so only the fields other units write are named here.
    TRenderInterface() __asm__("fn_7F2B0890");
    virtual ~TRenderInterface();

    TRenderContext *GetCurrentContext() __asm__("fn_7F2B1440");
    void SetCurrentContext(TRenderContext *a_pContext) __asm__("fn_7F2B1448");
    // The root of the renderer's resource tree (renderer+0x13C).
    TUnk7F046A64 *GetResourceRoot() __asm__("fn_7F2B0F04");
    // Takes the resource out of the renderer's tree and deletes it (the
    // name is OpenBarnyard's).
    void DestroyResource(TResource *a_pResource) __asm__("fn_7F2B1038");
    // One of the renderer's system resources (OpenBarnyard's
    // GetSystemResource; 0x1B is the texture factory).
    TResource *GetSystemResource(TINT a_eResource) __asm__("fn_7F2B1430");
    // Stores a resource as one of the system resources (the same numbering).
    void SetSystemResource(TResource *a_pResource, TINT a_eResource) __asm__("fn_7F2B0DCC");
    // Makes a resource of a class, gives it a name and attaches it to a
    // parent (OpenBarnyard's CreateResource).
    TResource *CreateResource(const TClass *a_pClass, const TCHAR *a_szName, TResource *a_pParent)
        __asm__("fn_7F2B0F0C");

    // Slots 3-11 are in OpenBarnyard's order: CreateDisplay, DestroyDisplay,
    // Update, BeginScene, EndScene, GetCurrentDevice, GetCurrentDisplayParams,
    // Create and Destroy. Slots 4-7 are pure virtual functions with a body
    // (the vtable holds __pure_virtual); TRenderGCInterface's overrides call
    // those bodies directly, so they carry the original's names.
    virtual TINT Unk03();
    virtual TINT Unk04() __asm__("fn_7F2B0E44") = 0;
    virtual TINT Unk05() __asm__("fn_7F2B0E54") = 0;
    virtual TINT Unk06() __asm__("fn_7F2B0E78") = 0;
    virtual TINT Unk07() __asm__("fn_7F2B0EC8") = 0;
    virtual TRenderDevice *GetCurrentDevice(); // 0x48
    virtual TRenderDisplayMode *Unk09();
    virtual TINT Unk10() __asm__("fn_7F2B0CB8");
    virtual TINT Unk11() __asm__("fn_7F2B0D54");
    virtual void Unk12() __asm__("fn_7F2B1550");
    virtual void Unk13() __asm__("fn_7F2B0F00");
    virtual void Unk14() __asm__("fn_7F2B1480");
    virtual void Unk15() __asm__("fn_7F2B1494");
    virtual void Unk16() __asm__("fn_7F2B1554");
    virtual TFLOAT GetPixelAspectRatio() __asm__("fn_7F2B1560"); // 0x90
    virtual void Unk18() __asm__("fn_7F2B156C");
    virtual void Unk19() __asm__("fn_7F2B1574");
    virtual void Unk20() __asm__("fn_7F2B157C");
    // OpenBarnyard's CreateRenderContext: the pointer is stored in
    // TViewport at 0x4 (slot 0xB0).
    virtual void *CreateRenderContext();
    virtual void *Unk22();
    virtual void Unk23(void *a_pUnk);
    // OpenBarnyard's: copy the matrix into m_LightDirection / m_LightColour.
    virtual void SetLightDirectionMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F2B1584");
    virtual void SetLightColourMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F2B15F0");
    // OpenBarnyard's ConnectDefaultViewportHandlers (slot 0xD8).
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport) __asm__("fn_7F2B1458");
    virtual TINT Unk27();
    // Three ways to make a model (0xE8, 0xF0, 0xF8); the names are unknown.
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk);
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk);
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk);
    // The vtable has 37 slots; these complete it (slots 31-36).
    virtual void Unk31() __asm__("fn_7F2B165C");
    virtual void Unk32() __asm__("fn_7F2B1660");
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35() __asm__("fn_7F2B0DDC");
    virtual void Unk36() __asm__("fn_7F2B0DE4");

    // OpenBarnyard's names: the flags at 0x10 and 0x14, and the function
    // that deletes the resources marked for deletion.
    TBOOL IsCreated() __asm__("fn_7F2B0EF0");
    TBOOL IsDisplayCreated() __asm__("fn_7F2B0EF8");
    void FlushDyingResources() __asm__("fn_7F2B114C");
    // fn_7F2B145C takes the renderer singleton (the callers pass it in r3).
    void Unk7F2B145C() __asm__("fn_7F2B145C");

    static TClass ms_oClass;

    static TRenderInterface *GetSingleton() { return ms_pSingleton; }

    TUINT8 m_aUnk04[8];      // 0x4
    TUINT32 m_uiUnk0C;       // 0xC
    TUINT32 m_uiUnk10;       // 0x10
    TUINT32 m_uiUnk14;       // 0x14
    TUINT8 m_aUnk18[0x88];   // 0x18..0xA0
    TMatrix44 m_LightDirection; // 0xA0
    TMatrix44 m_LightColour;    // 0xE0: its first row is copied into render packets
    TUINT8 m_aUnk120[0x40];     // 0x120..0x160
    // The renderer's keyframe library manager is embedded here: TModel and
    // AKeyFrameLibraryManager take its address (`addi r3, rX, 0x160`).
    TKeyframeLibraryManager m_oKeyframeLibraryManager; // 0x160
    TUINT8 m_aUnk16C[0x24]; // 0x16C..0x18F
    TMatrixStack m_oMatrixStack; // 0x190..0x69F

    static TRenderInterface *ms_pSingleton __asm__("lbl_80197BCC");
};

#endif
