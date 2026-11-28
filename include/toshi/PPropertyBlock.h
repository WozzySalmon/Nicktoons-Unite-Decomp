#ifndef TOSHI_PPROPERTYBLOCK_H
#define TOSHI_PPROPERTYBLOCK_H

#include "toshi/TObject.h"
#include "toshi/TRefCounted.h"
#include "toshi/TPString8.h"

class PPropertyReader;
class PPropertyWriter;

// The handler of a "[name]" block of a text properties file (the .gui
// files), from Toshi's PPropertyParser plugin; as in OpenBarnyard
// (Plugins/PPropertyParser/PPropertyBlock.h). The code is in
// src/toshi/PPropertyBlock.cpp.
class PPropertyBlock : public TObject, public TRefCounted {
    TDECLARE_CLASS();

public:
    // The values are unknown: the GUI's blocks pass them to the constructor.
    enum Priority {
    };

    PPropertyBlock(const TPString8 &a_rcName, Priority a_ePriority);
    virtual ~PPropertyBlock();

    // Reads the block's content (its "[name]" header is read already).
    virtual TBOOL Load(PPropertyReader *a_pReader) = 0;
    // Writes the block, header included.
    virtual TBOOL Save(PPropertyWriter *a_pWriter) = 0;

    TPString8 m_strName;   // 0x08
    Priority m_ePriority;  // 0x0C
};

#endif
