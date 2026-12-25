// Unit 0x7F04EDF0-0x7F04F180 (was game/AGrassShader.cpp): the grass shader,
// its material and its mesh (include/game/AGrassShader.h), in one file.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AGrassShader.h"
#include "game/AGrassMaterial.h"
#include "game/AGrassMesh.h"
#include "game/AModelLoader.h"

TDEFINE_CLASS_NORUNTIME(AGrassShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AGrassMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AGrassMesh, TMesh, 0x10000, 1);

// OpenBarnyard's.
AGrassShader::AGrassShader()
    : m_fUnk14(0.5f), m_uiUnk18(0)
{
}

AGrassShader::~AGrassShader()
{
}

AGrassMaterial::~AGrassMaterial()
{
}

void AGrassMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

// Stores only TMesh's vtable, as AStaticInstanceMesh's destructor.
AGrassMesh::~AGrassMesh()
{
}

void AGrassMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
}
