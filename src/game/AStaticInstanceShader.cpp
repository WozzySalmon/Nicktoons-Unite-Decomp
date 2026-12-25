// Unit 0x7F04F180-0x7F04F4F8 (was game/AStaticInstanceShader.cpp): the static
// instance shader, its material and its mesh
// (include/game/AStaticInstanceShader.h), in one file.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AStaticInstanceShader.h"
#include "game/AStaticInstanceMaterial.h"
#include "game/AStaticInstanceMesh.h"
#include "game/AModelLoader.h"

TDEFINE_CLASS_NORUNTIME(AStaticInstanceShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AStaticInstanceMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AStaticInstanceMesh, TMesh, 0x10000, 1);

AStaticInstanceShader::~AStaticInstanceShader()
{
}

AStaticInstanceMaterial::~AStaticInstanceMaterial()
{
}

void AStaticInstanceMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

// The original stores only TMesh's vtable: the inline ~TMesh stores it right
// after this class's, and GCC removes the first store.
AStaticInstanceMesh::~AStaticInstanceMesh()
{
}

void AStaticInstanceMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    TMesh::OnDestroy();
}
