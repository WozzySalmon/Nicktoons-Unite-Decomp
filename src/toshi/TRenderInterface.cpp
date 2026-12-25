// Unit 0x7F2B086C-0x7F2B17C0: the abstract renderer, TRenderInterface
// (include/toshi/TRenderInterface.h), as in OpenBarnyard's
// TRenderInterface.cpp. The GameCube renderer (TRenderGCInterface) derives
// from it.
#include <new>
// The original's .rodata has "" and "[ERROR] %s is to long..." after
// "bad_alloc": TRenderName.h's inline SetName writes them.
#include "toshi/TRenderName.h"
#define TRENDERINTERFACE_DEFINE_INLINES
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderGCInterface.h"

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize);

TDEFINE_CLASS_NORUNTIME(TRenderInterface, TObject, 0x10000, 1);

TRenderInterface *TRenderInterface::ms_pSingleton;

TRenderInterface::TRenderInterface()
    : m_bCreateSystemResources(TTRUE),
      m_bInScene(TFALSE),
      m_bCreated(TFALSE),
      m_bDisplayCreated(TFALSE),
      m_ScreenOffset(0.0f, 0.0f),
      m_pCurrentContext(TNULL),
      m_pCreatedContext(TNULL),
      m_pDebugText(TNULL),
      m_pUnk124(TNULL),
      m_pInvalidTexture(TNULL),
      m_uiResourceCount(1),
      m_uiFrameCount(0),
      m_bHasDyingResources(TFALSE),
      m_BeginSceneEmitter(this),
      m_EndSceneEmitter(this)
{
    ms_pSingleton = this;
    m_oMatrixStack.Top().Identity();
    memset(m_aSystemResources, 0, sizeof(m_aSystemResources));
    m_LightColour.Set(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    m_LightDirection.Set(-0.47f, -0.74f, 0.47f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         0.0f);
}

TRenderInterface::~TRenderInterface()
{
    ms_pSingleton = TNULL;
}

TBOOL TRenderInterface::Create()
{
    m_pCreatedContext = CreateRenderContext();
    if (m_pCreatedContext == TNULL)
        return TFALSE;
    SetCurrentContext(m_pCreatedContext);
    m_bCreated = TTRUE;
    m_pUnk124 = CreateUnknown("Render", 0, 0, 10);
    return TTRUE;
}

// The original has OpenBarnyard's FindDevice here, which nothing calls, so
// the linker left it out; its message is still in .rodata.
TSTRIPPED const TCHAR *TRenderInterface_FindDeviceMessage()
{
    return "Unable to find the passed device!\n";
}

// The same for a function that printed the resource tree: each resource's
// name, class and UID, marked when it is dying. Its two-pointer table
// ({ 0, "\\/" }) is the 8 bytes of .sdata at 0x80196108.
TSTRIPPED void TRenderInterface_DumpStrings(const TCHAR **a_ppOut)
{
    a_ppOut[0] = "\"%s\" : class=\"%s\" : UID = %d %s %s\n";
    a_ppOut[1] = "[Dying]";
    static const TCHAR *s_apszTreeMarks[2] = { TNULL, "\\/" };
    a_ppOut[2] = s_apszTreeMarks[1];
}

TBOOL TRenderInterface::Destroy()
{
    DestroyUnknown(m_pUnk124);
    m_pUnk124 = TNULL;
    SetCurrentContext(TNULL);
    if (m_pCreatedContext) {
        delete m_pCreatedContext;
        m_pCreatedContext = TNULL;
    }
    m_bCreated = TFALSE;
    return TTRUE;
}

void TRenderInterface::SetResourceExplicit(TResource *a_pResource, TINT a_eResource)
{
    m_aSystemResources[a_eResource] = a_pResource;
}

TBOOL TRenderInterface::CreateSystemResources()
{
    return TTRUE;
}

void TRenderInterface::DestroySystemResources()
{
    DestroyAllResources();
}

void TRenderInterface::DestroyUnknown(TUnk7F2B0E04 *a_pUnk)
{
    if (a_pUnk)
        delete a_pUnk;
}

TBOOL TRenderInterface::DestroyDisplay()
{
    m_bDisplayCreated = TFALSE;
    return TTRUE;
}

TBOOL TRenderInterface::Update(TFLOAT a_fDeltaTime)
{
    FlushDyingResources();
    return TTRUE;
}

TBOOL TRenderInterface::BeginScene()
{
    m_uiFrameCount += 1;
    m_oMatrixStack.Reset();
    m_oMatrixStack.Top().Identity();
    return TTRUE;
}

TBOOL TRenderInterface::EndScene()
{
    m_oMatrixStack.IsEmpty();
    return TTRUE;
}

TBOOL TRenderInterface::IsCreated()
{
    return m_bCreated;
}

TBOOL TRenderInterface::IsDisplayCreated()
{
    return m_bDisplayCreated;
}

void TRenderInterface::DumpStats()
{
}

TResourceTree *TRenderInterface::GetResources()
{
    return &m_Resources;
}

TResource *TRenderInterface::CreateResource(const TClass *a_pClass, const TCHAR *a_szName, TResource *a_pParent)
{
    TResource *pResource = static_cast<TResource *>(a_pClass->CreateObject());
    if (pResource) {
        // OpenJPOG asserts here; the assert is compiled out, but the null
        // test stays and the insertion below reuses it.
        if (a_pParent && a_pParent->IsDying()) {
        }
        GetResources()->ReInsert(a_pParent, pResource);
        pResource->m_uiUId = m_uiResourceCount++;
        pResource->SetName(a_szName);
    }
    return pResource;
}

void TRenderInterface::DestroyResource(TResource *a_pResource)
{
    if (!(a_pResource->m_eState & TResource::STATE_DYING)) {
        m_bHasDyingResources = TTRUE;
        a_pResource->m_eState |= TResource::STATE_DYING;
        DestroyResourceRecurse(a_pResource->Child());
        a_pResource->Invalidate();
    }
}

void TRenderInterface::DestroyResourceRecurse(TResource *a_pResource)
{
    TResource *pLast = TNULL;
    if (a_pResource)
        pLast = a_pResource->Prev();
    TResource *pResource = a_pResource;
    while (pResource) {
        TResource *pNext = pResource->Next();
        if (pResource == pLast)
            pNext = TNULL;
        if (!(pResource->m_eState & TResource::STATE_DYING)) {
            m_bHasDyingResources = TTRUE;
            pResource->m_eState |= TResource::STATE_DYING;
            if (pResource->Child())
                DestroyResourceRecurse(pResource->Child());
            pResource->Invalidate();
        }
        pResource = pNext;
    }
}

void TRenderInterface::FlushDyingResources()
{
    while (m_bHasDyingResources == TTRUE) {
        m_bHasDyingResources = TFALSE;
        DestroyDyingResources(m_Resources.ChildOfRoot());
    }
}

void TRenderInterface::DestroyDyingResources(TResource *a_pResources)
{
    TResource *pFirst = a_pResources;
    TResource *pResource = a_pResources;
    while (pResource) {
        TResource *pNext = pResource->Next();
        if (pNext == pFirst)
            pNext = TNULL;
        if (pResource->m_eState & TResource::STATE_DYING) {
            if (pResource == pFirst)
                pFirst = pNext;
            DeleteResource(pResource);
        } else {
            TResource *pChild = pResource->Child();
            if (pChild)
                DestroyDyingResources(pChild);
        }
        pResource = pNext;
    }
}

void TRenderInterface::DeleteResource(TResource *a_pResource)
{
    DeleteResourceRecurse(a_pResource->Child());
    DeleteResourceAtomic(a_pResource);
}

void TRenderInterface::DeleteResourceRecurse(TResource *a_pResource)
{
    while (a_pResource) {
        TResource *pNext = a_pResource->Next();
        if (pNext == a_pResource)
            pNext = TNULL;
        DeleteResourceAtomic(a_pResource);
        a_pResource = pNext;
    }
}

void TRenderInterface::DeleteResourceAtomic(TResource *a_pResource)
{
    if (a_pResource) {
        if (a_pResource->Child())
            DeleteResourceRecurse(a_pResource->Child());
        if (a_pResource->m_eState & TResource::STATE_CREATED)
            a_pResource->OnDestroy();
        m_Resources.TNodeTree<TResource>::Remove(*a_pResource, TFALSE);
        if (!(a_pResource->m_eState & TResource::STATE_EXTERNAL))
            delete a_pResource;
        else
            a_pResource->~TResource();
    }
}

void TRenderInterface::DestroyAllResources()
{
    DestroyResourceRecurse(m_Resources.ChildOfRoot());
    FlushDyingResources();
}

TResource *TRenderInterface::GetSystemResource(TINT a_eResource)
{
    return m_aSystemResources[a_eResource];
}

TRenderContext *TRenderInterface::GetCurrentContext()
{
    return m_pCurrentContext;
}

TRenderContext *TRenderInterface::SetCurrentContext(TRenderContext *a_pContext)
{
    TRenderContext *pOld = m_pCurrentContext;
    m_pCurrentContext = a_pContext;
    return pOld;
}

void TRenderInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
}

void TRenderInterface::BeginEndSceneHAL()
{
    static_cast<TRenderGCInterface *>(ms_pSingleton)->FlushOrderTables();
}

void TRenderInterface::GetScreenOffset(TVector2 &a_rVec)
{
    a_rVec = m_ScreenOffset;
}

void TRenderInterface::SetScreenOffset(const TVector2 &a_rVec)
{
    m_ScreenOffset = a_rVec;
}

TBOOL TMatrixStack::IsEmpty()
{
    return m_iTop == 0;
}
