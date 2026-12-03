#ifndef GAME_TUNKSINGLETONBASE_H
#define GAME_TUNKSINGLETONBASE_H

// A 4-byte base like TSingleton, for classes whose static pointer is a
// named static member (declared with an `__asm__` label) instead of the
// template's: the base constructor stores the object in T::ms_pSingleton
// before the derived constructor stores its vtable.
template <class T>
class TUnkSingletonBase {
public:
    TUnkSingletonBase() { T::ms_pSingleton = static_cast<T *>(this); }
};

// The same with a destructor that clears the pointer after the members'
// destructors have run.
template <class T>
class TUnkSingletonBaseD : public TUnkSingletonBase<T> {
public:
    ~TUnkSingletonBaseD() { T::ms_pSingleton = TNULL; }
};

#endif
