// Unit 0x7F0484D0-0x7F0489D4 (was game/Unk7F0484D0.cpp): the skin shader,
// its material and its mesh (include/game/ASkinShader.h), in one file: the
// code of game/AFXShader.cpp.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TUtil.h"
#include "game/ASkinShader.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMesh.h"
#include "game/AModelLoader.h"

TDEFINE_CLASS_NORUNTIME(ASkinShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASkinMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASkinMesh, TMesh, 0x10000, 1);

// OpenBarnyard's.
ASkinShader::ASkinShader()
    : m_iSomeColour(0), m_iUnk14(128), m_fUnk18(1.0f), m_iUnk1C(0), m_vUnk20(1.0f, 1.0f, 1.0f, 1.0f)
{
}

ASkinShader::~ASkinShader()
{
}

ASkinMaterial::ASkinMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT), m_iUnk4C(0), m_pUnk50(TNULL), m_pUnk54(TNULL)
{
}

ASkinMaterial::~ASkinMaterial()
{
}

void ASkinMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

// NonMatching, as AFXMesh's (src/game/AFXShader.cpp), which lists what was
// tried.
ASkinMesh::ASkinMesh()
    : m_uiUnk10(0)
{
    TUtil::MemClear(m_apMaterials, sizeof(m_apMaterials));
}

ASkinMesh::~ASkinMesh()
{
}

void ASkinMesh::OnDestroy()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_apMaterials[i])
            AModelLoader::DestroyMaterial(m_apMaterials[i]);
    }
    TMesh::OnDestroy();
}
