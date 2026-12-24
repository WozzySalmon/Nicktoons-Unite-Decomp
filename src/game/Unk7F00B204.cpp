// Unit 0x7F00B204-0x7F00B270: TUnk7F00B204, a screen that only hands the
// main menu to the screen it holds. Nothing in the game creates one: its
// constructor isn't in the binary, and only its destructor uses the vtable.
#include <new>
#include "game/AMainMenuScreen.h"

class TUnk7F00B204 : public AMainMenuScreen {
public:
    // Declared only: the original's isn't in the binary.
    TUnk7F00B204(AFrontEndMainMenuState *a_pState, AMainMenuScreen *a_pNext);
    virtual ~TUnk7F00B204();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Open();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void Close();

    AMainMenuScreen *m_pNext; // 0x18
};

TUnk7F00B204::~TUnk7F00B204()
{
}

void TUnk7F00B204::Update(TFLOAT a_fDeltaTime)
{
    SwitchTo(m_pNext);
}

void TUnk7F00B204::Open()
{
}

TBOOL TUnk7F00B204::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

void TUnk7F00B204::OnActivate()
{
}

void TUnk7F00B204::OnDeactivate()
{
}

void TUnk7F00B204::Close()
{
}
