#ifndef TOSHI_TRENDERINTERFACE_H
#define TOSHI_TRENDERINTERFACE_H

#include "toshi/TObject.h"
#include "toshi/TRenderContext.h"
#include "toshi/TMatrix44.h"
#include "toshi/TTransformObject.h"
#include "toshi/TVector2.h"
#include "toshi/TKeyframeLibraryManager.h"
#include "toshi/TRefCounted.h"
#include "toshi/TNodeList.h"
#include "toshi/TResource.h"
#include "toshi/TEvent.h"

class TCameraObject;
class TModel;
class TPlane;

// A display mode of the render device, with only what TRenderContext's
// constructor uses: its vtable pointer is at 0xC.
class TRenderDisplayMode {
public:
    TINT m_iWidth;        // 0x0
    TINT m_iHeight;       // 0x4
    TUINT8 m_aUnk08[0x4]; // 0x8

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

// One display adapter (OpenBarnyard's TRenderAdapter), with only what the
// renderer's destructor uses: a list node, then data, then the vtable
// pointer (0x1C).
class TRenderAdapter : public TNodeList<TRenderAdapter>::TNode {
public:
    virtual ~TRenderAdapter();

    TUINT8 m_aUnkC[0x10]; // 0xC
};

// What the renderer's CreateUnknown makes (OpenBarnyard's m_Unk2); the
// GameCube renderer makes none. Only its virtual destructor is known.
class TUnk7F2B0E04 {
public:
    virtual ~TUnk7F2B0E04();
};

// The renderer (OpenBarnyard's TRenderInterface, 0x6A0 bytes), with
// OpenBarnyard's virtual functions in the same order. Its one instance is in
// TRenderInterface::ms_pSingleton. The code is in src/toshi/TRenderInterface.cpp; the inline
// virtual functions are compiled only there (TRENDERINTERFACE_DEFINE_INLINES).
class TRenderInterface : public TObject, public TRefCounted {
    TDECLARE_CLASS();

public:
    enum { SYSRESOURCE_NUMOF = 28 };

    // OpenJPOG's display settings; the GameCube renderer ignores them (the
    // game passes TNULL).
    struct DisplayParams;

    TRenderInterface();
    virtual ~TRenderInterface() = 0;

    // The base versions of slots 4-7 have bodies (the vtable holds
    // __pure_virtual); TRenderGCInterface's overrides call them.
    virtual TBOOL CreateDisplay(const DisplayParams *a_pParams) = 0; // 0x20
    virtual TBOOL DestroyDisplay() = 0;                   // 0x28
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;        // 0x30
    virtual TBOOL BeginScene() = 0;                       // 0x38
    virtual TBOOL EndScene() = 0;                         // 0x40
    virtual TRenderDevice *GetCurrentDevice() = 0;        // 0x48
    virtual TRenderDisplayMode *GetCurrentDisplayParams() = 0; // 0x50
    virtual TBOOL Create();                               // 0x58
    virtual TBOOL Destroy();                              // 0x60
#ifdef TRENDERINTERFACE_DEFINE_INLINES
    virtual void RenderIndexPrimitive(TINT a_ePrimitiveType, TINT a_iNumVertices, TINT a_iNumPrimitives,
                                      TINT a_pIndices, TINT a_pVertices, TINT a_iVertexStride)
    {
    }
#else
    virtual void RenderIndexPrimitive(TINT a_ePrimitiveType, TINT a_iNumVertices, TINT a_iNumPrimitives,
                                      TINT a_pIndices, TINT a_pVertices, TINT a_iVertexStride);
#endif
    virtual void DumpStats();                             // 0x70
    virtual void GetScreenOffset(TVector2 &a_rVec);       // 0x78
    virtual void SetScreenOffset(const TVector2 &a_rVec); // 0x80
#ifdef TRENDERINTERFACE_DEFINE_INLINES
    virtual TFLOAT GetScreenAspectRatio() { return 4.0f / 3.0f; }
    virtual TFLOAT GetPixelAspectRatio() { return 1.0f; }
    virtual TBOOL SetPixelAspectRatio(TFLOAT a_fPixelAspectRatio) { return TFALSE; }
    virtual TBOOL IsTextureFormatSupported(TINT a_eTextureFormat) { return TTRUE; }
    virtual TBOOL Supports32BitTextures() { return TFALSE; }
#else
    virtual TFLOAT GetScreenAspectRatio();                // 0x88
    virtual TFLOAT GetPixelAspectRatio();                 // 0x90
    virtual TBOOL SetPixelAspectRatio(TFLOAT a_fPixelAspectRatio);
    virtual TBOOL IsTextureFormatSupported(TINT a_eTextureFormat);
    virtual TBOOL Supports32BitTextures();
#endif
    // The pointer is stored in TViewport at 0x4 (slot 0xB0).
    virtual TRenderContext *CreateRenderContext() = 0;    // 0xB0
    virtual void *CreateCapture() = 0;                    // 0xB8
    virtual void DestroyCapture(void *a_pCapture) = 0;    // 0xC0
#ifdef TRENDERINTERFACE_DEFINE_INLINES
    virtual void SetLightDirectionMatrix(const TMatrix44 &a_rMatrix) { m_LightDirection = a_rMatrix; }
    virtual void SetLightColourMatrix(const TMatrix44 &a_rMatrix) { m_LightColour = a_rMatrix; }
#else
    virtual void SetLightDirectionMatrix(const TMatrix44 &a_rMatrix); // 0xC8
    virtual void SetLightColourMatrix(const TMatrix44 &a_rMatrix);    // 0xD0
#endif
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport); // 0xD8
    virtual TUnk7F2B0E04 *CreateUnknown(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) = 0;
    // Three ways to make a model (0xE8, 0xF0, 0xF8): from a name, from
    // loaded data and from a TRB file.
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk) = 0;
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk) = 0;
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk) = 0;
#ifdef TRENDERINTERFACE_DEFINE_INLINES
    virtual void OnInitializationFailureDevice() {}
    virtual void OnInitializationFailureDisplay() {}
