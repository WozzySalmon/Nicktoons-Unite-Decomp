// Unit 0x7F026E40-0x7F0274D8: TUnk80195698, the button sequence reader, and
// the functions its sequences run (include/game/TUnk80195698.h).
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "game/AInputMap.h"
#include "game/AGoddardSaveState.h"
#include "game/AApplication.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk7F028174.h"
#include "game/TUnk80195698.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk80195D1C.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TUtil.h"

// The cheat that opens every level (game/Unk7F00C614.cpp).
void Unk7F00D3BC();
void Unk7F0A0CD4(TINT a_iValue) __asm__("fn_7F0A0CD4");

void Unk7F027188();
void Unk7F0271FC();
void Unk7F027268();
void Unk7F0272D4();
void Unk7F027340();
void Unk7F0273AC();
void Unk7F0273D0();
void Unk7F0273F8();
void Unk7F027420();
void Unk7F027448();
void Unk7F02746C();
void Unk7F027490();
void Unk7F0274B8();

static const TUnk80195698Sequence s_aTUnk80195698Sequences[] = {
    {{16, 17, 17, 17, 2, 2, 0, 0, 0, 0}, 6, Unk7F027188},
    {{2, 17, 18, 18, 33, 1, 0, 0, 0, 0}, 6, Unk7F0271FC},
    {{2, 17, 18, 18, 31, 1, 0, 0, 0, 0}, 6, Unk7F0272D4},
    {{2, 17, 18, 18, 2, 1, 0, 0, 0, 0}, 6, Unk7F027268},
    {{2, 17, 18, 18, 1, 1, 0, 0, 0, 0}, 6, Unk7F027340},
    {{16, 16, 16, 2, 2, 33, 0, 0, 0, 0}, 6, Unk7F0273AC},
    {{2, 16, 16, 17, 33, 2, 0, 0, 0, 0}, 6, Unk7F0273D0},
    {{2, 16, 16, 17, 31, 2, 0, 0, 0, 0}, 6, Unk7F0273F8},
    {{2, 16, 16, 17, 1, 2, 0, 0, 0, 0}, 6, Unk7F027420},
    {{2, 2, 16, 17, 16, 2, 0, 0, 0, 0}, 6, Unk7F027448},
    {{2, 2, 18, 19, 17, 31, 0, 0, 0, 0}, 6, Unk7F02746C},
    {{2, 18, 2, 19, 2, 18, 0, 0, 0, 0}, 6, Unk7F027490},
};

static const TUnk80195698Sequence s_aTUnk80195698Sequence = {
    {2, 2, 2, 16, 16, 16, 0, 0, 0, 0}, 6, Unk7F0274B8
};

TUnk80195698 *TUnk80195698::ms_pSingleton;

TUnk80195698::TUnk80195698()
{
    ms_pSingleton = this;
    m_iSequenceLength = 0;
    m_iEnabled = 0;
    m_iMode = 1;
    Unk7F027148();
}

TUnk80195698::~TUnk80195698()
{
    ms_pSingleton = TNULL;
}

void TUnk80195698::Unk7F026EB8(TINT a_iEnabled, TINT a_iMode)
{
    if (m_iEnabled == 0 && a_iEnabled != 0)
        Unk7F027148();
    m_iEnabled = a_iEnabled;
    m_iMode = a_iMode;
}

void TUnk80195698::Unk7F026F08(const TInputInterface::InputEvent &a_rEvent)
{
    if (m_iEnabled == 0)
        return;
    TINT iType = a_rEvent.m_eEventType;
    if (iType != TInputInterface::EVENT_TYPE_GONE_DOWN)
        return;

    TINT iDoodad = Unk7F026F80(a_rEvent.m_iDoodad);
    TINT iIndex = m_iSequenceLength++;
    m_aSequence[iIndex] = iDoodad;
    if (m_iSequenceLength > 9)
        m_iSequenceLength = iType;
    Unk7F027054();
}

TINT TUnk80195698::Unk7F026F80(const TInputDevice::Doodad &a_rDoodad)
{
    switch (a_rDoodad) {
    case TInputDeviceController::BUTTON_DPAD_UP: return 16;
    case TInputDeviceController::BUTTON_DPAD_DOWN: return 17;
    case TInputDeviceController::BUTTON_DPAD_LEFT: return 18;
    case TInputDeviceController::BUTTON_DPAD_RIGHT: return 19;
    case TInputDeviceController::BUTTON_CONTEXT_1: return 31;
    case TInputDeviceController::BUTTON_CONTEXT_2: return 2;
    case TInputDeviceController::BUTTON_CONTEXT_3: return 1;
    case TInputDeviceController::BUTTON_CONTEXT_4: return 33;
    default: return -1;
    }
}

void TUnk80195698::Unk7F027054()
{
    const TUnk80195698Sequence *pSequences = s_aTUnk80195698Sequences;
    TINT iNumSequences = 12;
    if (m_iMode == 0) {
        pSequences = &s_aTUnk80195698Sequence;
        iNumSequences = 1;
    }

    for (TINT i = 0; i < iNumSequences; i++, pSequences++) {
        const TUnk80195698Sequence &rSequence = *pSequences;
        TINT iLength = m_iSequenceLength;
        TINT iHistory = iLength - 1;
        TINT iButton = rSequence.m_iCount - 1;
        TINT iMatches = 1;
        while (iHistory != iLength && iButton >= 0) {
            if (iHistory < 0)
                iHistory = 9;
            if (m_aSequence[iHistory] != rSequence.m_aDoodads[iButton]) {
                iMatches = 0;
                break;
            } else {
                iHistory--;
                iButton--;
            }
        }
        if (iMatches) {
            rSequence.m_pCallback();
            Unk7F027148();
            return;
        }
    }
}

void TUnk80195698::Unk7F027148()
{
    TUtil::MemSet(m_aSequence.GetArray(), 0, sizeof(m_aSequence));
    m_iSequenceLength = 0;
}

void Unk7F027188()
{
    TUnk80195D1C *pSingleton = TUnk80195D1C::ms_pSingleton;
    TBOOL bCreated = TTRUE;
    if (pSingleton == TNULL)
        bCreated = TFALSE;
    if (bCreated) {
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(0, 999);
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(1, 999);
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(2, 999);
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(3, 999);
    }
}

void Unk7F0271FC()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(1, 3, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(2, 3, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(3, 3, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(0, 3, 1);
}

void Unk7F027268()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(14, 1, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(15, 1, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(13, 1, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(6, 1, 1);
}

void Unk7F0272D4()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(9, 0, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(10, 0, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(11, 0, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(8, 0, 1);
}

void Unk7F027340()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(5, 2, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(6, 2, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(7, 2, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(4, 2, 1);
}

void Unk7F0273AC() { TUnk80195C40::ms_pSingleton->Unk7F196138(); }
void Unk7F0273D0() { TUnk80195C40::ms_pSingleton->Unk7F196180(0); }
void Unk7F0273F8() { TUnk80195C40::ms_pSingleton->Unk7F196180(1); }
void Unk7F027420() { TUnk80195C40::ms_pSingleton->Unk7F196180(2); }
void Unk7F027448() { Unk7F0A0CD4(0); }
void Unk7F02746C() { ANickToonsWorldState::Unk7F06E9E4(0); }
void Unk7F027490() { TUnk80195D0C::ms_pSingleton->Unk7F1C549C(1); }
void Unk7F0274B8() { Unk7F00D3BC(); }
