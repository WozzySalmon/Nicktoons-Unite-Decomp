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

inline TBOOL TSceneObject::Update(TScene &a_rScene)
{
    TResource *pFirst = Child();
    if (pFirst != TNULL) {
        TResource *p = pFirst;
        do {
            TResource *pNext = p->Next();
            if (pNext == pFirst)
                pNext = TNULL;
            if (p->m_eState & STATE_SCENEOBJECT)
                ((TSceneObject *)p)->Update(a_rScene);
            p = pNext;
        } while (p != TNULL);
    }
    return TTRUE;
}

inline TBOOL TSceneObject::Render(TScene &a_rScene)
{
    if (m_uiFlags & 2) {
        TResource *pFirst = Child();
        if (pFirst != TNULL) {
            TResource *p = pFirst;
            do {
                TResource *pNext = p->Next();
                if (pNext == pFirst)
                    pNext = TNULL;
                if ((p->m_eState & STATE_SCENEOBJECT) && ((TSceneObject *)p)->m_uiFlags & 2)
                    ((TSceneObject *)p)->Render(a_rScene);
                p = pNext;
            } while (p != TNULL);
        }
    }
    return TTRUE;
}

inline TBOOL TSceneObject::Unk7F2B1D08(TUnk7F2B1D08 *a_pUnk)
{
    TResource *pFirst = Child();
    if (pFirst != TNULL) {
        TResource *p = pFirst;
        do {
            TResource *pNext = p->Next();
            if (pNext == pFirst)
                pNext = TNULL;
            if ((p->m_eState & STATE_SCENEOBJECT))
                ((TSceneObject *)p)->Unk7F2B1D08(a_pUnk);
            else
                a_pUnk->m_uiFlags += 1;
            p = pNext;
        } while (p != TNULL);
    }
    return TTRUE;
}

inline void TSceneObject::Unk7F2B1D90(TMatrix44 *a_pMatrix)
{
    a_pMatrix->Identity();
}

TNullSceneResource::TNullSceneResource()
{
}

TNullSceneResource::~TNullSceneResource()
{
}
