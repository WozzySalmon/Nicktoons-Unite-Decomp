#ifndef GAME_TMODELINSTANCEVIEW_H
#define GAME_TMODELINSTANCEVIEW_H

#include "toshi/Defines.h"

class AModelInstanceView;
class TModelInstance;

class TModelMeshCountView {
public:
    TUINT8 m_aUnk0[0x8];                    // 0x0
    TINT m_iNumLODs;                           // 0x8
    TUINT8 m_aUnkC[0x24];                   // 0xC
    TINT m_iNumMeshes;                          // 0x30
};

// The object at +0x4 of the argument of PreRenderCallback (moved here from
// game/ATerrainInterface.h so files can use it without that header's
// strings). Its callback slots are at +0x8 and +0xC.
class TModelInstanceView {
public:
    void UpdateState() __asm__("UpdateState__17TSkeletonInstance");

    TModelMeshCountView *m_pModel;                 // 0x0
    AModelInstanceView *m_pSkeletonInstance;                // 0x4
    typedef void (*t_Callback)(TModelInstance *);
    t_Callback m_fnPreRenderCb;                            // 0x8
    void (*m_fnCustomRenderCb)();                   // 0xC
    void *m_pCustomRenderCbUserData;                         // 0x10
};

#endif
