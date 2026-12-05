#ifndef GAME_TUNK7F229F98_H
#define GAME_TUNK7F229F98_H

#include "game/TUnk7F221854.h"
#include "game/TUnkBlockTable.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"

class AModelInstance;

// The ribbon particle systems of .vmtext 0x7F229810-0x7F22C128. A ribbon is
// a ring of points (a position, a direction and an age each); new points go
// in at the head, points that have aged out leave at the tail, and the
// render draws a strip of quads along the ring. Address names; the code is
// in src/game/Unk7F229810.cpp.

// "ribbon_particles" (0x90 bytes, vtable lbl_800A62E0, 21 slots).
class TUnk7F229F98 : public TUnk7F221854 {
public:
    TUnk7F229F98();
    virtual ~TUnk7F229F98();

    virtual TINT Unk7F2220B4(TINT a_iCount) { return a_iCount * 2; } // slot 2
    virtual void SetCount(TINT a_iCount);         // slot 6
    virtual void Unk12();                         // slot 12: clears the ages
    virtual void Reset();                         // slot 13
    virtual TBOOL Unk14(TFLOAT a_fDeltaTime);     // slot 14: ages the points
    virtual void Unk15();                         // slot 15: writes the strip
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("ribbon_particles") == 0; } // slot 16
    virtual TUnk7F221854 *Create() { return new TUnk7F229F98(); } // slot 17
    virtual TINT GetType() { return 20; }         // slot 18
    virtual void Finish();                        // slot 21: let the ribbon run out

    // Adds a point at the head; -1 when the ring is full.
    TINT AddPoint(const TVector4 &a_rPosition, const TVector4 &a_rDirection);
    void SetFlag(TUINT16 a_usFlag, TBOOL a_bSet);
    void SetUnk80(TFLOAT a_fUnk);
    void SetPosition(TINT a_iIndex, const TVector4 &a_rPosition);
    TFLOAT GetAge(TINT a_iIndex);
    void SetAge(TINT a_iIndex, TFLOAT a_fAge);
    // The ring index a_uiOffset points after the tail.
    TUINT GetIndex(TUINT a_uiOffset);

private:
    // Zeroes the ring and the state (Unk12's and Reset's tail).
    void ClearState() TSTRIPPED;

public:
    TUnkVec4Pages m_oPositions;   // 0x30
    TUnkVec4Pages m_oDirections;  // 0x40
    TUnkFloatPages m_oAges;       // 0x50
    TFLOAT m_fAgeRate;            // 0x60
    TFLOAT m_fWidth;              // 0x64
    TUINT m_uiHead;               // 0x68
    TUINT m_uiTail;               // 0x6C
    TUINT m_uiCapacity;           // 0x70
    TUINT16 m_usUnk74;            // 0x74: points faded in at the tail
    TUINT16 m_usUnk76;            // 0x76: points faded out at the head
    TUINT16 m_usFlags;            // 0x78
    TUINT32 m_uiColour;           // 0x7C
    TFLOAT m_fUnk80;              // 0x80: alpha scale
    TINT m_iUnk84;                // 0x84
    TUINT8 m_aUnk88[0x8];         // 0x88
};

// "interp_ribbon_particles" (0xB0 bytes, vtable lbl_800A6170): adds a point
// every m_fInterval seconds, filling the gap since the last one.
class TUnk7F229A0C : public TUnk7F229F98 {
public:
    TUnk7F229A0C();
    virtual ~TUnk7F229A0C();

    virtual void Unk12();                         // slot 12
    virtual void Reset();                         // slot 13
    virtual TBOOL Unk14(TFLOAT a_fDeltaTime);     // slot 14
    virtual TBOOL IsType(const TString8 &a_rName);
    virtual TUnk7F221854 *Create();
    virtual TINT GetType();
    virtual void Finish();                        // slot 21

    void SetInterval(TFLOAT a_fInterval);
    void SetInterpFlag(TINT a_usFlag, TBOOL a_bSet);

    TVector4 m_vDirection;        // 0x90
    TFLOAT m_fInterval;           // 0xA0
    TFLOAT m_fTime;               // 0xA4
    TINT m_iLastPoint;            // 0xA8
    TUINT16 m_usInterpFlags;      // 0xAC
};

// "bone_ribbon_particles" (0xC0 bytes, vtable lbl_800A5FE0): follows a bone
// of a model.
class TUnk7F229810 : public TUnk7F229A0C {
public:
    TUnk7F229810();
    virtual ~TUnk7F229810();

    virtual void Unk12();                         // slot 12
    virtual void Reset();                         // slot 13
    virtual TBOOL Unk14(TFLOAT a_fDeltaTime);     // slot 14
    virtual TBOOL IsType(const TString8 &a_rName);
    virtual TUnk7F221854 *Create();
    virtual TINT GetType();

    void SetBone(AModelInstance *a_pModel, TINT a_iBone);

    AModelInstance *m_pModel;     // 0xB0
    TINT m_iBone;                 // 0xB4
    TUINT8 m_aUnkB8[0x8];         // 0xB8
};

#endif
