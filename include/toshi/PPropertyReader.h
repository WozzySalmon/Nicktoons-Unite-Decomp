#ifndef TOSHI_PPROPERTYREADER_H
#define TOSHI_PPROPERTYREADER_H

#include "toshi/TObject.h"

// The parts of the property parser's reader and property list that the GUI
// code uses so far (OpenBarnyard's Plugins/PPropertyParser), not decompiled
// yet: the functions keep their addresses' names.
class PProperties : public TObject {
public:
    virtual ~PProperties();
};

class PPropertyReader {
public:
    // Reads the properties of a block.
    PProperties *LoadPropertyBlock() __asm__("fn_7F288658");
};

#endif
