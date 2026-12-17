#ifndef GAME_TUNK80195698_H
#define GAME_TUNK80195698_H

#include "toshi/TObject.h"
#include "toshi/T2Array.h"
#include "toshi/TInputInterface.h"

// The input sequences TUnk80195698 recognises: ten button IDs, their count
// and the callback to run when the last ones match.
struct TUnk80195698Sequence {
    TINT m_aDoodads[10]; // 0x0
    TINT m_iCount;       // 0x28
    void (*m_pCallback)(); // 0x2C
};

// The button-sequence recogniser constructed by AApplication. Its fields and
// method names are not identified; the methods keep their addresses' names.
class TUnk80195698 { // 0x38 bytes, as in AApplication.cpp
public:
    TUnk80195698(); // fn_7F026E40, defined in this unit
    ~TUnk80195698(); // fn_7F026E88, defined in this unit

    void Unk7F026EB8(TINT a_iEnabled, TINT a_iMode);
    void Unk7F026F08(const TInputInterface::InputEvent &a_rEvent);
    TINT Unk7F026F80(const TInputDevice::Doodad &a_rDoodad);
    void Unk7F027054();
    void Unk7F027148();

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195698 *GetSingleton() { return ms_pSingleton; }
    static TUnk80195698 *ms_pSingleton; // lbl_80195698 in AApplication.cpp

    TINT m_iUnk00;                // 0x00
    T2Array<TINT, 10> m_aSequence; // 0x04
    TINT m_iSequenceLength;         // 0x2C
    TINT m_iEnabled;                // 0x30
    TINT m_iMode;                   // 0x34
};

#endif
