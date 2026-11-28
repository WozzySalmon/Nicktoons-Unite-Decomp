#ifndef TOSHI_TINPUTGCINTERFACE_H
#define TOSHI_TINPUTGCINTERFACE_H

#include "toshi/TInputInterface.h"

// The GameCube's input interface (0x34 bytes, no data of its own): it makes
// one pad (TInputGCDeviceController) for each of the four ports. The code is
// in src/toshi/TInputGCInterface.cpp.
class TInputGCInterface : public TInputInterface {
    TDECLARE_CLASS();

public:
    TInputGCInterface();
    virtual ~TInputGCInterface();

    virtual TBOOL Initialise();
    virtual TBOOL Deinitialise();
};

#endif
