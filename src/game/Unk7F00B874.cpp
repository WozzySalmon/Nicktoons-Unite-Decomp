// Unit 0x7F00B874-0x7F00BD3C: TUnk7F00B874, the main menu's first screen
// (include/game/TUnk7F00B270.h), and the save/load menu object it opens.
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F00B270.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F1C9FA4.h"
#include "game/TUnk80196100.h"

// The save/load menu object the third step opens (0xB0 bytes, vtable
// 0x80044700). Its code is inline: only its destructor and Unk17 are out
// of line, after the screen's code.
class TUnk7F00BC4C : public TUnk7F240BBCGoddard {
public:
    TUnk7F00BC4C(TUnk7F00B874 *a_pScreen)
        : TUnk7F240BBCGoddard(g_oTheApp.m_pUnk68, 1)
    {
        m_pScreen = a_pScreen;
    }
    virtual ~TUnk7F00BC4C() {}

    // When the base is done: the screen goes to step 6, and unless the
    // result is an error other than -1, -2, -3 or -7, the in-game menu
    // state starts.
    virtual void Unk17()
    {
        TUnk7F240BBCGoddard::Unk17();

        TINT iResult = m_aUnk[0x74 / 4 - 1];

        if (iResult < 0) {
            switch (iResult) {
            case -1:
            case -2:
            case -3:
            case -7:
                break;
            default:
                m_pScreen->Unk10(6);
                return;
            }
        }

        m_pScreen->Unk10(6);
        TUnk7F1C9FA4 *pState = new TUnk7F1C9FA4(0);
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pState);
    }

    TUnk7F00B874 *m_pScreen; // 0xAC
};

TUnk7F00B874::TUnk7F00B874(AFrontEndMainMenuState *a_pState)
    : TUnk7F00B270(a_pState, 3)
{
    m_iUnk08 = 6;
    m_pSelf = this;
}

void Unk7F00BC14(void *a_pData);
void Unk7F00BC24(void *a_pData);
void Unk7F00BC34(void *a_pData);

void TUnk7F00B874::Unk01()
{
    ASoundManager::ms_pSingleton->Unk7F03DCB8(TFALSE);

    m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x119), Unk7F00BC14, &m_pSelf, 0, -1.0f, -1.0f)
        ->SetEnabled(TTRUE);
    m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0xFA), Unk7F00BC24, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x10F), Unk7F00BC34, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->Unk7F2102EC(TUnk80196100::ms_pSingleton->GetString(0xF4));
    m_pMenu->Unk7F20F970(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    m_iUnk10 = 3;
    TUnk7F00B270::Unk01();
    Unk7F00B7E4(1);
}

TUnk7F00B874::~TUnk7F00B874()
{
}

void TUnk7F00B874::Unk02()
{
}

TBOOL TUnk7F00B874::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void TUnk7F00B874::Unk06(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 1:
        SwitchTo(new TUnk7F00D59C(m_pState, 0));
        break;
    case 3: {
        TUnk7F00BC4C *pSaveLoad = new TUnk7F00BC4C(this);
        pSaveLoad->Unk29();
        m_pState->m_iUnk74 = 0;
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pSaveLoad);
        m_iUnk08 = 4;
        break;
    }
    case 4:
        break;
    case 5:
        SwitchTo(new TUnk7F00ACE8(m_pState));
        break;
    }
}

void TUnk7F00B874::Unk07()
{
    if (m_pMenu)
        m_pMenu->Unk7F210220(TTRUE);
}

void TUnk7F00B874::Unk08()
{
    if (m_pMenu)
        m_pMenu->Unk7F210220(TFALSE);
}

// The three entries' callbacks: a_pData is the screen's m_pSelf.
void Unk7F00BC14(void *a_pData)
{
    (*static_cast<TUnk7F00B874 **>(a_pData))->m_iUnk08 = 1;
}

void Unk7F00BC24(void *a_pData)
{
    (*static_cast<TUnk7F00B874 **>(a_pData))->m_iUnk08 = 3;
}

void Unk7F00BC34(void *a_pData)
{
    (*static_cast<TUnk7F00B874 **>(a_pData))->m_iUnk08 = 5;
}
