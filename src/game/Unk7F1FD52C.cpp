// Unit 0x7F1FD52C-0x7F1FD720: the ice cubes the freeze ray makes
// (include/game/TUnk80195DA0.h): four AIceCube entities made up front and
// handed out to the entities it hits.

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk80195DA0.h"
#include "game/AIceCube.h"

// ANTEntityManager's creation function. ANTEntityManager.h is not included:
// its stripped inline members would add their strings to this unit's .rodata,
// which the original's doesn't have.
class ANTEntityManager;
extern ANTEntityManager *g_pEntityManager __asm__("_t10TSingleton1Z16ANTEntityManager.ms_pSingleton");
ANTWorldEntity *Unk7F080774(ANTEntityManager *a_pManager, TClass *a_pClass) __asm__("Unk7F080774__16ANTEntityManagerP6TClass");

TUnk80195DA0::TUnk80195DA0()
{
    for (TINT i = 0; i < 4; i++) {
        m_apCubes[i] = (AIceCube *)Unk7F080774(g_pEntityManager, &AIceCube::ms_oClass);
        m_apCubes[i]->Unk7F0823C4(TFALSE);
    }
}

void TUnk80195DA0::Unk7F1FD598(ANTWorldEntity *a_pEntity)
{
    AIceCube *pCube = FindCube(a_pEntity);
    if (pCube == TNULL) {
        pCube = FindFreeCube();
        if (pCube != TNULL) {
            pCube->Unk7F1FC59C(a_pEntity);
            a_pEntity->Unk7F084714(1);
        }
    } else {
        pCube->Unk7F1FC89C();
    }
    a_pEntity->m_pUnk38 = pCube;
}

void TUnk80195DA0::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 4; i++)
        m_apCubes[i]->Unk7F082B5C(a_fDeltaTime);
}

AIceCube *TUnk80195DA0::FindFreeCube()
{
    for (TINT i = 0; i < 4; i++) {
        AIceCube *pCube = m_apCubes[i];
        if (!pCube->IsInUse())
            return pCube;
    }
    return TNULL;
}

AIceCube *TUnk80195DA0::FindCube(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < 4; i++) {
        AIceCube *pCube = m_apCubes[i];
        if (a_pEntity == pCube->m_pUnk210)
            return pCube;
    }
    return TNULL;
}

TUnk80195DA0::~TUnk80195DA0()
{
}
