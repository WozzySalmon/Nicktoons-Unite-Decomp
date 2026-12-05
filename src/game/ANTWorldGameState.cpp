// Unit 0x7F06F144-0x7F06F61C (was game/Unk7F06F144.cpp): ANTWorldGameState
// (include/game/ANTWorldGameState.h), plus members of ANickToonsWorldState
// that are emitted in this file.

#include "game/ANTWorldGameState.h"
#include "game/ANickToonsWorldState.h"

#include <new> // placement new in the class's create function

// The 1/60f multiplier in the preceding unit's .rodata.
extern const TFLOAT lbl_800529CC[];

extern TUnk801956A0 *lbl_801956A0;
extern TUnk80195730 *lbl_80195730 __asm__("_t10TSingleton1Z13ASoundManager.ms_pSingleton");

TBOOL ANickToonsWorldState::Unk7F06F144(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TClass *pClass;
    TBOOL bUnk = m_iUnk98 > 0;
    if (bUnk)
        goto end;

    pClass = &TInputDeviceController::ms_oClass;
    if (a_pEvent->m_pSource->GetClass()->IsA(pClass)) {
        TInputDevice *pDevice = a_pEvent->m_pSource;
        if (a_iCommand == 0x39 && a_pEvent->m_eEventType == 0) {
            if (TUnk80195D14::ms_pSingleton->Unk7F1C5B08(pDevice)) {
                lbl_801956A0->Unk7F0278CC(pDevice);
                Unk7F06E690(5);
                Unk7F06E780();
                goto end;
            }
            lbl_80195730->Unk7F03CBE8(1);
        }
    }

    TBOOL bResult;
    if (m_pUnk64->m_iUnk160 == 0) {
        bResult = Unk7F06E314(a_iCommand);
        if (bResult != 0)
            a_pEvent->StartRepeat();
    } else {
        bResult = TUnk80195D14::ms_pSingleton->Unk7F1C653C(a_iCommand, a_pEvent);
    }
    if (bResult != 0)
        goto end;

    if (a_iCommand == 2 || a_iCommand == 6) {
        Unk7F06E42C(a_pEvent->m_pSource);
        goto end;
    }

    return AGameState::ProcessCommand(a_iCommand, a_pEvent);
end:
    return TTRUE;
}

TBOOL ANickToonsWorldState::Unk7F06F2A4(const TInputInterface::InputEvent *a_pEvent)
{
    TUnk7F06F36C oAxes = Unk7F06F36C(this, a_pEvent, 0x1001A);
    TFLOAT fScale = lbl_800529CC[0];

    m_pUnk64->Unk7F071634(oAxes.m_fUnk0 * fScale);
    m_pUnk64->Unk7F071664(-(oAxes.m_fUnk4 * fScale));

    oAxes = Unk7F06F36C(this, a_pEvent, 0x10019);
    m_pUnk64->Unk7F07123C(oAxes.m_fUnk4 * fScale);
    m_pUnk64->Unk7F0714CC(oAxes.m_fUnk0 * fScale);

    return TFALSE;
}

TUnk7F06F36C ANickToonsWorldState::Unk7F06F36C(ANTWorldGameState *a_pState,
                                                    const TInputInterface::InputEvent *a_pEvent,
                                                    TINT a_iDoodad)
{
    TUnk7F06F36C oAxes;
    oAxes.m_fUnk0 = a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 0);
    oAxes.m_fUnk4 = -a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 1);
    return oAxes;
}

TDEFINE_CLASS(ANTWorldGameState, ANTGameState, 0x10000, 4);

ANTWorldGameState::ANTWorldGameState()
{
    m_pUnk58 = TNULL;
}

ANTWorldGameState::~ANTWorldGameState()
{
    delete m_pUnk58;
    m_pUnk58 = TNULL;
}
