// Unit 0x7F2B1AA0-END: TSceneObject.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TNullSceneResource.h"

TDEFINE_CLASS(TSceneObject, TResource, 0x10000, 4);

TDEFINE_CLASS(TNullSceneResource, TSceneObject, 0x10000, 4);

TSceneObject::TSceneObject()
{
    m_uiFlags = 2;
    m_eState |= STATE_SCENEOBJECT;
}

TSceneObject::~TSceneObject()
{
}

TBOOL TSceneObject::Update(TScene &a_rScene)
{
    // pNext starts as TNULL: that store sits between the child load and
    // the loop's copy of it, so CSE keeps the load in pFirst and tests the
    // copy (mr.).
    TResource *pFirst = Child();
    TResource *pNext = TNULL;
    for (TResource *p = pFirst; p != TNULL; p = pNext) {
        pNext = p->Next();
        if (pNext == pFirst)
            pNext = TNULL;
        if (p->m_eState & STATE_SCENEOBJECT)
            ((TSceneObject *)p)->Update(a_rScene);
    }
    return TTRUE;
}

TBOOL TSceneObject::Render(TScene &a_rScene)
{
    if (m_uiFlags & 2) {
        TResource *pFirst = Child();
        TResource *pNext = TNULL;
        for (TResource *p = pFirst; p != TNULL; p = pNext) {
            pNext = p->Next();
            if (pNext == pFirst)
                pNext = TNULL;
            if ((p->m_eState & STATE_SCENEOBJECT) && ((TSceneObject *)p)->m_uiFlags & 2)
                ((TSceneObject *)p)->Render(a_rScene);
        }
    }
    return TTRUE;
}

TBOOL TSceneObject::CountResources(TResourceCounterView *a_pCounter)
{
    TResource *pFirst = Child();
    TResource *pNext = TNULL;
    for (TResource *p = pFirst; p != TNULL; p = pNext) {
        pNext = p->Next();
        if (pNext == pFirst)
            pNext = TNULL;
        if (p->m_eState & STATE_SCENEOBJECT)
            ((TSceneObject *)p)->CountResources(a_pCounter);
        else
            a_pCounter->m_uiCount += 1;
    }
    return TTRUE;
}

void TSceneObject::Unk7F2B1D90(TMatrix44 *a_pMatrix)
{
    a_pMatrix->Identity();
}

TNullSceneResource::TNullSceneResource()
{
}

TNullSceneResource::~TNullSceneResource()
{
}
