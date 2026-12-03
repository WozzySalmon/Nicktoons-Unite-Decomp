#ifndef GAME_TUNK7F08861C_H
#define GAME_TUNK7F08861C_H

#include "toshi/Defines.h"
#include "toshi/T2DynamicVector.h"
#include "game/TUnk7F0882E4.h"

class ANTWorldEntity;

// One entry of a component's list of targets: an entity and its rating (the
// distance from the owner less the entity's own radius).
struct TUnk7F08861CEntry {
    ANTWorldEntity *m_pEntity; // 0x0
    TFLOAT m_fDistance;        // 0x4
};

// A stack of up to N elements: the count minus one at 0x0 and the elements
// from 0x4. Pushing onto a full stack drops the element. Its name is unknown.
template <class T, TINT N>
class T2FixedStack {
public:
    T2FixedStack() : m_iTop(-1) {}

    TBOOL IsEmpty() const;
    T &Pop();
    void Push(const T &a_rItem);

    TINT m_iTop;   // 0x0
    T m_aItems[N]; // 0x4
};

template <class T, TINT N>
TBOOL T2FixedStack<T, N>::IsEmpty() const
{
    return m_iTop < 0;
}

template <class T, TINT N>
T &T2FixedStack<T, N>::Pop()
{
    return m_aItems[m_iTop--];
}

template <class T, TINT N>
void T2FixedStack<T, N>::Push(const T &a_rItem)
{
    m_iTop++;
    if (m_iTop < N)
        m_aItems[m_iTop] = a_rItem;
}

// The base of the five player components (APlayerEntity's constructor builds
// them with fn_7F0895D8, fn_7F087F70, fn_7F08A78C, fn_7F0899C0 and
// fn_7F08B260, each followed by fn_7F08875C): 0x3C bytes with the vtable at
// 0x38. Its constructor is fn_7F08861C. Each component picks, for the
// entity it belongs to, the best targets (up to Unk8() of them). Slots 3, 4
// and 10 are pure. The names are guesses from the code.
class TUnk7F08861C {
public:
    TUnk7F08861C(ANTWorldEntity *a_pOwner) __asm__("fn_7F08861C");
    virtual ~TUnk7F08861C();

    // fn_7F089508: returns the owner.
#ifdef TUNK7F08861C_DEFINE_INLINES
    virtual ANTWorldEntity *GetOwner() { return m_pOwner; }
#else
    virtual ANTWorldEntity *GetOwner();
#endif
    virtual TINT Unk3() = 0;
    virtual void *Unk4() = 0;
    // fn_7F089510 returns 2.
#ifdef TUNK7F08861C_DEFINE_INLINES
    virtual TINT Unk5() { return 2; }
#else
    virtual TINT Unk5();
#endif
    // fn_7F089518 returns 0.
#ifdef TUNK7F08861C_DEFINE_INLINES
    virtual TINT Unk6() { return 0; }
#else
    virtual TINT Unk6();
#endif
    // fn_7F089520 returns 5.
#ifdef TUNK7F08861C_DEFINE_INLINES
    virtual TINT Unk7() { return 5; }
#else
    virtual TINT Unk7();
#endif
    // fn_7F089528 returns Unk7().
#ifdef TUNK7F08861C_DEFINE_INLINES
    virtual TINT Unk8() { return Unk7(); }
#else
    virtual TINT Unk8();
#endif
    // fn_7F08955C returns 1.0f.
#ifdef TUNK7F08861C_DEFINE_INLINES
    virtual TFLOAT Unk9() { return 1.0f; }
#else
    virtual TFLOAT Unk9();
#endif
    virtual TINT Unk10(ANTWorldEntity &a_rTarget) = 0;

    // fn_7F0887D8: the per-frame update. It drops the targets that are out
    // of range, finds new ones around the owner and gives each a marker
    // object.
    void Unk7F0887D8() __asm__("fn_7F0887D8");
    // fn_7F08875C: fills the stack of markers.
    void Unk7F08875C() __asm__("fn_7F08875C");
    // fn_7F0890E0: takes a marker from the stack.
    TUnk7F0882E4 *Unk7F0890E0() __asm__("fn_7F0890E0");
    // fn_7F089158: resets a marker and puts it back on the stack.
    void Unk7F089158(TUnk7F0882E4 *a_pMarker) __asm__("fn_7F089158");
    // fn_7F0891AC: inserts an entry into the list, which is sorted by its
    // distance.
    void Unk7F0891AC(TUnk7F08861CEntry a_oEntry) __asm__("fn_7F0891AC");

    // The four functions fn_7F0892CC, fn_7F0892D8, fn_7F0892E4 and
    // fn_7F0892F0 ignore this: they return the second, first, third and
    // fourth player (lbl_80195D14's 0x8, 0x4, 0xC and 0x10).
    ANTWorldEntity *Unk7F0892CC() __asm__("fn_7F0892CC");
    ANTWorldEntity *Unk7F0892D8() __asm__("fn_7F0892D8");
    ANTWorldEntity *Unk7F0892E4() __asm__("fn_7F0892E4");
    ANTWorldEntity *Unk7F0892F0() __asm__("fn_7F0892F0");

    ANTWorldEntity *m_pOwner;                       // 0x00
    T2DynamicVector<TUnk7F08861CEntry> m_oTargets;  // 0x04..0x1B: vtable at 0x18 (lbl_80055B08)
    T2FixedStack<TUnk7F0882E4 *, 5> m_oMarkers;     // 0x1C..0x33
    TINT m_iUnk34;                                  // 0x34
};

#endif
