#ifndef TOSHI_TGUIDIALOGBLOCK_H
#define TOSHI_TGUIDIALOGBLOCK_H

#include "toshi/PPropertyBlock.h"

// The "[dialog]" block of a .gui file: as in OpenBarnyard
// (TGUI/TGUIDialogBlock.h), it creates the top-level TGUIWidget named by the
// block and adds it to TGUIManager's top-level instances. The code is in
// src/toshi/TGUIDialogBlock.cpp.
class TGUIDialogBlock : public PPropertyBlock {
    TDECLARE_CLASS();

public:
    TGUIDialogBlock();
    virtual ~TGUIDialogBlock();

    virtual TBOOL Load(PPropertyReader *a_pReader);
    virtual TBOOL Save(PPropertyWriter *a_pWriter);
};

#endif
