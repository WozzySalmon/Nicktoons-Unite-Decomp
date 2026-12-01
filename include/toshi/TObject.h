#ifndef TOSHI_TOBJECT_H
#define TOSHI_TOBJECT_H

#include "toshi/TClass.h"
#include "toshi/TMemory.h"

// Toshi's base class for objects with run-time type information (as in
// OpenJPOG and OpenBarnyard). It has no data: the vtable pointer is at 0, and
// the vtable has GetClass, Delete and the destructor. Code in toshi/TObject.cpp.
class TObject {
public:
    TObject();
    virtual TClass *GetClass() const;
    virtual void Delete(); // calls the destructor with 3 (destroy and free)
    virtual ~TObject();

    static TObject *CreateTObject();
    static TObject *CreateTObjectInPlace(void *a_pPtr);
    static void InitialiseClass();
    static void DeinitialiseClass();
    static TClass ms_oClass; // "TObject"

    // Inline in OpenBarnyard. TSTRIPPED drops the copy GCC writes in
    // toshi/TObject.cpp (the original linker removed it).
    TBOOL IsExactly(const TClass *a_pClass) const TSTRIPPED;
    TBOOL IsA(const TClass *a_pClass) const TSTRIPPED;
};

inline TBOOL TObject::IsExactly(const TClass *a_pClass) const { return GetClass() == a_pClass; }
inline TBOOL TObject::IsA(const TClass *a_pClass) const { return GetClass()->IsA(a_pClass); }

// Declares a class's TClass object and the functions it is built from (as
// OpenBarnyard's TDECLARE_CLASS). GetClass is const as in OpenBarnyard: the
// binary can't show it (the code is the same), but it is in every mangled name
// (GetClass__C20ANavigatingComponent, _GLOBAL_.I.GetClass__C...).
#define TDECLARE_CLASS()                                     \
public:                                                      \
    virtual TClass *GetClass() const;                        \
    static TObject *CreateTObject();                         \
    static TObject *CreateTObjectInPlace(void *a_pPtr);      \
    static void InitialiseClass();                           \
    static void DeinitialiseClass();                         \
    static TClass ms_oClass

// Defines them for a class that can't be created at run time (as OpenBarnyard's
// TDEFINE_CLASS_NORUNTIME): both create functions return TNULL.
#define TDEFINE_CLASS_NORUNTIME(CLASS, PARENT, VERSION, ALIGNMENT)                                \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    TObject *CLASS::CreateTObject() { return TNULL; }                                          \
    TObject *CLASS::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }                       \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, &PARENT::ms_oClass, CLASS::CreateTObject,                  \
                            CLASS::CreateTObjectInPlace, CLASS::InitialiseClass,               \
                            CLASS::DeinitialiseClass, VERSION, sizeof(CLASS), ALIGNMENT)

// Defines them for a class that can be created at run time (as OpenBarnyard's
// TDEFINE_CLASS): the create functions use new and placement new.
#define TDEFINE_CLASS(CLASS, PARENT, VERSION, ALIGNMENT)                                          \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    TObject *CLASS::CreateTObject() { return new CLASS(); }                                    \
    TObject *CLASS::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) CLASS(); }        \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, &PARENT::ms_oClass, CLASS::CreateTObject,                  \
                            CLASS::CreateTObjectInPlace, CLASS::InitialiseClass,               \
                            CLASS::DeinitialiseClass, VERSION, sizeof(CLASS), ALIGNMENT)

// Defines only GetClass, the empty initialise functions and the TClass object
// of a class that can be created at run time, for a unit whose constructor
// isn't decompiled yet: its create functions are only declared (they stay the
// original's code). Used by the stubs from tools/gen_class_stubs.py.
#define TDEFINE_CLASS_EXTERN(CLASS, PARENT, VERSION, ALIGNMENT)                                   \
    TDEFINE_CLASS_EXTERN_P(CLASS, &PARENT::ms_oClass, VERSION, ALIGNMENT)
#define TDEFINE_CLASS_EXTERN_NOPARENT(CLASS, VERSION, ALIGNMENT)                                  \
    TDEFINE_CLASS_EXTERN_P(CLASS, TNULL, VERSION, ALIGNMENT)
#define TDEFINE_CLASS_EXTERN_P(CLASS, PARENTCLASS, VERSION, ALIGNMENT)                            \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, PARENTCLASS, CLASS::CreateTObject,                         \
                            CLASS::CreateTObjectInPlace, CLASS::InitialiseClass,               \
                            CLASS::DeinitialiseClass, VERSION, sizeof(CLASS), ALIGNMENT)

// TDEFINE_CLASS_NORUNTIME for a class with no parent class.
#define TDEFINE_CLASS_NORUNTIME_NOPARENT(CLASS, VERSION, ALIGNMENT)                               \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    TObject *CLASS::CreateTObject() { return TNULL; }                                          \
    TObject *CLASS::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }                       \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, TNULL, CLASS::CreateTObject, CLASS::CreateTObjectInPlace,  \
                            CLASS::InitialiseClass, CLASS::DeinitialiseClass, VERSION,         \
                            sizeof(CLASS), ALIGNMENT)

#endif
