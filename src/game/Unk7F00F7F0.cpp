// Unit 0x7F00F7F0-0x7F00FBB4: TUnk7F00F7F0, the main menu's save screen
// (include/game/TUnk7F00B270.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "game/TUnk7F00B270.h"
#include "game/TUnk7F00BD3C.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AApplication.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk80195D1C.h"
#include "toshi/T2Locale.h"

TUnk7F00F7F0::TUnk7F00F7F0(AFrontEndMainMenuState *a_pState, TUnk7F240314 *a_pMemory)
    : TUnk7F00E674(a_pState, a_pMemory, TFALSE)
{
    m_iSaveAnswer = 0;
    m_iSlotState = 0;
    m_iUnk08 = 0;
}

TUnk7F00F7F0::~TUnk7F00F7F0()
{
}

void TUnk7F00F7F0::Update(TFLOAT a_fDeltaTime)
{
    TUnk7F00E674::Update(a_fDeltaTime);

    if (!m_pMemory)
        return;

    switch (m_iUnk08) {
    case 1: {
        TUnk7F00BD3C *pQuestion = new TUnk7F00BD3C(0x3D8, &m_iAnswer, 2, 0);
        m_pState->m_iUnk74 = 0;
        AGameStateController::ms_pSingleton->Unk7F011918(pQuestion);
        m_iUnk08 = 3;
        break;
    }
    case 2: {
        TUnk7F00BD3C *pQuestion = new TUnk7F00BD3C(0x3D9, &m_iAnswer, 2, 0);
        m_pState->m_iUnk74 = 0;
        AGameStateController::ms_pSingleton->Unk7F011918(pQuestion);
        m_iUnk08 = 3;
        break;
    }
    case 3:
        if (m_iAnswer == 1) {
            // No: back to choosing a slot.
            m_iUnk08 = 0;
        } else {
            m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_oData.Init();
            m_iSlotState = m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_iState;
            m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_iState = 1;

            // Take the slots, but keep the options.
            TUnk7F240314_C0 oOptions = g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0;
            g_oTheApp.m_pUnk68->CopyFrom(m_pMemory);
            g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0 = oOptions;

            TUtil::MemCopy(g_oTheApp.m_pUnk6C, &m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_oData, sizeof(TUnk7F2402AC));
            TUnk80195D1C::ms_pSingleton->LoadFromSave();
            TUnk80195D0C::ms_pSingleton->LoadFromSave();
            g_oTheApp.m_unk70 = m_iSlot;

            TUnk7F00F70C *pSave = new TUnk7F00F70C(&m_iSaveAnswer, g_oTheApp.m_pUnk68);
            pSave->SaveGame();
            m_pState->m_iUnk74 = 0;
            AGameStateController::ms_pSingleton->Unk7F011918(pSave);
            m_iUnk08 = 4;
        }
        break;
    case 4:
        switch (m_iSaveAnswer) {
        case 0:
            m_iUnk08 = 0;
            m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_iState = m_iSlotState;
            break;
        case 2:
            delete m_pMemory;
            SwitchTo(new TUnk7F00D59C(m_pState, 1));
            break;
        default:
            if (m_pMemory)
                delete m_pMemory;
            m_pState->Unk7F0076A0(0xE);
            SwitchTo(TNULL);
            break;
        }
        break;
    }
}

void TUnk7F00F7F0::Open()
{
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(0xF6));
    TUnk7F00E674::Open();
}

void TUnk7F00F7F0::OnSlotChosen()
{
    if (m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_iState)
        m_iUnk08 = 2;
    else
        m_iUnk08 = 1;
}
