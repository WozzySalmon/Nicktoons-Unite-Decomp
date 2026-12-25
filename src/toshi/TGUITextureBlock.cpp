// Unit 0x7F283730-0x7F2839A4 (was toshi/TGUITextureBlock.cpp): TGUITextureBlock
// (include/toshi/TGUITextureBlock.h), as in OpenBarnyard.

#include <new>
#include "toshi/TGUITextureBlock.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS_NORUNTIME(TGUITextureBlock, PPropertyBlock, 0x10000, 1);

// Nothing uses these (OpenBarnyard notes them in Nicktoons' PS2 version too).
static TPString8Static s_strTexture("texture");
static TPString8Static s_strAllowTransparent("allow_transparent");

TGUITextureBlock::TGUITextureBlock()
    : PPropertyBlock(TPString8::Create(TStringPools::GetTPString8Pool(), "textures"), Priority(1))
{
}

TGUITextureBlock::~TGUITextureBlock()
{
}

TBOOL TGUITextureBlock::Load(PPropertyReader *a_pReader)
{
    PProperties *pProperties = a_pReader->LoadPropertyBlock();
    if (pProperties)
        delete pProperties;

    return TTRUE;
}

TBOOL TGUITextureBlock::Save(PPropertyWriter *a_pWriter)
{
    return TTRUE;
}
