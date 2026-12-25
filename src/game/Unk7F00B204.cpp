// Unit 0x7F00B204-0x7F00B270: ARedirectMenuScreen, a screen that only hands the
// main menu to the screen it holds. Nothing in the game creates one: its
// constructor isn't in the binary, and only its destructor uses the vtable.
#include <new>
#include "game/AMainMenuScreen.h"

class ARedirectMenuScreen : public AMainMenuScreen {
public:
    // Declared only: the original's isn't in the binary.
    ARedirectMenuScreen(AFrontEndMainMenuState *a_pState, AMainMenuScreen *a_pNext);
    virtual ~ARedirectMenuScreen();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Open();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void Close();

    AMainMenuScreen *m_pNext; // 0x18
};

ARedirectMenuScreen::~ARedirectMenuScreen()
{
}

void ARedirectMenuScreen::Update(TFLOAT a_fDeltaTime)
{
    SwitchTo(m_pNext);
}

void ARedirectMenuScreen::Open()
{
}

TBOOL ARedirectMenuScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

void ARedirectMenuScreen::OnActivate()
{
}

void ARedirectMenuScreen::OnDeactivate()
{
}

void ARedirectMenuScreen::Close()
{
}
