#ifndef TOSHI_TGUITEXTUREANIMATIONBLOCK_H
#define TOSHI_TGUITEXTUREANIMATIONBLOCK_H

#include "toshi/PPropertyBlock.h"

// The "[textureanimations]" block of a .gui file: reads the animated texture
// sections and adds them to the TGUIManager. As in OpenBarnyard
// (TGUI/TGUITextureAnimationBlock.h). The code is in
// toshi/TGUITextureAnimationBlock.cpp once linked.
class TGUITextureAnimationBlock : public PPropertyBlock {
    TDECLARE_CLASS();

public:
    TGUITextureAnimationBlock();
    virtual ~TGUITextureAnimationBlock();

    virtual TBOOL Load(PPropertyReader *a_pReader);
    virtual TBOOL Save(PPropertyWriter *a_pWriter);
};

#endif
