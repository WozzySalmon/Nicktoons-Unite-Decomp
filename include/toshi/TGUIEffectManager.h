#ifndef TOSHI_TGUIEFFECTMANAGER_H
#define TOSHI_TGUIEFFECTMANAGER_H

#include "toshi/TObject.h"

// A GUI effect manager with no data of its own (0x4 bytes). It is created
// through TClass, as in OpenJPOG's TGuiInterface.
class TGUIEffectManager : public TObject {
    TDECLARE_CLASS();

public:
    TGUIEffectManager();
    virtual ~TGUIEffectManager();
};

#endif
