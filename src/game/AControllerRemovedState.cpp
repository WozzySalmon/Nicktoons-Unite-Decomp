// game/AControllerRemovedState.cpp (0x7F0136F8-0x7F014118): the state
// itself (include/game/AControllerRemovedState.h). The input helpers
// before it are in src/game/Unk7F012F1C.cpp.

#include <new>
// The original's .rodata has TRenderName's "" and "[ERROR]" strings after
// "bad_alloc", as in game/AGameState.cpp.
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "game/AControllerRemovedState.h"
#include "game/AApplication.h"

// Other units' objects and functions, with only what this unit uses.


extern TUnk7F013380 *lbl_80195FFC;

void Unk7F2AC944(void *, TFLOAT, TFLOAT, TFLOAT) __asm__("Unk7F2AC944__14TUnkGUIElementfff");
void Unk7F012460(void *, TINT, TINT) __asm__("fn_7F012460");
void Unk7F0124B0(void *, TINT, TINT, PPropertyValue *) __asm__("fn_7F0124B0");
void Unk7F1CAAEC(void *, TINT) __asm__("SetInputEvent__20AInGameMainMenuStatePv");

// Data of the earlier source file of this unit (at addresses before this
// file's "bad_alloc"); those bytes are still the original's.

TDEFINE_CLASS_EXTERN_P(AControllerRemovedState, &AGameState::ms_oClass, 0x0, 4);

TObject *AControllerRemovedState::CreateTObject()
{
    AControllerRemovedState *pState =
        (AControllerRemovedState *)TMalloc(sizeof(AControllerRemovedState), TNULL, TNULL, -1);
    new (pState) AGameState();
    pState->m_iUnk2C8 = -1;
        return pState;
}

TObject *AControllerRemovedState::CreateTObjectInPlace(void *a_pPtr)
{
    if (a_pPtr != TNULL) {
        AControllerRemovedState *pState = (AControllerRemovedState *)a_pPtr;
        new (pState) AGameState();
        pState->m_iUnk2C8 = -1;
            }
    return (TObject *)a_pPtr;
}

AControllerRemovedState::AControllerRemovedState(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnk60 = a_iUnk1;
    m_iUnk2C0 = a_iUnk2;
    m_iUnk2C8 = -1;
    m_pUnk58 = TNULL;
    m_pUnk5C = TNULL;
    m_iUnk64 = 0;
    m_iUnk2C4 = 0;
    m_uiUnk68 = 0;
}

AControllerRemovedState::~AControllerRemovedState()
{
    TINT *pRecords = &m_iUnk2C8;
    TINT i = 0;
    while (i < Unk7F013FC0(pRecords)) {
        TFree(*Unk7F013FCC((void **)pRecords, i));
        i++;
    }
}

TBOOL AControllerRemovedState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TBOOL bChanged = TFALSE;
    TUnk7F013FCC *pChosen = TNULL;
    TINT iState = 0;
    TUnk7F013FCC *pRecords = m_aRecords;
    if (m_iUnk60 == 1) {
        TINT iValid = 0;
        for (TINT i = 0; i < m_iUnk2C8 + 1; i++)
            if (pRecords[i].m_iUnk04 != 0)
                iValid++;
        if (iValid > 1) {
            for (TINT i = 0; i < m_iUnk2C8 + 1; i++) {
                TUnk7F013FCC *pRecord = &pRecords[i];
                if (pRecord->m_pDevice != TNULL) {
                    TINT iArg = 0;
                    if (pRecord->m_iUnk04 != 0)
                        iArg = Unk7F013E50(pRecord->m_pDevice);
                    if (pRecord->m_pDevice->IsEnabled() == 0 || iArg > 0) {
                        bChanged = TTRUE;
                        pChosen = pRecord;
                        iState = pRecord->m_iUnk04;
                        break;
                    }
                }
            }
        }
        if (bChanged == TTRUE) {
            TINT iValue = Unk7F013E48(pChosen->m_pDevice);
            if (iState == 0 || Unk7F013E58(iValue) == 0)
                Unk7F013E60(iValue);
            else
                Unk7F013E98(iValue, Unk7F013DD0(pChosen->m_pDevice), iState);
            m_pUnk58->SetFlag(1, TTRUE);
            return AGameState::OnUpdate(a_fDeltaTime);
        }
    }
    if (TUnk801956A0::ms_pSingleton->Unk7F027FD4() > 0) {
        Unk7F013AA0();
        return TTRUE;
    }
    m_pUnk58->SetFlag(1, TTRUE);
    Unk7F013F00();
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AControllerRemovedState::OnInsertion()
{
    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    TMalloc(0xDC);
    m_pUnk58 = new TUnk7F21863C();
    m_pUnk58->Unk7F218894((const TWCHAR *)"", 0);
    m_pUnk58->SetFlag(1, TFALSE);
    TFLOAT f0, f1;
    pRoot->GetDimensions(f0, f1);
    TMalloc(0x70);
    m_pUnk5C = new TUnk7F2AE5C0();
    m_pUnk5C->m_iUnk3C = 0xFF;
    m_pUnk5C->SetDimensions(f0, f1);
    pRoot->AddChildTail((TUnkGUIElement *)m_pUnk5C);
    pRoot->AddChildTail(m_pUnk58);
    AGameState::OnInsertion();
    m_iUnk64 = g_oTheApp.m_unk74;
    g_oTheApp.SetUnk74(0);
    m_iUnk2C4 = TUnk80195730::ms_pSingleton->Unk7F03E3B8();
    TUnk80195730::ms_pSingleton->Unk7F03E1AC(1);
}

