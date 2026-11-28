#ifndef TOSHI_TGUITEXTUREBLOCK_H
#define TOSHI_TGUITEXTUREBLOCK_H

#include "toshi/PPropertyBlock.h"

// The "[textures]" block of a .gui file: the texture factory loads the
// textures, so the block is read and ignored. As in OpenBarnyard
// (TGUI/TGUITextureBlock.h); the code is in src/toshi/TGUITextureBlock.cpp.
class TGUITextureBlock : public PPropertyBlock {
    TDECLARE_CLASS();

public:
    TGUITextureBlock();
    virtual ~TGUITextureBlock();

    virtual TBOOL Load(PPropertyReader *a_pReader);
    virtual TBOOL Save(PPropertyWriter *a_pWriter);
};

#endif
