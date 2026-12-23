#ifndef GAME_AAINETWORKPROBEENTITY_H
#define GAME_AAINETWORKPROBEENTITY_H

// The entity the AI network's link builder probes the world with: a plain
// world entity with a green colour. game/AAINetwork.cpp makes one and has its
// vtables (0x800965D0) and destructor. game/ANetworkEditState.cpp has a second
// copy of the vtables (0x80097108), left by a stripped function; the linker
// left out its destructor. That unit defines
// AAINETWORKPROBEENTITY_SECOND_COPY and has #pragma implementation of this
// header: its vtables are then global and use the first copy's destructor. It
// gets no constructor here, because the unit would write out a copy of it.
#include "game/ANTWorldEntity.h"

#ifdef AAINETWORKPROBEENTITY_SECOND_COPY
#pragma interface
#define AAINETWORKPROBEENTITY_COPY TSTRIPPED
#else
#define AAINETWORKPROBEENTITY_COPY
#endif

class AAINetworkProbeEntity : public ANTWorldEntity {
public:
#ifndef AAINETWORKPROBEENTITY_SECOND_COPY
    AAINetworkProbeEntity() { Unk7F082B04(TVector4(0.15f, 0.6f, 0.15f, 1.0f)); }
#endif
    virtual ~AAINetworkProbeEntity() AAINETWORKPROBEENTITY_COPY;
};

inline AAINetworkProbeEntity::~AAINetworkProbeEntity() {}

#endif
