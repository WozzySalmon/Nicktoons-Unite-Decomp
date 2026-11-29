#ifndef TOSHI_TRENDERINTERFACE_H
#define TOSHI_TRENDERINTERFACE_H

#include "toshi/TObject.h"
#include "toshi/TRenderContext.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector2.h"

class TCameraObject;
class TResource;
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
    TRenderContext *GetCurrentContext() __asm__("fn_7F2B1440");
    // Takes the resource out of the renderer's tree and deletes it (the
    // name is OpenBarnyard's).
    void DestroyResource(TResource *a_pResource) __asm__("fn_7F2B1038");
    // One of the renderer's system resources (OpenBarnyard's
    // GetSystemResource; 0x1B is the texture factory).
    TResource *GetSystemResource(TINT a_eResource) __asm__("fn_7F2B1430");
    // Makes a resource of a class, gives it a name and attaches it to a
    // parent (OpenBarnyard's CreateResource).
    TResource *CreateResource(const TClass *a_pClass, const TCHAR *a_szName, TResource *a_pParent)
        __asm__("fn_7F2B0F0C");

    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual TRenderDevice *GetCurrentDevice(); // 0x48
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
    // OpenBarnyard's CreateRenderContext: the pointer is stored in
    // TUnk7F2B1F6CImpl at 0x4 (slot 0xB0).
    virtual void *CreateRenderContext();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    // OpenBarnyard's ConnectDefaultViewportHandlers (slot 0xD8).
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport);
    virtual void Unk27();
    // Three ways to make a model (0xE8, 0xF0, 0xF8); the names are unknown.
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk);
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk);
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk);

    static TRenderInterface *GetSingleton() { return ms_pSingleton; }

    static TRenderInterface *ms_pSingleton __asm__("lbl_80197BCC");
};

#endif