void AControllerRemovedState::OnRemoval()
{
    m_pUnk58->RemoveFromParent();
    m_pUnk5C->RemoveFromParent();
    AGameState::OnRemoval();
    g_oTheApp.SetUnk74(m_iUnk64);

    TUnk80195730 *pManager = TUnk80195730::ms_pSingleton;
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame", 0);
        pManager->Unk7F03E060(&oName, 0);
    }
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music", 0);
        pManager->Unk7F03E060(&oName, 0);
    }
    pManager->Unk7F03E1AC(m_iUnk2C4);
}

TINT AControllerRemovedState::Unk7F013E48(TInputDeviceController *a_pDevice) { return 0; }
TINT AControllerRemovedState::Unk7F013E50(TInputDeviceController *a_pDevice) { return 0; }
TINT AControllerRemovedState::Unk7F013E58(TINT a_iValue) { return 0; }

void AControllerRemovedState::Unk7F013E60(TINT a_iValue)
{
    m_uiUnk68 = 0;
    void *pRecord = &m_uiUnk68;
    m_pUnk58->Unk7F218894((const TWCHAR *)pRecord, 0);
}

void AControllerRemovedState::Unk7F013E98(TINT a_iValue, TINT a_iIndex, TINT a_iUnk)
{
    PPropertyValue oValue(a_iIndex + 1);
    void *pRecord = &m_uiUnk68;
    Unk7F0124B0(pRecord, 0x12C, 0x3E8, &oValue);
    oValue.~PPropertyValue();
    m_pUnk58->Unk7F218894((const TWCHAR *)pRecord, 0);
}

void AControllerRemovedState::Unk7F013F00()
{
    void *pRecord = &m_uiUnk68;
    Unk7F012460(pRecord, 0x12C, 0x3E9);
    m_pUnk58->Unk7F218894((const TWCHAR *)pRecord, 0);
}

void AControllerRemovedState::Unk7F013AA0()
{
    if (m_iUnk2C0 != 0) {
        AGameState::Unk7F0111E8();
        TUnk7F1C9FA4 *pUnk = new TUnk7F1C9FA4(1);
        Unk7F1CAAEC(pUnk, (TINT)TUnk801956A0::ms_pSingleton->Unk7F027F8C());
        g_oTheApp.m_pUnk58->Unk7F011918(pUnk);
    } else {
        AGameState::Unk7F0111E8();
    }
}

TINT AControllerRemovedState::Unk7F013DD0(TInputDeviceController *a_pDevice)
{
    const TClass *pClass = &TInputGCDeviceController::ms_oClass;
    if (!a_pDevice->GetClass()->IsA(pClass))
        return 0;
    return a_pDevice->GetPortIndex();
}

void AControllerRemovedState::AddController(TInputDeviceController *a_pDevice)
{
    TINT iValue = Unk7F013E50(a_pDevice);
    TINT *pRecords = &m_iUnk2C8;
    TUnk7F013FCC *pRecord = (TUnk7F013FCC *)TMalloc(8);
    pRecord->m_iUnk04 = iValue;
    pRecord->m_pDevice = a_pDevice;
    Unk7F013FDC(pRecords, (void **)&pRecord);
    Unk7F013E48(a_pDevice);
}

TINT Unk7F013FC0(TINT *a_pCount)
{
    return *a_pCount + 1;
}

void **Unk7F013FCC(void **a_pRecords, TINT a_iIndex)
{
    return a_pRecords + 1 + a_iIndex;
}

void Unk7F013FDC(TINT *a_pCount, void **a_pValue)
{
    *a_pCount = *a_pCount + 1;
    TINT iCount = *a_pCount;
    if (iCount <= 9)
        ((void **)(a_pCount + 1))[iCount] = *a_pValue;
}
