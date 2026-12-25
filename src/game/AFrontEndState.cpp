// Unit 0x7F008F88-0x7F0091A0 (was game/AFrontEndState.cpp): AFrontEndState
// (include/game/AFrontEndState.h).

#include <new>
#include "game/AFrontEndState.h"

TDEFINE_CLASS_NORUNTIME(AFrontEndState, AGameState, 0x10000, 1);

AFrontEndState::AFrontEndState()
{
}

AFrontEndState::~AFrontEndState()
{
}

void AFrontEndState::OnInsertion()
{
    AGameState::OnInsertion();
}

void AFrontEndState::OnRemoval()
{
    AGameState::OnRemoval();
}

TBOOL AFrontEndState::IsNotGameState(TObject *a_pObject)
{
    // A local: the original sets the class up before the GetClass call,
    // in a saved register.
    const TClass *pClass = &AGameState::ms_oClass;
    return !a_pObject->GetClass()->IsA(pClass);
}
