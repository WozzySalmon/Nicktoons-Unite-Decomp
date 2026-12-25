// Unit 0x7F0511F0-0x7F051598 (was game/ANTWorldShader.cpp): the NT world
// shader, its material and its mesh (include/game/ANTWorldShader.h), in one
// file: the same code as game/AGrassShader.cpp, except the mesh's OnDestroy.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ANTWorldShader.h"
#include "game/ANTWorldMaterial.h"
#include "game/ANTWorldMesh.h"
#include "game/AModelLoader.h"

TDEFINE_CLASS_NORUNTIME(ANTWorldShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ANTWorldMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ANTWorldMesh, TMesh, 0x10000, 1);

// OpenBarnyard's AGrassShader's.
ANTWorldShader::ANTWorldShader()
    : m_fUnk14(0.5f), m_uiUnk18(0)
{
}

ANTWorldShader::~ANTWorldShader()
{
}

ANTWorldMaterial::~ANTWorldMaterial()
{
}

void ANTWorldMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

// Stores only TMesh's vtable, as AStaticInstanceMesh's destructor.
ANTWorldMesh::~ANTWorldMesh()
{
}

void ANTWorldMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    TMesh::OnDestroy();
}
