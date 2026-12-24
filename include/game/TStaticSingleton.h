#ifndef GAME_TSTATICSINGLETON_H
#define GAME_TSTATICSINGLETON_H

// A 4-byte base like TSingleton, for classes whose static pointer is a
// named static member (declared with an `__asm__` label) instead of the
// template's: the base constructor stores the object in T::ms_pSingleton
// before the derived constructor stores its vtable.
template <class T>
class TStaticSingleton {
public:
    TStaticSingleton() { T::ms_pSingleton = static_cast<T *>(this); }
};

// The same with a destructor that clears the pointer after the members'
// destructors have run.
template <class T>
class TStaticSingletonCleared : public TStaticSingleton<T> {
public:
    ~TStaticSingletonCleared() { T::ms_pSingleton = TNULL; }
};

#endif
