#ifndef GAME_ATARGETMARKERS_H
#define GAME_ATARGETMARKERS_H

#include "toshi/Defines.h"
#include "toshi/T2DynamicVector.h"
#include "game/ATargetMarker.h"

class ANTWorldEntity;

// One entry of a component's list of targets: an entity and its rating (the
// distance from the owner less the entity's own radius).
struct ATargetMarkerEntry {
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
class ATargetMarkers {
public:
    ATargetMarkers(ANTWorldEntity *a_pOwner);
    virtual ~ATargetMarkers();

    // fn_7F089508: returns the owner.
#ifdef ATARGETMARKERS_DEFINE_INLINES
    virtual ANTWorldEntity *GetOwner() { return m_pOwner; }
#else
    virtual ANTWorldEntity *GetOwner();
#endif
    virtual TINT GetMarkerSlot() = 0;
    virtual void *CreateMarker() = 0;
    // fn_7F089510 returns 2.
#ifdef ATARGETMARKERS_DEFINE_INLINES
    virtual TINT GetMode() { return 2; }
#else
    virtual TINT GetMode();
#endif
    // fn_7F089518 returns 0.
#ifdef ATARGETMARKERS_DEFINE_INLINES
    virtual TINT MarksOwner() { return 0; }
#else
    virtual TINT MarksOwner();
#endif
    // fn_7F089520 returns 5.
#ifdef ATARGETMARKERS_DEFINE_INLINES
    virtual TINT GetMaxTargets() { return 5; }
#else
    virtual TINT GetMaxTargets();
#endif
    // fn_7F089528 returns GetMaxTargets().
#ifdef ATARGETMARKERS_DEFINE_INLINES
    virtual TINT GetNumMarkers() { return GetMaxTargets(); }
#else
    virtual TINT GetNumMarkers();
#endif
    // fn_7F08955C returns 1.0f.
#ifdef ATARGETMARKERS_DEFINE_INLINES
    virtual TFLOAT GetRange() { return 1.0f; }
#else
    virtual TFLOAT GetRange();
#endif
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget) = 0;

    // The per-frame update. It drops the targets that are out
    // of range, finds new ones around the owner and gives each a marker
    // object.
    void UpdateTargets();
    // fn_7F08875C: fills the stack of markers.
    void CreateMarkers();
    // fn_7F0890E0: takes a marker from the stack.
    ATargetMarker *TakeMarker();
    // fn_7F089158: resets a marker and puts it back on the stack.
    void ReturnMarker(ATargetMarker *a_pMarker);
    // fn_7F0891AC: inserts an entry into the list, which is sorted by its
    // distance.
    void InsertTarget(ATargetMarkerEntry a_oEntry);

    // The four functions fn_7F0892CC, fn_7F0892D8, fn_7F0892E4 and
    // fn_7F0892F0 ignore this: they return the second, first, third and
    // fourth player (lbl_80195D14's 0x8, 0x4, 0xC and 0x10).
    ANTWorldEntity *GetTimmy();
    ANTWorldEntity *GetJimmy();
    ANTWorldEntity *GetBob();
    ANTWorldEntity *GetDanny();

    ANTWorldEntity *m_pOwner;                       // 0x00
    T2DynamicVector<ATargetMarkerEntry> m_oTargets;  // 0x04..0x1B: vtable at 0x18 (lbl_80055B08)
    T2FixedStack<ATargetMarker *, 5> m_oMarkers;     // 0x1C..0x33
    TINT m_iPreviousMode;                                  // 0x34
};

#endif
