#ifndef GAME_AICECUBEMANAGER_H
#define GAME_AICECUBEMANAGER_H

#include "toshi/Defines.h"

class AIceCube;
class ANTWorldEntity;
class AIceCubeManager;

// The empty first base that stores the object in g_pIceCubeManager before the
// vtable pointer is set.
class AIceCubeManagerSingleton {
public:
    AIceCubeManagerSingleton();
    ~AIceCubeManagerSingleton();
};

// The ice cubes of the freeze ray (0x18 bytes, code in
// game/AIceCubeManager.cpp): four AIceCube entities made up front and handed
// out to the entities the ray hits.
class AIceCubeManager : public AIceCubeManagerSingleton {
public:
    AIceCubeManager();
    virtual ~AIceCubeManager(); // fn_7F1FD6E4

    // Freezes a_pEntity: gives it a free cube, or grows the one it has.
    void FreezeEntity(ANTWorldEntity *a_pEntity);
    void Update(TFLOAT a_fDeltaTime);
    // The first cube not in use (TNULL if all four are).
    AIceCube *FindFreeCube();
    // The cube a_pEntity is frozen in (TNULL if none).
    AIceCube *FindCube(ANTWorldEntity *a_pEntity);

    static AIceCubeManager *ms_pSingleton __asm__("g_pIceCubeManager");

    AIceCube *m_apCubes[4]; // 0x4
};

inline AIceCubeManagerSingleton::AIceCubeManagerSingleton()
{
    AIceCubeManager::ms_pSingleton = static_cast<AIceCubeManager *>(this);
}

inline AIceCubeManagerSingleton::~AIceCubeManagerSingleton()
{
    AIceCubeManager::ms_pSingleton = TNULL;
}

#endif
