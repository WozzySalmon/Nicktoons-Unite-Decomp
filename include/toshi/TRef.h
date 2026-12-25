#ifndef TOSHI_TREF_H
#define TOSHI_TREF_H

#include "toshi/Defines.h"

// A counted pointer, as in OpenBarnyard's TRef: the copy increments the
// target's reference count and the destructor decrements it, deleting the
// target when it reaches zero.
template <class T>
class TRef {
public:
    TRef() { m_pPtr = TNULL; }
    // Stores the pointer and counts it, with no compare (TGUIManager's
    // constructor; the copy constructor compares, as in ATimmyWeapon).
    explicit TRef(T *a_pPtr)
    {
        m_pPtr = a_pPtr;
        Increment();
    }
    // Through operator=, which reads a_rOther's pointer twice: once a copy
    // source sits in a saved register (three GetModelRef() temporaries in
    // AAnimationBreakpointParticles' Execute) the store rereads it.
    TRef(const TRef &a_rOther)
    {
        m_pPtr = TNULL;
        *this = a_rOther;
    }
    // Releasing is an assignment of null: the original's release code
    // stores the new value and then tests it for the increment, even
    // when it is a known 0 (~AWeapon, ABoxGhost's temporaries).
    ~TRef() { *this = (T *)TNULL; }

    // The other pointer is read first (AAnimatableObject's AAnimatableObject::CreateFromModel loads
    // it before its own) and again after the release (AWeaponWaterSpray's
    // AWeaponWaterSpray::SetModel reloads it: the delete could have changed it). The new
    // reference is added through that second read, held in a local: testing
    // the stored member instead (OpenBarnyard's Increment) lets GCC see that
    // a GetString8 test after a TPString8 copy is the same test and jump
    // straight to the empty string; the original doesn't
    // (ANickToonsWorldState's fn_7F06EE14, ASoundBank::LoadBank).
    TRef &operator=(const TRef &a_rOther)
    {
        T *pOther = a_rOther.m_pPtr;
        if (m_pPtr != pOther) {
            Destroy();
            T *pNew = a_rOther.m_pPtr;
            m_pPtr = pNew;
            if (pNew)
                pNew->IncRefCount();
        }
        return *this;
    }

    T *Get() const { return m_pPtr; }
    operator T *() const { return m_pPtr; }
    T *operator->() const { return m_pPtr; }

    TRef &operator=(T *a_pPtr)
    {
        T *pOther = a_pPtr;
        if (m_pPtr != pOther) {
            Destroy();
            m_pPtr = pOther;
            Increment();
        }
        return *this;
    }

    // Drops the reference and empties the pointer, with no assignment's
    // increment test (PPropertyValue's release of a PProperties value).
    void Release()
    {
        if (m_pPtr) {
            if (m_pPtr->DecRefCount() == 0)
                m_pPtr->Delete();
            m_pPtr = TNULL;
        }
    }

private:
    void Create(T *a_pPtr)
    {
        if (m_pPtr != a_pPtr) {
            Destroy();
            m_pPtr = a_pPtr;
            Increment();
        }
    }
    void Increment()
    {
        if (m_pPtr)
            m_pPtr->IncRefCount();
    }
    void Destroy()
    {
        // T's Delete: TObject's virtual one for TObject classes (vtable slot
        // 1, no null test), AModelInstance's inline `delete this` (a null
        // test, then its virtual destructor through the vtable at 0xB8).
        if (m_pPtr && m_pPtr->DecRefCount() == 0)
            m_pPtr->Delete();
    }

public:
    // Public: TPString8 holds its pooled string in a TRef, and code that
    // compares pooled pointers or empties a string without a release
    // reaches it directly (APropShakable, AShakableSpawn).
    T *m_pPtr;
};

#endif
