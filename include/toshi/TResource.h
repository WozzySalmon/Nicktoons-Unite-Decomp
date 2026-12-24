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
    TBOOL IsDying() const TSTRIPPED;

    TCHAR m_szName[MAXNAMELEN + 1]; // 0x18
    TUINT8 m_eState;                // 0x27
    TUINT32 m_uiUId;                // 0x28
};

inline TBOOL TResource::IsDying() const
{
    return m_eState & STATE_DYING;
}

// The renderer's resource tree (TRenderInterface::m_Resources): Toshi's
// TNodeTree<TResource> as the original compiled it. Remove (with the flag
// that moves the children to the parent) is a real call, written in
// game/ATerrainInterface.cpp. Insert adds the node as the last child, through
// InsertBefore when the parent has children (as OpenToshi's InsertBefore).
class TResourceTree : public TNodeTree<TResource> {
public:
    // Defined in toshi/TRenderInterface.h after TRenderInterface (see there).
    ~TResourceTree();

    TResource *Remove(TResource *a_pNode, TBOOL a_bFlag);

    void InsertBefore(TResource *a_pSibling, TResource *a_pNode)
    {
        a_pNode->m_Tree = this;
        a_pNode->m_Next = a_pSibling;
        a_pNode->m_Prev = a_pSibling->m_Prev;
        a_pNode->m_Prev->m_Next = a_pNode;
        a_pSibling->m_Prev = a_pNode;
        a_pNode->m_Parent = a_pSibling->m_Parent;
        m_Count += 1;
    }

    void Insert(TResource *a_pParent, TResource *a_pNode)
    {
        Remove(a_pNode, TFALSE);
        TResource *pFirst = a_pParent->Child();
        if (pFirst != TNULL) {
            InsertBefore(pFirst, a_pNode);
        } else {
            a_pParent->m_Child = a_pNode;
            m_Count += 1;
        }
        a_pNode->m_Parent = a_pParent;
        a_pNode->m_Tree = this;
    }

    // Takes the node out of its tree and adds it to a_pParent (the root if
    // a_pParent is TNULL).
    void ReInsert(TResource *a_pParent, TResource *a_pNode)
    {
        Remove(a_pNode, TFALSE);
        if (a_pParent == TNULL)
            Insert(GetRoot(), a_pNode);
        else
            Insert(a_pParent, a_pNode);
    }
};

// A resource that does nothing (as in OpenBarnyard).
class TNullResource : public TResource {
    TDECLARE_CLASS();

public:
    virtual ~TNullResource() {}
};

#endif
