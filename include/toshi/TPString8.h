#ifndef TOSHI_TPSTRING8_H
#define TOSHI_TPSTRING8_H

#include "toshi/TString8.h"
#include "toshi/TFreeList.h"
#include "toshi/TRefCounted.h"

class TPString8Pool;
class TUnk7F02496C;

// A string kept once in a pool and shared by reference count (Toshi, as in
// OpenBarnyard). The code is in toshi/TPString8.cpp.
class TPooledString8 : public TRefCounted {
    TDECLARE_FREELIST_ALLOCATOR(TPooledString8);

public:
    TPooledString8(const TCHAR *a_szString, TPString8Pool *a_pPool, T2Allocator *a_pAllocator);
    // Unlike OpenBarnyard's, the destructor takes the string out of its pool.
    ~TPooledString8();

    void Delete();

    // m_oString's buffer, as a value (TString8's own getters are out of line).
    const TCHAR *GetString() const { return m_oString.m_pBuffer; }

    TString8 m_oString;      // 0x4
    TPString8Pool *m_pPool;  // 0x10
};

// TODO: the name Create is a guess (OpenBarnyard has TPString8Pool::Get,
// which fills in a pointer instead).
class TPString8 {
public:
    // Orders pooled strings by their pooled pointer (OpenBarnyard's
    // TPString8::Comparator). T2Map's pair uses C::Compare.
    struct Comparator {
        static TINT Compare(const TPString8 &a_rFirst, const TPString8 &a_rSecond) { return a_rFirst.Compare(a_rSecond); }
        TINT operator()(const TPString8 &a_rFirst, const TPString8 &a_rSecond) const { return Compare(a_rFirst, a_rSecond); }
    };

