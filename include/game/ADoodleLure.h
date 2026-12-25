#ifndef GAME_ADOODLELURE_H
#define GAME_ADOODLELURE_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
class AAnimatableObject;

class TPString8;
class ANTWorldEntity;
class AProjectileDoodleBob;
class AAnimatableObjectView;
class ANamedAnimation;
class AGeneralTuning;
class ADoodleTargetList;
class TUnk7F12AAF4;
class TUnk7F12AAE0;

// The object the DoodleBob weapon keeps (0x90 bytes): it builds the named
// animations on a model, moves it to the level's end and, once the timer
// expires, searches for nearby enemies and jellyfish and calls their
// reactions. Its vtable pointer is at 0x88; the single virtual function is
// the deleting destructor in other units (fn_7F12999C).
class ADoodleLure {
public:
    AProjectileDoodleBob *m_pOwner; // 0x00: the projectile holding this state
    AAnimatableObject *m_pModel; // 0x4: the model holder
    TINT m_iActive;            // 0x8: activated
    ANamedAnimation *m_pAnimations;   // 0xC: the named animation sets
    ANamedAnimation *m_pLureAnimation;   // 0x10
    TUINT8 m_aUnk14[0xC];     // 0x14..0x1F
    TMatrix44 m_oMatrix20 __attribute__((aligned(16))); // 0x20..0x5F (the original's matrix is 16-aligned, so the class is 0x90 bytes); its translation row is at 0x50
    AGeneralTuning *m_pData; // 0x60: the level settings
    TFLOAT m_fTimeLeft;          // 0x64: time left before the enemies are gathered
    TFLOAT m_fGatherTime;          // 0x68: time since the last gathering
    TINT m_iPreviousFadePhase;            // 0x6C
    TINT m_iHasLured;            // 0x70
    TINT m_iState;            // 0x74: state (2, 3 or 4)
    TINT m_iFadePhase;            // 0x78: the fading-to-black phase
    TFLOAT m_fBrightness;          // 0x7C: the brightness to fade
    TFLOAT m_fScale;          // 0x80: the model's scale
    TINT m_iBig; // 0x84: 1: bigger, and lures three enemies instead of one

    ADoodleLure(TPString8 *a_pName, AProjectileDoodleBob *a_pOwner, const TVector4 &a_rVec);
    virtual ~ADoodleLure(); // the deleting destructor (fn_7F12999C)

    void CreateAnimations();
    void Start();
    void Stop();
    void Update(TFLOAT a_fDelta);
    void UpdateModel();
    void SetDoodlePosition(const TVector4 &a_rVec);
    void ShowModel(TINT a_iUnk);
    void LureNearby();
    void SetBig(TINT a_iFlag);

    static const TCHAR *UnkStripped() TSTRIPPED;

    TVector4 GetDoodlePosition() const;
    TVector4 GetLurePoint() const;
    ANTWorldEntity *GetClosestTo(ADoodleTargetList *a_pList);

};

// The small list the search results are collected in (count followed by the
// pointers), and the cursor used while walking it.
// fn_7F12AA80 is not a constructor: it reads the list count before writing.
class ADoodleTargetList {
public:
    // A position: the index and the list. The copy and assignment are
    // member by member (pointer first); assignment skips a self-copy.
    class Iterator {
    public:
        Iterator() : m_iIndex(0), m_pList(TNULL) {}
        Iterator(TINT a_iIndex, ADoodleTargetList *a_pList) : m_iIndex(a_iIndex), m_pList(a_pList) {}
        Iterator(const Iterator &a_rOther)
        {
            m_pList = a_rOther.m_pList;
            m_iIndex = a_rOther.m_iIndex;
        }
        Iterator &operator=(const Iterator &a_rOther)
        {
            if (this != &a_rOther) {
                m_pList = a_rOther.m_pList;
                m_iIndex = a_rOther.m_iIndex;
            }
            return *this;
        }
        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pList != a_rOther.m_pList;
        }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }
        // A reference: the item is then read as list + (index * 4 + 4).
        ANTWorldEntity *const &operator*() const { return m_pList->m_apItems[m_iIndex]; }

        TINT m_iIndex;            // 0
        ADoodleTargetList *m_pList;    // 4
    };

    ADoodleTargetList() : m_iCount(0) {}
    void PushItem(ANTWorldEntity *const *a_ppItem);
    void ClearItems();
    // The three functions after them return an iterator by value.
    Iterator Begin();                // fn_7F12AAE0
    Iterator End();                  // fn_7F12AAF4
    Iterator Remove(Iterator a_oIt); // fn_7F12AB08: closes the gap

    TINT m_iCount;            // 0
    ANTWorldEntity *m_apItems[200]; // 4
};

#endif
