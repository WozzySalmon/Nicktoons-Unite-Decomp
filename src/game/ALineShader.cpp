// Unit 0x7F04C7F8-0x7F04CB98 (was game/ALineShader.cpp): the line shader,
// its material and its mesh (include/game/ALineShader.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc" (its "" hides in the
// padding), so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "game/ALineShader.h"

TDEFINE_CLASS_NORUNTIME(ALineShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ALineMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ALineMesh, TMesh, 0x10000, 1);

ALineShader::ALineShader()
{
}

ALineShader::~ALineShader()
{
}

TBOOL ALineShader::Create()
{
    return TShader::Create();
}

ALineMaterial::ALineMaterial()
{
}

ALineMaterial::~ALineMaterial()
{
}

ALineMesh::ALineMesh()
{
}

ALineMesh::~ALineMesh()
{
}
