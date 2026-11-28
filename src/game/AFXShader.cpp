// Unit 0x7F04F4F8-0x7F04F9F8 (was game/Unk7F04F4F8.cpp): the effects
// shader, its material and its mesh (include/game/AFXShader.h), in one file.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TUtil.h"
#include "game/AFXShader.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/AModelLoader.h"

TDEFINE_CLASS_NORUNTIME(AFXShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AFXMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AFXMesh, TMesh, 0x10000, 1);

// OpenBarnyard's.
AFXShader::AFXShader()
    : m_iSomeColour(0), m_iUnk14(128), m_fUnk18(1.0f), m_iUnk1C(0), m_vUnk20(1.0f, 1.0f, 1.0f, 1.0f)
{
}

AFXShader::~AFXShader()
{
}

AFXMaterial::AFXMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT), m_iUnk4C(0), m_iUnk50(0)
{
}

AFXMaterial::~AFXMaterial()
{
}

void AFXMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

// NonMatching: the original sets 0x10, then the vtable, then TMesh's fields,
// with MemClear's arguments between the stores; this sets up the arguments
// first. Tried: the word at 0x10 set in the body or by a base class, the
// array in a struct that clears itself, MemClear's arguments written other
// ways, every ProDG version, TMesh's fields set again in the body in
// every order, other types for the word at 0x10 (TINT, TBOOL, pointers,
// two TUINT16s) and TMesh's constructor as an initialiser list.
AFXMesh::AFXMesh()
    : m_uiUnk10(0)
{
    TUtil::MemClear(m_apMaterials, sizeof(m_apMaterials));
}

AFXMesh::~AFXMesh()
{
}

void AFXMesh::OnDestroy()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_apMaterials[i])
            AModelLoader::DestroyMaterial(m_apMaterials[i]);
    }
    TMesh::OnDestroy();
}
