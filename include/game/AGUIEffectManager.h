#ifndef GAME_AGUIEFFECTMANAGER_H
#define GAME_AGUIEFFECTMANAGER_H

#include "toshi/TTask.h"
#include "toshi/TSingleton.h"
#include "toshi/T2DList.h"

// An effect on the manager's list: the two list links, a mode (1 fades in,
// 2 fades out), the time left and the whole time. Its vtable pointer follows
// its data, at 0x14. The two callbacks have no name in this unit.
class TUnk7F034800Effect : public T2GenericDList::Node {
public:
    TUINT32 m_uiMode;     // 0x8
    TFLOAT m_fTime;       // 0xC
    TFLOAT m_fDuration;   // 0x10

    virtual ~TUnk7F034800Effect() {}

    virtual TBOOL Unk1(TFLOAT a_fValue) = 0;
    virtual void Unk2(TINT a_iValue) = 0;
};

// The list of effects. Begin and End are out of line (their names are the
// original's, from the template copies in this unit).
class TUnk7F0349AC {
public:
    class Iterator {
    public:
        Iterator(T2GenericDList::Node *a_pNode) : m_pNode(a_pNode) {}
        ~Iterator() {}

        TBOOL operator!=(const Iterator &a_rOther) const { return m_pNode != a_rOther.m_pNode; }

        T2GenericDList::Node *m_pNode;
    };

    Iterator Begin() const __asm__("fn_7F0349AC");
    Iterator End() const __asm__("fn_7F0349BC");

    T2GenericDList::Node m_oRoot; // 0x0
};

// A task that keeps a list of GUI effects and updates them every frame.
// TTask is 0x20 bytes, the singleton base 4, then the list root.
class AGUIEffectManager : public TTask, public TSingleton<AGUIEffectManager> {
    TDECLARE_CLASS();

public:
    AGUIEffectManager();
    virtual ~AGUIEffectManager();

    virtual TBOOL OnCreate();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnDestroy();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TBOOL Unk7F0348D0(TUnk7F034800Effect *a_pEffect) __asm__("fn_7F0348D0");

    TUnk7F0349AC m_List; // 0x24
};

#endif
