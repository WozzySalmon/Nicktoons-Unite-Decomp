// Unit 0x7F2ABC10-0x7F2ABEBC (was toshi/TInputGCInterface.cpp): TInputGCInterface
// (include/toshi/TInputGCInterface.h).

#include <new>
#include "toshi/TInputGCInterface.h"
#include "toshi/TInputGCDeviceController.h"

TDEFINE_CLASS(TInputGCInterface, TInputInterface, 0x10000, 4);

TInputGCInterface::TInputGCInterface()
{
}

TInputGCInterface::~TInputGCInterface()
{
    Deinitialise();
}

TBOOL TInputGCInterface::Initialise()
{
    for (TINT i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        TInputGCDeviceController *pController = new TInputGCDeviceController();
        AddDevice(pController);
        if (pController->Initialise(i))
            pController->Acquire();
    }
    return TTRUE;
}

TBOOL TInputGCInterface::Deinitialise()
{
    PADReset(PAD_CHAN0_BIT | (PAD_CHAN0_BIT >> 1) | (PAD_CHAN0_BIT >> 2) | (PAD_CHAN0_BIT >> 3));
    return ReleaseAllDevices();
}