    // Defined first: GCC 2.95 emits an unused local copy of an inline
    // function that is used in the class before its definition.
    void Increment()
    {
        if (m_pPtr)
            m_pPtr->m_iRefCount++;
    }
    void Decrement()
    {
        if (m_pPtr) {
            if (--m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            m_pPtr = TNULL;
        }
    }

    TPString8() { m_pPtr = TNULL; }
    // As in OpenBarnyard. TPString8Initialiser::Deinitialise assigns
    // TPString8(TNULL): the increment's test of the null pointer is folded
    // away, but it still ends a block for GCC's CSE, which then doesn't
    // see that the assigned pointer is null.
    explicit TPString8(TPooledString8 *a_pPooled)
    {
        m_pPtr = a_pPooled;
        Increment();
    }
    TPString8(TPString8Pool *a_pPool, const TCHAR *a_szString);
    // Creates a string from a pool (the one in the game's string manager,
    // TUnk80196050::GetTPString8Pool(), in most calls). They return the
    // string by value: the caller passes the address of the result as a
    // hidden first argument (r3, then the pool in r4), and the result is
    // built there, so TPString8 x = Create(...) and a temporary passed on
    // need no copy (TGUITextureBlock's constructor, AApplication::InitApp).
    static TPString8 Create(TPString8Pool *a_pPool, const TCHAR *a_szString, TBOOL *a_pWasInPool = TNULL);
    static TPString8 Create(TPString8Pool *a_pPool, TINT a_iNumber);
    static TPString8 Create(TPString8Pool *a_pPool, const TString8 &a_rString, TBOOL *a_pWasInPool = TNULL);
    // Drops the reference and leaves the pointer alone (TRef's Destroy).
    void Destroy()
    {
        if (m_pPtr && --m_pPtr->m_iRefCount == 0)
            m_pPtr->Delete();
    }
    // OpenBarnyard's overload, in TRef's form: the release doesn't empty
    // the pointer, the assignment stores it. AHardDeathZone's name
    // comparison assigns a pooled-string pointer through it.
    TPString8 &operator=(TPooledString8 *a_pString)
    {
        if (m_pPtr != a_pString) {
            Destroy();
            m_pPtr = a_pString;
            Increment();
        }
        return *this;
    }
    // Releasing is an assignment of null, as in TRef: the original compares
    // the pointer with 0 first, stores the 0 after the release and keeps the
    // (folded) increment test, which ends a block for GCC's CSE. Defined
    // before it, operator= doesn't get an unused local copy. With
    // OpenBarnyard's Decrement (test, release, store) ANTCharEntity's
    // fn_7F07C2F0, ASSeqState::OnRemoval and AFrontEndMovieState's
    // fn_7F00793C come out several instructions short; with it
    // PPropertyReader::DefinitionBlock needs its user-declared destructor
    // and AControllerRemovedState::OnRemoval its plain deletes.
    ~TPString8() { *this = (TPooledString8 *)TNULL; }

    // Pooled strings are equal when they are the same pooled string
    // (AAnimationBreakpointAnimation::Create). They return C++ bool, as
    // OpenBarnyard's do: `(a == b) | (a == c)` then compiles to the mixed
    // store-flag pair AJackFenton's event handler has (with TBOOL both
    // halves are xor/subfic/adde).
    bool operator==(const TPString8 &a_rOther) const { return m_pPtr == a_rOther.m_pPtr; }
    bool operator!=(const TPString8 &a_rOther) const { return m_pPtr != a_rOther.m_pPtr; }
    // The pooled pointer itself, for comparisons against a pooled-name global.
    TPooledString8 *GetPtr() const { return m_pPtr; }

    // Compares the pooled string pointers (the name is OpenBarnyard's guess).
    TINT Compare(const TPString8 &a_rOther) const;
    // Compares the strings alphabetically (the name is OpenBarnyard's guess).
    TINT CompareStrings(const TPString8 &a_rOther) const;

    const TString8 &GetString8() const
    {
        if (!m_pPtr)
            return ms_sEmpty;
        return m_pPtr->m_oString;
    }
    const TCHAR *GetString() const { return GetString8().m_pBuffer; }
    // TTRUE for no pooled string or an empty one (AZombieBase's slot 35).
    TBOOL IsEmpty() const { return m_pPtr ? m_pPtr->m_oString.Length() == 0 : TTRUE; }
    // OpenBarnyard's. Its test jumps to the empty string, where
    // GetString8's jumps to the pooled one (AParticleScale::Create needs
    // this one, AParticleAffector::Create GetString8). Read into a register
    // for a test (`((const TString8 *)s)->Length() > 0`), jump's first pass
    // turns its ?: into one branch: `addi rX,rX,4` before the `bne` and the
    // empty string's address in the fall-through (APropIgnitableBreakable).
    operator const TString8 *() const { return m_pPtr ? &m_pPtr->m_oString : &ms_sEmpty; }


    // The other pointer is read first (TPString8Static::DeinitialiseStatic)
    // and again for the store; the new reference is added through that
    // second read, held in a local. Testing the stored member instead
    // (OpenBarnyard's Increment) lets GCC see that a GetString8 test after
    // a copy is the same test and jump straight to the empty string; the
    // original doesn't (ANickToonsWorldState's fn_7F06EE14,
    // ASoundBank::LoadBank). Testing the first read differs where the two
    // reads stay separate loads (ACalamitous's generator callbacks: the
    // second goes through an address kept from an earlier copy).
    // APickupUnlimitedPower's name arrays need the folded release of the
    // old pointer kept.
    TPString8 &operator=(const TPString8 &a_rOther)
    {
        TPooledString8 *pOther = a_rOther.m_pPtr;
        if (m_pPtr != pOther) {
            if (m_pPtr && --m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            TPooledString8 *pNew = a_rOther.m_pPtr;
            m_pPtr = pNew;
            if (pNew)
                pNew->m_iRefCount++;
        }
        return *this;
    }
    // As in OpenBarnyard. Without a user-declared copy constructor, GCC
    // returns TPString8 like a plain 4-byte struct: a call to Create then
    // gets a crclr (the PowerPC flag that no float arguments are passed in
    // registers, which GCC 2.95 emits for such returns; see T2RedBlackTree's
    // Iterator) and the result's address stays in a saved register
    // (TGUITextureBlock's constructor).
    //
    // The copy starts empty and assigns: the original stores 0, compares it
    // with the other pointer and only then adds the reference
    // (AActorBoxGhost's constructor, passing a TPString8 by value to
    // fn_7F13E2C0). OpenBarnyard's direct copy gives three instructions
    // fewer there; no other unit changed.
    TPString8(const TPString8 &a_rOther)
    {
        m_pPtr = TNULL;
        *this = a_rOther;
    }

    static const TString8 ms_sEmpty;

    TPooledString8 *m_pPtr;
};

TString8 operator+(const TString8 &a_rString, const TPString8 &a_rPString);

// A static table of (pooled string, text) pairs. Its constructor links it into
// a list that the string pool fills in when it is created.
class TPString8Initialiser {
public:
    struct StringMap {
        TPString8 *m_pString8;   // 0x0
        const TCHAR *m_szCString; // 0x4
    };

    TPString8Initialiser(StringMap *a_pStrings, TUINT a_uiCount, TBOOL a_bCanReinitialise);

    void Initialise(TPString8Pool *a_pPool);
    void Deinitialise(TPString8Pool *a_pPool);
    static void InitialiseStatic(TPString8Pool *a_pPool);
    static void DeinitialiseStatic(TPString8Pool *a_pPool);

    static TPString8Initialiser *ms_pHeadInitialiser;

    StringMap *m_pStrings;                // 0x0
    TINT m_iCount;                        // 0x4
    TPString8Initialiser *m_pNextInitialiser; // 0x8
    TBOOL m_bCanReinitialise;             // 0xC
};

#endif
