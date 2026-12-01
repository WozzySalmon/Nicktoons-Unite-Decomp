// Unit 0x7F00AFB8-0x7F00B204: TUnk7F00AFB8, the main menu's load screen
// (include/game/TUnk7F00B270.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "game/TUnk7F00B270.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AApplication.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk80196100.h"

TUnk7F00AFB8::TUnk7F00AFB8(AFrontEndMainMenuState *a_pState, TUnk7F240314 *a_pMemory)
    : TUnk7F00E674(a_pState, a_pMemory, TTRUE)
{
    m_iUnk08 = 1;
}

TUnk7F00AFB8::~TUnk7F00AFB8()
{
}

void TUnk7F00AFB8::Unk06(TFLOAT a_fDeltaTime)
{
    TUnk7F00E674::Unk06(a_fDeltaTime);

    if (m_pMemory && m_iUnk08 == 0) {
        // Take the slots, but keep the options.
        TUnk7F240314_C0 oOptions = g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0;
        g_oTheApp.m_pUnk68->Unk7F2405BC(m_pMemory);
        g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0 = oOptions;

        TUnk7F240314_CSlot *pSlot = m_pMemory->m_pUnkC->GetSlot(m_iSlot);
        if (pSlot->m_iState == 0)
            pSlot->m_oData.Init();

        TUtil::MemCopy(g_oTheApp.m_pUnk6C, &m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_oData, sizeof(TUnk7F2402AC));
        TUnk80195D1C::ms_pSingleton->Unk7F1C796C();
        TUnk80195D0C::ms_pSingleton->Unk7F1C5508();
        g_oTheApp.m_unk70 = m_iSlot;

        if (m_pMemory->m_pUnkC->GetSlot(m_iSlot)->m_iState == 0) {
            if (m_pMemory)
                delete m_pMemory;
            m_pState->Unk7F0076A0(0xE);
            SwitchTo(TNULL);
        } else {
            SwitchTo(new TUnk7F00C614(m_pState, m_pMemory));
        }
    }
}

void TUnk7F00AFB8::Unk01()
{
    m_pMenu->Unk7F2102EC(TUnk80196100::ms_pSingleton->GetString(0x11C));
    TUnk7F00E674::Unk01();
}

void TUnk7F00AFB8::Unk12()
{
    m_iUnk08 = 0;
}