#else
    virtual void OnInitializationFailureDevice();         // 0x100
    virtual void OnInitializationFailureDisplay();        // 0x108
#endif
    virtual void CreateDebugText() = 0;                   // 0x110
    virtual void DestroyDebugText() = 0;                  // 0x118
    virtual TBOOL CreateSystemResources();                // 0x120
    virtual void DestroySystemResources();                // 0x128

    void SetResourceExplicit(TResource *a_pResource, TINT a_eResource);
    // Deletes a_pUnk through its virtual destructor (Destroy uses it on
    // what CreateUnknown made).
    void DestroyUnknown(TUnk7F2B0E04 *a_pUnk);
    TBOOL IsCreated();
    TBOOL IsDisplayCreated();
    // The renderer's resource tree.
    TResourceTree *GetResources();
    // Makes a resource of a class, gives it a name and attaches it to a
    // parent (the root if a_pParent is TNULL).
    TResource *CreateResource(const TClass *a_pClass, const TCHAR *a_szName, TResource *a_pParent);
    // Marks the resource and its children as dying and invalidates them;
    // FlushDyingResources deletes them.
    void DestroyResource(TResource *a_pResource);
    void DestroyResourceRecurse(TResource *a_pResource);
    void FlushDyingResources();
    void DestroyDyingResources(TResource *a_pResources);
    void DeleteResource(TResource *a_pResource);
    void DeleteResourceRecurse(TResource *a_pResource);
    void DeleteResourceAtomic(TResource *a_pResource);
    // Destroys every resource in the tree and deletes them
    // (DestroySystemResources calls it).
    void DestroyAllResources();
    TResource *GetSystemResource(TINT a_eResource);
    TRenderContext *GetCurrentContext();
    TRenderContext *SetCurrentContext(TRenderContext *a_pContext);
    // Flushes the GameCube renderer's order tables (OpenBarnyard's
    // BeginEndSceneHAL).
    void BeginEndSceneHAL();

    // GCC 2.95 would emit it out of line in TRenderInterface.cpp (it
    // writes every inline member of a class whose vtable it emits); the
    // original has no copy.
#ifndef TRENDERINTERFACE_DEFINE_INLINES
    static TRenderInterface *GetSingleton() { return ms_pSingleton; }
#endif

    TBOOL m_bCreateSystemResources;                    // 0x8
    TBOOL m_bInScene;                                  // 0xC
    TBOOL m_bCreated;                                  // 0x10
    TBOOL m_bDisplayCreated;                           // 0x14
    TVector2 m_ScreenOffset;                           // 0x18
    TRenderContext *m_pCurrentContext;                 // 0x20
    TRenderContext *m_pCreatedContext;                 // 0x24
    TResource *m_aSystemResources[SYSRESOURCE_NUMOF];  // 0x28
    TUINT8 m_aUnk98[8];                                // 0x98
    TMatrix44 m_LightDirection;                        // 0xA0
    TMatrix44 m_LightColour;                           // 0xE0: its first row is copied into render packets
    void *m_pDebugText;                                // 0x120
    TUnk7F2B0E04 *m_pUnk124;                           // 0x124
    void *m_pInvalidTexture;                           // 0x128
    TNodeList<TRenderAdapter> m_AdapterList;           // 0x12C
    TResourceTree m_Resources;                          // 0x13C
    TUINT32 m_uiResourceCount;                         // 0x154
    TUINT32 m_uiFrameCount;                            // 0x158
    TBOOL m_bHasDyingResources;                        // 0x15C
    // TModel and AKeyFrameLibraryManager take its address.
    TKeyframeLibraryManager m_oKeyframeLibraryManager; // 0x160
    TGenericEmitter m_BeginSceneEmitter;               // 0x16C
    TGenericEmitter m_EndSceneEmitter;                 // 0x178
    TUINT8 m_aUnk184[0xC];                             // 0x184
    TMatrixStack m_oMatrixStack;                       // 0x190..0x69F

    static TRenderInterface *ms_pSingleton __asm__("_16TRenderInterface.ms_pSingleton");
};

// The resource tree's destructor (it deletes the whole tree through
// TNodeTree::DeleteRecurse). Defined after TRenderInterface so that
// TRenderInterface.cpp writes DeleteRecurse after the class's inline
// virtual functions, as the original does: GCC keeps out-of-line copies of
// inline functions in the order their bodies were first compiled.
inline TResourceTree::~TResourceTree()
{
}

#endif
