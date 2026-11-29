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
    explicit TRef(T *a_pPtr)
    {
        m_pPtr = TNULL;
        Create(a_pPtr);
    }
    TRef(const TRef &a_rOther)
    {
        m_pPtr = TNULL;
        Create(a_rOther.m_pPtr);
    }
    ~TRef() { Destroy(); }

    TRef &operator=(const TRef &a_rOther)
    {
        T *pOther = a_rOther.m_pPtr;
        if (m_pPtr != pOther) {
            Destroy();
            m_pPtr = pOther;
            Increment();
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
        if (m_pPtr && m_pPtr->DecRefCount() == 0)
            m_pPtr->Delete();
        m_pPtr = TNULL;
    }

    T *m_pPtr;
};

#endif
