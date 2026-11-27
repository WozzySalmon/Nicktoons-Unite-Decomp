// Unit 0x7F293F68-0x7F29463C: Toshi's TObject.cpp, with the TClass code in it
// (as in OpenJPOG). The three functions before it (0x7F293CE8-0x7F293F68, unit
// toshi/Unk7F293CE8.cpp) turn bit flags into text and are from another file.

#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"

// The original's .rodata has the string "TObject" before TObject's vtable, so
// something in the file used it before the vtable was written (at the end of
// the file). An inline function that is never emitted does that: the compiler
// writes its string where it reads it. The real function is unknown.
static inline const TCHAR *GetTObjectClassName() { return "TObject"; }

TClass *TObject::GetClass() const { return &ms_oClass; }
TObject *TObject::CreateTObject() { return new TObject(); }
TObject *TObject::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) TObject(); }
void TObject::InitialiseClass() {}
void TObject::DeinitialiseClass() {}
TClass TObject::ms_oClass("TObject", TNULL, TObject::CreateTObject, TObject::CreateTObjectInPlace,
                          TObject::InitialiseClass, TObject::DeinitialiseClass, 0x20000,
                          sizeof(TObject), 4);

TClass::TClass(const TCHAR *a_szName, TClass *a_pParent, CreateObject_t a_fnCreate,
               CreateObjectInPlace_t a_fnCreateInPlace, Initialise_t a_fnInitialise,
               Deinitialise_t a_fnDeinitialise, TUINT32 a_uiVersion, TUINT32 a_uiClassSize,
               TUINT32 a_uiClassAlignment)
{
    m_szName = a_szName;
    m_fnCreate = a_fnCreate;
    m_fnCreateInPlace = a_fnCreateInPlace;
    m_fnInitialise = a_fnInitialise;
    m_fnDeinitialise = a_fnDeinitialise;
    m_pParent = a_pParent;
    m_uiVersion = a_uiVersion;
    m_uiClassSize = a_uiClassSize;
    m_uiClassAlignment = a_uiClassAlignment;
    m_bInitialised = TFALSE;
    AttachClassToParent();
}

TClass::~TClass()
{
    DetachClassFromParent();
    m_pLastAttached = TNULL;
    m_pPrevious = TNULL;
    m_pParent = TNULL;
    if (m_bInitialised == TTRUE) {
        Deinitialize();
    }
}

TBOOL TClass::operator==(const TClass &a_rClass) const
{
    return m_szName == a_rClass.m_szName;
}

TObject *TClass::CreateObject() const
{
    if (m_fnCreate != TNULL) {
        return m_fnCreate();
    }
    return TNULL;
}

void TClass::Initialize()
{
    if (m_fnInitialise) {
        m_fnInitialise();
        m_bInitialised = TTRUE;
    }
}

void TClass::Deinitialize()
{
    if (m_fnDeinitialise) {
        m_bInitialised = TFALSE;
        m_fnDeinitialise();
    }
}

TClass *TClass::GetParent() const
{
    return m_pParent;
}

const TCHAR *TClass::GetName() const
{
    return m_szName;
}

TBOOL TClass::IsA(const TClass *a_pClass) const
{
    if (a_pClass->m_pLastAttached == TNULL) {
        return this == a_pClass;
    }
    for (const TClass *pClass = this; pClass != TNULL; pClass = pClass->GetParent()) {
        if (pClass == a_pClass) {
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TClass::IsAttached() const
{
    if (m_pParent && m_pParent->m_pLastAttached) {
        for (TClass *pClass = m_pParent->m_pLastAttached; pClass != TNULL; pClass = pClass->m_pPrevious) {
            if (pClass == this) {
                return TTRUE;
            }
        }
    }
    return TFALSE;
}

TBOOL TClass::IsInitialized() const
{
    return m_bInitialised;
}

TBOOL TClass::AttachClassToParent()
{
    if (m_pParent && !IsAttached()) {
        m_pPrevious = m_pParent->m_pLastAttached;
        m_pParent->m_pLastAttached = this;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL TClass::DetachClassFromParent()
{
    return TTRUE;
}

const TClass *TClass::Find(const TCHAR *a_szName, const TClass *a_pParent)
{
    if (a_pParent == TNULL) {
        a_pParent = &TObject::ms_oClass;
    }
    return FindRecurse(a_szName, a_pParent, TFALSE);
}

const TClass *TClass::FindRecurse(const TCHAR *a_szName, const TClass *a_pClass, TBOOL a_bHasPrevious)
{
    while (a_pClass) {
        TClass *pPrevious = a_bHasPrevious == TTRUE ? a_pClass->m_pPrevious : TNULL;
        if (TStringManager::String8CompareNoCase(a_pClass->m_szName, a_szName, -1) == 0) {
            return a_pClass;
        }
        if (a_pClass->m_pLastAttached) {
            const TClass *pResult = FindRecurse(a_szName, a_pClass->m_pLastAttached, TTRUE);
            if (pResult) {
                return pResult;
            }
        }
        a_pClass = pPrevious;
    }
    return TNULL;
}

void TClass::RecurseTree(RecurseTreeBaseBeginCb_t a_fnBaseBegin, RecurseTreeBaseEndCb_t a_fnBaseEnd,
                         RecurseTreeCheck_t a_fnCheck, void *a_pData)
{
    // Calls address 0 when there is no check function (as in the game).
    RecurseTreeCheck_t fnCheck;
    if (a_fnCheck) {
        fnCheck = a_fnCheck;
    } else {
        fnCheck = TNULL;
    }
    TBOOL bValid = fnCheck(this, a_pData);
    if (bValid == TTRUE) {
        if (a_fnBaseBegin) {
            a_fnBaseBegin(this, a_pData);
        }
        RecurseTree2(a_fnBaseBegin, a_fnBaseEnd, a_fnCheck, a_pData);
        if (a_fnBaseEnd) {
            a_fnBaseEnd(this, a_pData);
        }
    }
}

// The begin and end callbacks get this class, not the child (as in the game).
void TClass::RecurseTree2(RecurseTreeBaseBeginCb_t a_fnBaseBegin, RecurseTreeBaseEndCb_t a_fnBaseEnd,
                          RecurseTreeCheck_t a_fnCheck, void *a_pData)
{
    for (TClass *pClass = m_pLastAttached; pClass != TNULL; pClass = pClass->m_pPrevious) {
        if (a_fnCheck) {
            a_fnCheck(pClass, a_pData);
        }
        if (pClass->m_pLastAttached) {
            if (a_fnBaseBegin) {
                a_fnBaseBegin(this, a_pData);
            }
            pClass->RecurseTree2(a_fnBaseBegin, a_fnBaseEnd, a_fnCheck, a_pData);
            if (a_fnBaseEnd) {
                a_fnBaseEnd(this, a_pData);
            }
        }
    }
}

TObject::TObject() {}

TObject::~TObject() {}

void TObject::Delete()
{
    delete this;
}
