#ifndef TOSHI_TTASK_H
#define TOSHI_TTASK_H

#include "toshi/TObject.h"
#include "toshi/TRefCounted.h"
#include "toshi/TNodeTree.h"

// A task of the scheduler (OpenBarnyard's TTask, 0x20 bytes): TObject (its
// vtable pointer at 0), a reference count at 0x4, the tree node at 0x8 and
// the state at 0x1C. The code is in src/toshi/TTask.cpp.
class TTask : public TObject, public TRefCounted, public TNodeTree<TTask>::TNode {
    TDECLARE_CLASS();

public:
    enum State {
        State_Created = 1 << 0,
        State_Active = 1 << 1,
        State_Dying = 1 << 2,
    };

    TTask();
    virtual ~TTask() = 0;
    virtual TBOOL Create();
    virtual TBOOL CreateFailed();
    virtual TBOOL Reset();
    virtual TBOOL OnCreate();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnPreDestroy();
    virtual void OnDestroy();
    virtual TBOOL OnChildDying(TTask *a_pChild);
    virtual void OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask);
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Activate(TBOOL a_bActivate);
    // Out of line here (inline in OpenBarnyard).
    TBOOL IsCreated() const;
    TBOOL IsActive() const;
    TBOOL IsDying() const;

    TUINT32 m_State; // 0x1C
};

#endif
