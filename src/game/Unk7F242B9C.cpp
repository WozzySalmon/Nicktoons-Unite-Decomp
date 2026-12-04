// Unit 0x7F242B9C-0x7F243160: TUnk7F242B9C, the memory-card job that
// formats the card (include/game/TUnk7F24187C.h).
#include <new>
#include "game/TUnk7F24187C.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/TUnk7F20EFA4.h"
#include "toshi/T2Locale.h"

extern "C" {
// The memory-card library (Nintendo's SDK): read the result of the last
// call, and format a card.
TINT fn_80031DF8(TINT a_iChannel);
TINT fn_800347E0(TINT a_iChannel, void *a_pCallback);
}

TUnk7F242B9C::TUnk7F242B9C(TINT a_iUnk)
{
    m_iUnk7C = a_iUnk;
    m_iStep = 0;
    SetStep(1);
}

TUnk7F242B9C::~TUnk7F242B9C()
{
}

void TUnk7F242B9C::Unk28()
{
    if (m_iStep == 3) {
        while (m_iStep != 5)
            Unk27(0.0f);
    }
}

GCSaveLoadState *TUnk7F242B9C::Unk27(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Unk27(a_fDeltaTime);

    switch (m_iStep) {
    case 1:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            if (m_iUnk7C == 1)
                m_pSKU->m_iResult = -3;
            else
                m_pSKU->m_iResult = -7;
            delete this;
            return TNULL;
        case 2:
            delete this;
            return new TUnk7F24187C();
        case 3:
            if (m_pSKU->m_iMode == 2) {
                m_pSKU->m_iResult = -7;
                delete this;
                return TNULL;
            }
        case 4:
            SetStep(2);
            break;
        }
        break;
    case 2:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 2:
            delete this;
            return new TUnk7F24187C();
        case 1:
            SetStep(3);
            break;
        }
        break;
    case 3:
        m_pSKU->m_iUnmountResult = fn_80031DF8(0);
        if (m_pSKU->m_iUnmountResult == -1)
            break;
        if (Unk7F24521C()) {
            m_iStep = 5;
            break;
        }
        switch (m_pSKU->m_iUnmountResult) {
        case 0:
            if (m_pSKU->m_iMode == 2) {
                m_pSKU->m_iResult = -9;
                delete this;
                return TNULL;
            } else if (m_pSKU->GetMode() != 6 && m_pSKU->GetMode() != 5) {
                m_pSKU->m_iResult = 1;
                delete this;
                return TNULL;
            } else {
                delete this;
                return new TUnk7F243BF8(1);
            }
        case -5:
            m_pSKU->m_iResult = -1;
            delete this;
            return new TUnk7F243808(0x3DE, 0, 0, 0);
        default:
            SetStep(4);
            break;
        }
        break;
    case 4:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            m_pSKU->m_iResult = -7;
            delete this;
            return TNULL;
        case 2:
            delete this;
            return new TUnk7F24187C();
        }
        break;
    }
    return this;
}

void TUnk7F242B9C::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case 1:
        m_pSKU->ShowText(TNULL, 5.0f);
        if (m_pSKU->GetMode() == 4 || m_pSKU->GetMode() == 3)
            Unk7F244BE8(0x3D4, 1, 1, 1, 1, -1, 1, 0x3BF, 0x3C0);
        else if (m_pSKU->m_iMode == 2)
            Unk7F245078(0x3D4, 1, 1, 1, 1, 1, -1, 0x3BE, 0x3BF, 1, 0x3C0);
        else
            Unk7F244BE8(0x3D4, 1, 1, 1, 1, -1, 0x3BE, 0x3BF, 0x3C0);
        break;
    case 2:
        m_pSKU->ShowText(TNULL, 5.0f);
        Unk7F245244();
        Unk7F244814(0x3D5, 10, 11, 11, -1, -1, -1);
        break;
    case 3:
        m_pSKU->m_iUnmountResult = fn_800347E0(0, TNULL);
        Unk7F245244();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x3D6), 5.0f);
        break;
    case 4:
        m_pSKU->ShowText(TNULL, 5.0f);
        Unk7F244814(0x3D7, 1, 1, 1, -1, 0x3BE, 0x3BF);
        break;
    }
}
