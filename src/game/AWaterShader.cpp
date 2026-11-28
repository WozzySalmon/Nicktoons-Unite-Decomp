// Unit 0x7F04EA24-0x7F04EDF0 (was game/Unk7F04EA24.cpp): the water shader,
// its material and its mesh (include/game/AWaterShader.h), in one file.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AWaterShader.h"
#include "game/AWaterMaterial.h"
#include "game/AWaterMesh.h"

TDEFINE_CLASS_NORUNTIME(AWaterShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AWaterMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AWaterMesh, TMesh, 0x10000, 1);

// A 0.35f follows the strings, before the vtables, and no code uses it: a
// constant of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h), probably the shader's constructor, as in
// game/AGrassShader.cpp. This stand-in gives it; what the function was is
// unknown.
TSTRIPPED TFLOAT AWaterShader_StrippedConstant()
{
    return 0.35f;
}

TBOOL AWaterShader::Create()
{
    return TShader::Create();
}

void AWaterMaterial::SetUnk50(TINT a_iUnk)
{
    m_iUnk50 = a_iUnk;
}

AWaterMesh::~AWaterMesh()
{
}

void AWaterMesh::Unk9()
{
    Unk11();
}

// NonMatching (one instruction short): the original sets up a new zero for
// the store at 0x10 (it puts the bit test's result in r9); here GCC reuses
// the test's result, known to be 0 on that path. With a TBOOL bResult and
// the test negated, the stores match but the test gets an xori and bResult
// a saved register. Tried: IsCreated() in TMesh (returning TBOOL or bool),
// `!= 0`, `== State_Created` (GCC turns it into the same test), the
// assignments in every order, through an inline helper or an inline
// setter, a zero in a local, and a float at 0x10 (then the zero is a float
// constant). AFrontEndMovieState::OnUpdate has the same problem.
TBOOL AWaterMesh::Create(TUINT32 a_uiFlags, const TVector3 &a_rVec)
{
    if (m_State & State_Created)
        return TTRUE;

    m_uiFlags = a_uiFlags;
    m_uiUnk10 = 0;
    m_vUnk18 = a_rVec;

    if (!Unk10())
        return TFALSE;

    return TMesh::Create();
}
