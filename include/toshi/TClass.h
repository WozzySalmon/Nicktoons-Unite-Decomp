#ifndef TOSHI_TCLASS_H
#define TOSHI_TCLASS_H

#include "toshi/Defines.h"

class TObject;

// Toshi's run-time type information. Every TObject has a virtual GetClass,
// and each class has one static TClass object (0x30 bytes, in .bss) built by
// its file's static initialiser. The classes form a tree: each TClass links
// to its parent, to the last class attached to it, and to the class attached
// before it. Code in toshi/TObject.cpp. This engine sits between OpenJPOG's
// (Toshi 1.0: one packed version word) and OpenBarnyard's (Toshi 2.0: class
// size and alignment); the names are theirs.
class TClass {
public:
    typedef TObject *(*CreateObject_t)();
    typedef TObject *(*CreateObjectInPlace_t)(void *a_pPtr);
    typedef void (*Initialise_t)();
    typedef void (*Deinitialise_t)();
    typedef TBOOL (*RecurseTreeCheck_t)(TClass *a_pClass, void *a_pData);
    typedef void (*RecurseTreeBaseBeginCb_t)(TClass *a_pClass, void *a_pData);
    typedef void (*RecurseTreeBaseEndCb_t)(TClass *a_pClass, void *a_pData);

    // a_uiVersion is (major << 16) | minor: 0x10000 in most classes, also 0,
    // 0x10001, and 0x20000 in TObject.
    TClass(const TCHAR *a_szName, TClass *a_pParent, CreateObject_t a_fnCreate,
           CreateObjectInPlace_t a_fnCreateInPlace, Initialise_t a_fnInitialise,
           Deinitialise_t a_fnDeinitialise, TUINT32 a_uiVersion, TUINT32 a_uiClassSize,
           TUINT32 a_uiClassAlignment);
    ~TClass();

    TObject *CreateObject() const; // a const member of TClass, as its mangled name shows
    TBOOL operator==(const TClass &a_rClass) const; // compares the names' addresses
    void Initialize();
    void Deinitialize();
    TClass *GetParent() const;
    const TCHAR *GetName() const;
    // bool, not TBOOL: ANTGameState::IsNotGameState negates the result with an xori,
    // which GCC does only for a value it knows is 0 or 1.
    bool IsA(const TClass *a_pClass) const;
    TBOOL IsAttached() const;
    TBOOL IsInitialized() const;
    TBOOL AttachClassToParent();
    TBOOL DetachClassFromParent(); // does nothing here; returns TTRUE

    static const TClass *Find(const TCHAR *a_szName, const TClass *a_pParent);
    static const TClass *FindRecurse(const TCHAR *a_szName, const TClass *a_pClass, TBOOL a_bHasPrevious);

    void RecurseTree(RecurseTreeBaseBeginCb_t a_fnBaseBegin, RecurseTreeBaseEndCb_t a_fnBaseEnd,
                     RecurseTreeCheck_t a_fnCheck, void *a_pData);
    void RecurseTree2(RecurseTreeBaseBeginCb_t a_fnBaseBegin, RecurseTreeBaseEndCb_t a_fnBaseEnd,
                      RecurseTreeCheck_t a_fnCheck, void *a_pData);

    const TCHAR *m_szName;                    // 0x00
    CreateObject_t m_fnCreate;                // 0x04
    CreateObjectInPlace_t m_fnCreateInPlace;  // 0x08
    Initialise_t m_fnInitialise;              // 0x0C
    Deinitialise_t m_fnDeinitialise;          // 0x10
    TClass *m_pParent;                        // 0x14
    TClass *m_pPrevious;                      // 0x18
    TClass *m_pLastAttached;                  // 0x1C
    TUINT32 m_uiVersion;                      // 0x20
    TUINT32 m_uiClassSize;                    // 0x24
    TUINT32 m_uiClassAlignment;               // 0x28 (0x10, 4 or 1 in the game's classes)
    TBOOL m_bInitialised;                     // 0x2C
};

#endif
