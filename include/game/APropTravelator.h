#ifndef GAME_APROPTRAVELATOR_H
#define GAME_APROPTRAVELATOR_H

#include "game/APropTrigger.h"
#include "toshi/T2DynamicVectorData.h"
#include "toshi/TVector4.h"

// One entry of the travelator's path: the entity standing on it, its time on
// the travelator, an offset and the seven floats the "Direction" property
// gives each entry. The class is not in the Toshi decomps; its size comes from
// the vector's 0x40-byte stride and the fields from the code that copies it.
class TUnk7F153668Entry {
public:
    TBOOL operator==(const TUnk7F153668Entry &a_rOther) const
    {
        return m_pEntity == a_rOther.m_pEntity;
    }

    ANTWorldEntity *m_pEntity; // 0x00
    TFLOAT m_fUnk04;           // 0x04: time spent on the travelator
    TUINT8 m_aUnk08[8];        // 0x08..0x0F
    TVector4 m_vecUnk10;       // 0x10
    TFLOAT m_afUnk20[7];       // 0x20..0x38
    TUINT8 m_aUnk3C[4];        // 0x3C..0x3F
};

// The three dynamic vectors in this file. Their destructors are inline, so
// GCC writes them after the static initialiser; the other members are defined
// in src/game/APropTravelator.cpp in the original's order.
class TUnk7F1537D0Vector : public T2DynamicVectorData {
public:
    TUnk7F1537D0Vector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2DynamicVectorData(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(TUnk7F153668Entry))
    {
    }

    void Clear();
    TUnk7F153668Entry &operator[](TINT a_iIndex) { return ((TUnk7F153668Entry *)m_poElements)[a_iIndex]; }

    virtual ~TUnk7F1537D0Vector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(TUnk7F153668Entry));
        else
            m_poElements = TNULL;
    }

    class Iterator;
    friend class Iterator;

    class Iterator {
    public:
        Iterator(TINT a_iIndex, TUnk7F1537D0Vector *a_pVector)
            : m_iIndex(a_iIndex), m_pVector(a_pVector)
        {
        }

        TINT m_iIndex;
        TUnk7F1537D0Vector *m_pVector;

        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pVector != a_rOther.m_pVector;
        }
        TUnk7F153668Entry &Value() { return (*m_pVector)[m_iIndex]; }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }
    };

    TINT Size() const;
    Iterator Begin();
    Iterator End();
    Iterator Find(const TUnk7F153668Entry &a_rValue);
    Iterator Erase(const Iterator &a_rIterator);
    void PushBack(const TUnk7F153668Entry &a_rValue);
    using T2GenericDynamicVector::m_poElements;
};

class TUnk7F153840Vector : public T2DynamicVectorData {
public:
    TUnk7F153840Vector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2DynamicVectorData(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(const TClass *))
    {
    }

    void Clear();
    const TClass **Data() { return (const TClass **)m_poElements; }

    virtual ~TUnk7F153840Vector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(const TClass *));
        else
            m_poElements = TNULL;
    }

    void PushBack(const TClass *const &a_rValue);
    TINT Size() const;
    // The vector's T2DynamicVector<TClass *> copy of IsEmpty (in the
    // travelator's unit).
    TBOOL IsEmpty() const __asm__("IsEmpty__Ct15T2DynamicVector1ZP6TClass");
    using T2GenericDynamicVector::m_poElements;
};

class TUnk7F1538B0Vector : public T2DynamicVectorData {
public:
    TUnk7F1538B0Vector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2DynamicVectorData(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(TVector4))
    {
    }

    void Clear();
    TVector4 *Data() { return (TVector4 *)m_poElements; }

    virtual ~TUnk7F1538B0Vector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(TVector4));
        else
            m_poElements = TNULL;
    }

    void PushBack(const TVector4 &a_rValue);
    TINT Size() const;
    using T2GenericDynamicVector::m_poElements;
};


// A trigger that carries the entities standing on it along a path read from
// its "Direction" property. "Speed" sets the rate, "TriggerBy" picks one of
// three modes ("alwaysMove", "trigger", "touch") and "CanTrigger" names the
// classes that can be carried. Its size is 0x170 and its TClass version
// 0x10000.
class APropTravelator : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTravelator();
    virtual ~APropTravelator();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34 and TUnk7F13ED24 slot 2
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TINT Unk7F1528A0(const TCHAR *a_szName) const;
    void Unk7F152DD4(TFLOAT a_fDeltaTime);
    TBOOL Unk7F153140(ANTWorldEntity *a_pEntity);
    TBOOL Unk7F1531BC(ANTWorldEntity *a_pEntity, const TVector4 &a_rUnk);
    TBOOL Unk7F153320(TObject &a_rObject);

    TVector4 m_vecUnk100;              // 0x100
    TFLOAT m_fUnk110;                  // 0x110: "Speed"
    TUINT8 m_aUnk114[0xC];             // 0x114..0x11F
    TVector4 m_vecUnk120;              // 0x120: direction times speed
    TINT m_iUnk130;                    // 0x130: "TriggerBy" mode
    TINT m_iUnk134;                    // 0x134: "CanTrigger" mode
    TUnk7F1537D0Vector m_oEntries;     // 0x138
    TUnk7F153840Vector m_oClasses;     // 0x150
    TUINT8 m_aUnk168[8];               // 0x168..0x16F
};

#endif
