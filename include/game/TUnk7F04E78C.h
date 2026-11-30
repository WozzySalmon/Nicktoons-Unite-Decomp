#ifndef GAME_TUNK7F04E78C_H
#define GAME_TUNK7F04E78C_H

#include "toshi/Defines.h"
#include "toshi/TRenderContext.h"

// The model data a world mesh gets in AWorldMeshHAL::Unk7F04E78C, with only
// the fields the mesh and the shader read. Its implementation is in another
// unit, which is still the original's code.
class TUnk7F04E78C {
public:
    TSphere m_oSphere;         // 0x0: the cull sphere
    const void *m_apUnk10[4]; // 0x10
    void *m_pUnk20;        // 0x20: flushed with the cache
    TUINT32 m_uiUnk24;     // 0x24: its size
    TUINT8 m_aUnk28[8];    // 0x28
    TUINT8 m_auiUnk30[4];  // 0x30
};

#endif
