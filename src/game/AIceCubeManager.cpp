// Unit 0x7F1FD52C-0x7F1FD720: the ice cubes the freeze ray makes
// (include/game/AIceCubeManager.h): four AIceCube entities made up front and
// handed out to the entities it hits.

#include <new>
#include "toshi/TMemory.h"
#include "game/AIceCubeManager.h"
#include "game/AIceCube.h"

// ANTEntityManager's creation function. ANTEntityManager.h is not included:
// its stripped inline members would add their strings to this unit's .rodata,
// which the original's doesn't have.
class ANTEntityManager;
extern ANTEntityManager *g_pEntityManager __asm__("_t10TSingleton1Z16ANTEntityManager.ms_pSingleton");
ANTWorldEntity *CreateEntity(ANTEntityManager *a_pManager, TClass *a_pClass) __asm__("CreateEntity__16ANTEntityManagerP6TClass");

AIceCubeManager::AIceCubeManager()
{
    for (TINT i = 0; i < 4; i++) {
        m_apCubes[i] = (AIceCube *)CreateEntity(g_pEntityManager, &AIceCube::ms_oClass);
        m_apCubes[i]->SetInHash(TFALSE);
    }
}

void AIceCubeManager::FreezeEntity(ANTWorldEntity *a_pEntity)
{
    AIceCube *pCube = FindCube(a_pEntity);
    if (pCube == TNULL) {
        pCube = FindFreeCube();
        if (pCube != TNULL) {
            pCube->Freeze(a_pEntity);
            a_pEntity->OnFrozen(1);
        }
    } else {
        pCube->Shatter();
    }
    a_pEntity->m_pIceCube = pCube;
}

void AIceCubeManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 4; i++)
        m_apCubes[i]->Tick(a_fDeltaTime);
}

AIceCube *AIceCubeManager::FindFreeCube()
{
    for (TINT i = 0; i < 4; i++) {
        AIceCube *pCube = m_apCubes[i];
        if (!pCube->IsInUse())
            return pCube;
    }
    return TNULL;
}

AIceCube *AIceCubeManager::FindCube(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < 4; i++) {
        AIceCube *pCube = m_apCubes[i];
        if (a_pEntity == pCube->m_pUnk210)
            return pCube;
    }
    return TNULL;
}

AIceCubeManager::~AIceCubeManager()
{
}
