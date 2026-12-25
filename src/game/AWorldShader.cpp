// Unit 0x7F04D188-0x7F04D634 (was game/AWorldShader.cpp): the world shader,
// its material and its mesh (include/game/AWorldShader.h), in one file: the
// code of game/AGrassShader.cpp with the constructors.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AWorldShader.h"
#include "game/AWorldMaterial.h"
#include "game/AWorldMesh.h"
#include "game/AModelLoader.h"

TDEFINE_CLASS_NORUNTIME(AWorldShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AWorldMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AWorldMesh, TMesh, 0x10000, 1);

// OpenBarnyard's AGrassShader's.
AWorldShader::AWorldShader()
    : m_fUnk14(0.5f), m_uiUnk18(0)
{
}

AWorldShader::~AWorldShader()
{
}

// The textures are cleared from the last one down.
AWorldMaterial::AWorldMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT)
{
    for (TINT i = 3; i >= 0; i--)
        m_aTextures[i] = TNULL;
}

AWorldMaterial::~AWorldMaterial()
{
}

void AWorldMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

AWorldMesh::AWorldMesh()
    : m_uiUnk10(0)
{
}

// Stores only TMesh's vtable, as AStaticInstanceMesh's destructor.
AWorldMesh::~AWorldMesh()
{
}

void AWorldMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    TMesh::OnDestroy();
}
