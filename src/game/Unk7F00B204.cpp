// Unit 0x7F00B204-0x7F00B270: TUnk7F00B204, a screen that only hands the
// main menu to the screen it holds. Nothing in the game creates one: its
// constructor isn't in the binary, and only its destructor uses the vtable.
#include <new>
#include "game/TUnk7F00B270.h"
#include "toshi/TRenderName.h"

class TUnk7F00B204 : public TUnk7F00B270 {
public:
    // Declared only: the original's isn't in the binary.
    TUnk7F00B204(AFrontEndMainMenuState *a_pState, TUnk7F00B270 *a_pNext);
    virtual ~TUnk7F00B204();
    virtual void Unk06(TFLOAT a_fDeltaTime);
    virtual void Unk01();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk02();

    TUnk7F00B270 *m_pNext; // 0x18
};

TUnk7F00B204::~TUnk7F00B204()
{
}

void TUnk7F00B204::Unk06(TFLOAT a_fDeltaTime)
{
    SwitchTo(m_pNext);
}

void TUnk7F00B204::Unk01()
{
}

TBOOL TUnk7F00B204::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

void TUnk7F00B204::Unk07()
{
}

void TUnk7F00B204::Unk08()
{
}

void TUnk7F00B204::Unk02()
{
}
