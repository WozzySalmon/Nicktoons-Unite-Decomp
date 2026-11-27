#ifndef TOSHI_TRESOURCE_H
#define TOSHI_TRESOURCE_H

#include "toshi/TObject.h"
#include "toshi/TNodeTree.h"

class TRenderInterface;

// Toshi's render resource (0x2C bytes), as in OpenBarnyard: a TObject in the
// renderer's resource tree. Unlike OpenBarnyard's, it doesn't keep its
// renderer (GetRenderer returns the renderer's singleton) and has five of
// its seven virtual functions (no TryInvalidate/TryValidate). The code is
// in src/toshi/TResource.cpp.
class TResource : public TObject, public TNodeTree<TResource>::TNode {
    TDECLARE_CLASS();

public:
    enum {
        STATE_VALID = 1 << 0,
        STATE_CREATED = 1 << 1,
        STATE_DYING = 1 << 2,
        STATE_EXTERNAL = 1 << 3,
        STATE_DEAD = 1 << 4,
        STATE_SCENEOBJECT = 1 << 5,
    };

    enum { MAXNAMELEN = 14 };

    TResource();
    virtual ~TResource();

    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void DestroyResource();
    virtual void OnDestroy();

    TRenderInterface *GetRenderer() const;
    void SetName(const TCHAR *a_szName);

    TCHAR m_szName[MAXNAMELEN + 1]; // 0x18
    TUINT8 m_eState;                // 0x27
    TUINT32 m_uiUId;                // 0x28
};

// A resource that does nothing (as in OpenBarnyard).
class TNullResource : public TResource {
    TDECLARE_CLASS();

public:
    virtual ~TNullResource() {}
};

#endif
