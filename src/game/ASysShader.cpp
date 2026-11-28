// Unit 0x7F046C78-0x7F047534 (was game/Unk7F046C78.cpp): the simple
// textured shader, its material and its mesh (include/game/ASysShader.h,
// ASysMaterial.h, ASysMesh.h), in one file.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "game/ASysShader.h"
#include "game/ASysMaterial.h"
#include "game/ASysMesh.h"

TDEFINE_CLASS_NORUNTIME(ASysShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASysMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASysMesh, TMesh, 0x10000, 1);

ASysShader::ASysShader()
{
}

ASysShader::~ASysShader()
{
}

ASysMaterial::ASysMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT), m_vUnk60(1.0f, 1.0f, 1.0f, 1.0f)
{
}

ASysMaterial::~ASysMaterial()
{
}

void ASysMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
}

ASysMesh::ASysMesh()
    : m_uiFlags(0), m_uiMaxVertices(0), m_uiMaxIndices(0)
{
    m_pVertexPool = TNULL;
    m_pIndexPool = TNULL;
    m_bFlag1 = TFALSE;
    m_bFlag2 = TFALSE;
}

ASysMesh::~ASysMesh()
{
}

TBOOL ASysMesh::Validate()
{
    if (m_State & State_Validated)
        return TTRUE;

    if (m_SomeString.Length() != 0) {
        if (!Unk7F0471F4())
            return TFALSE;
    } else if (!m_pVertexPool || !m_pIndexPool) {
        return TFALSE;
    }

    m_pVertexPool->Validate();
    m_pIndexPool->Validate();
    return TMesh::Validate();
}

void ASysMesh::Invalidate()
{
    if (m_State & State_Validated) {
        DestroyResources();
        TMesh::Invalidate();
    }
}

TBOOL ASysMesh::CreatePools(FLAGS a_eFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices)
{
    m_uiFlags = a_eFlags;
    m_uiMaxVertices = a_uiMaxVertices;
    m_uiMaxIndices = a_uiMaxIndices;

    if (!CreateResource())
        return TFALSE;

    return TMesh::Create();
}

TBOOL ASysMesh::Create(void *a_pUnk, const TCHAR *a_szSomeString)
{
    m_SomeString = a_szSomeString;
    return TMesh::Create();
}

// The pool flags are one variable, set before each factory is fetched, and
// the index pool's type is computed before its flags.
TBOOL ASysMesh::CreateResource()
{
    TUINT16 uiPoolFlags = 0;
    TVertexFactoryResourceInterface *pVertexFactory =
        (TVertexFactoryResourceInterface *)TRenderInterface::GetSingleton()->GetSystemResource(1);

    if (m_uiFlags & FLAGS_VERTICES_STATIC)
        uiPoolFlags = 1;
    else if (m_uiFlags & FLAGS_VERTICES_DYNAMIC)
        uiPoolFlags = 2;
    else if (m_uiFlags & FLAGS_VERTICES_DYNAMIC_APPEND)
        uiPoolFlags = 4;

    m_pVertexPool = pVertexFactory->CreatePoolResource(m_uiMaxVertices, uiPoolFlags);

    uiPoolFlags = 0;
    TIndexFactoryResourceInterface *pIndexFactory =
        (TIndexFactoryResourceInterface *)TRenderInterface::GetSingleton()->GetSystemResource(10);

    TUINT16 uiType = (m_uiFlags & FLAGS_INDICES_TRISTRIP) ? 8 : 0x10;

    if (m_uiFlags & FLAGS_INDICES_STATIC)
        uiPoolFlags = 1;
    else if (m_uiFlags & FLAGS_INDICES_DYNAMIC)
        uiPoolFlags = 2;
    else if (m_uiFlags & FLAGS_INDICES_DYNAMIC_APPEND)
        uiPoolFlags = 4;

    m_pIndexPool = pIndexFactory->CreatePoolResource(m_uiMaxIndices, uiPoolFlags | uiType);

    Validate();
    return TTRUE;
}

void ASysMesh::DestroyResources()
{
    if (m_pVertexPool) {
        TRenderInterface::GetSingleton()->DestroyResource(m_pVertexPool);
        m_pVertexPool = TNULL;
    }

    if (m_pIndexPool) {
        TRenderInterface::GetSingleton()->DestroyResource(m_pIndexPool);
        m_pIndexPool = TNULL;
    }

    m_uiFlags = 0;
    m_uiMaxVertices = 0;
    m_uiMaxIndices = 0;
}

TBOOL ASysMesh::Unk7F0471F4()
{
    return TTRUE;
}

TBOOL ASysMesh::Lock(LockBuffer &a_rLockBuffer)
{
    if (m_pVertexPool->Lock(&a_rLockBuffer.VertexLock) && m_pIndexPool->Lock(&a_rLockBuffer.IndexLock)) {
        m_uiFlags |= FLAGS_LOCKED;
        return TTRUE;
    }

    return TFALSE;
}

void ASysMesh::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
    if (a_uiNumVertices == 0xFFFF)
        a_uiNumVertices = m_pVertexPool->m_uiNumVertices;

    if (a_uiNumIndices == 0xFFFF)
        a_uiNumIndices = m_pIndexPool->m_uiNumIndices;

    m_pVertexPool->Unlock(a_uiNumVertices);
    m_pIndexPool->Unlock(a_uiNumIndices);
    m_uiFlags &= ~FLAGS_LOCKED;
}

TVertexPoolResourceInterface *ASysMesh::GetVertexPool()
{
    return m_pVertexPool;
}

TIndexPoolResourceInterface *ASysMesh::GetIndexPool()
{
    return m_pIndexPool;
}
