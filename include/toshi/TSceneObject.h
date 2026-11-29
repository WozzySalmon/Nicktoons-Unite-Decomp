#ifndef TOSHI_TSCENEOBJECT_H
#define TOSHI_TSCENEOBJECT_H

#include "toshi/TMatrix44.h"
#include "toshi/TResource.h"

// The TScene passed to Update/Render is only used as an opaque argument here.
class TScene;
class TUnk7F2B1D08 {
public:
    TUINT8 m_aUnk[0x2c];
    TUINT32 m_uiFlags; // 0x2c
};

// A resource that can be attached to a scene, as in OpenJPOG's TSceneObject:
// four bytes of flags after TResource, and four virtual functions that walk
// its children. The code is in src/game/TSceneObject.cpp.
class TSceneObject : public TResource {
    TDECLARE_CLASS();

public:
    TSceneObject();
    virtual ~TSceneObject();

    virtual TBOOL Update(TScene &a_rScene) __asm__("fn_7F2B1C00");
    virtual TBOOL Render(TScene &a_rScene) __asm__("fn_7F2B1C78");
    virtual TBOOL Unk7F2B1D08(TUnk7F2B1D08 *a_pUnk) __asm__("fn_7F2B1D08");
    virtual void Unk7F2B1D90(TMatrix44 *a_pMatrix) __asm__("fn_7F2B1D90");

    TUINT32 m_uiFlags; // 0x2c, FLAGS_UNK2 in OpenJPOG
};

#endif
