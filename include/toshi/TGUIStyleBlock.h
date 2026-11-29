#ifndef TOSHI_TGUISTYLEBLOCK_H
#define TOSHI_TGUISTYLEBLOCK_H

#include "toshi/PPropertyBlock.h"

// The "[style]" block of a .gui file: creates a TGUIStyle from the block's
// properties and adds it to the TGUIManager's style instances. As in
// OpenBarnyard (TGUI/TGUIStyleBlock.h).
class TGUIStyleBlock : public PPropertyBlock {
    TDECLARE_CLASS();

public:
    TGUIStyleBlock();
    virtual ~TGUIStyleBlock();

    virtual TBOOL Load(PPropertyReader *a_pReader) __asm__("fn_7F281DC8");
    virtual TBOOL Save(PPropertyWriter *a_pWriter) __asm__("fn_7F281F08");
};

#endif
