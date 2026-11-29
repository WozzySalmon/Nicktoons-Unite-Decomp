#ifndef TOSHI_TGUITEXTURESECTIONBLOCK_H
#define TOSHI_TGUITEXTURESECTIONBLOCK_H

#include "toshi/PPropertyBlock.h"

class PPropertyReader;
class PPropertyWriter;

// The definition block of the "[texturesections]" part of a .gui file, as in
// OpenBarnyard (TGUI/TGUITextureSectionBlock.h). The code is in
// src/toshi/TGUITextureSectionBlock.cpp.
class TGUITextureSectionBlock : public PPropertyBlock {
    TDECLARE_CLASS();

public:
    TGUITextureSectionBlock();
    virtual ~TGUITextureSectionBlock();

    virtual TBOOL Load(PPropertyReader *a_pReader);
    virtual TBOOL Save(PPropertyWriter *a_pWriter);
};

#endif
