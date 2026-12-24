// Unit 0x7F02E34C-0x7F02F338: TUnk801956B4 (the command queue singleton at lbl_801956B4), split from game/Unk7F02E34C.cpp.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TObject.h"
#include "game/TUnk801956B4.h"
#include "game/AVibrationManager.h"
#include "game/TUnk7F02FA7C.h"
#include "game/AGUIAudioContext.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956C0.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk801956C8.h"
#include "game/APlayerEntity.h"
#include "game/AApplication.h"
#include "game/TUnk800B7048.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TInputDeviceController.h"

template <> void T2Vector<TUnk7F02E34CEntry, 4>::Clear();
template <> void T2Vector<TUnk7F02E34CEntry, 4>::PushBack(const TUnk7F02E34CEntry &a_rItem);
template <> T2Vector<TUnk7F02E34CEntry, 4>::Iterator T2Vector<TUnk7F02E34CEntry, 4>::Begin();
template <> T2Vector<TUnk7F02E34CEntry, 4>::Iterator T2Vector<TUnk7F02E34CEntry, 4>::End();
template <>
T2Vector<TUnk7F02E34CEntry, 4>::Iterator T2Vector<TUnk7F02E34CEntry, 4>::Erase(const Iterator &a_rIterator);

TUnk801956B4::TUnk801956B4()
{
    m_iUnkEC = 2;
}

TUnk801956B4::~TUnk801956B4()
{
    m_oUnk04.Clear();
    m_oUnk78.Clear();
}

void TUnk801956B4::Unk7F02E498(TUnkCommand a_oCommand, TINT a_iValue)
{
    if (Unk7F02E908(a_oCommand) == TFALSE) {
        TUnk7F02E34CEntry oEntry;
        oEntry.SetCommand(a_oCommand);
        oEntry.m_i10 = a_iValue;
        m_oUnk04.PushBack(oEntry);
    }
}

TBOOL TUnk801956B4::Unk7F02E58C(TUnkCommand a_oCommand, TINT *a_pOut)
{
    TBOOL bFound = TFALSE;
    TBOOL bAgain;
    do {
        bAgain = TFALSE;
        for (TUnk7F02F0BCArray::Iterator it = m_oUnk04.Begin(); it != m_oUnk04.End(); ++it) {
            if ((it.Value().GetCommand() == a_oCommand) == TTRUE) {
                *a_pOut = it.Value().m_i10;
                m_oUnk04.Erase(TUnk7F02F0BCArray::Iterator(it));
                bFound = TTRUE;
                bAgain = TTRUE;
                break;
            }
        }
    } while (bAgain == TTRUE);
    return bFound;
}

void TUnk801956B4::Unk7F02E6FC(const TUnkCommand *a_pCommand)
{
    if (Unk7F02E7E8(*a_pCommand) == TFALSE) {
        TUnk7F02E34CEntry oEntry;
        oEntry.SetCommand(*a_pCommand);
        m_oUnk78.PushBack(oEntry);
    }
}

TBOOL TUnk801956B4::Unk7F02E7E8(TUnkCommand a_oCommand)
{
    for (TUnk7F02F0BCArray::Iterator it = m_oUnk78.Begin(); it != m_oUnk78.End(); ++it) {
        if ((it.Value().GetCommand() == a_oCommand) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk801956B4::Unk7F02E908(TUnkCommand a_oCommand)
{
    for (TUnk7F02F0BCArray::Iterator it = m_oUnk04.Begin(); it != m_oUnk04.End(); ++it) {
        if ((it.Value().GetCommand() == a_oCommand) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk801956B4::Unk7F02EA28(const TUnkCommand *a_pCommand, TINT a_i0, TINT a_i1, TINT a_i2)
{
    for (TUnk7F02F0BCArray::Iterator it = m_oUnk78.Begin(); it != m_oUnk78.End(); ++it) {
        if ((it.Value().GetCommand() == *a_pCommand) == TTRUE) {
            it.Value().m_i10 = a_i0;
            it.Value().m_i14 = a_i1;
            it.Value().m_i18 = a_i2;
            return TTRUE;
        }
    }
    return TFALSE;
}

void TUnk801956B4::Update(TFLOAT a_fDeltaTime)
{
}

void TUnk801956B4::Unk7F02EB94(TINT a_iUnk)
{
    if (m_iUnkEC == 0 || a_iUnk != 0) {
        Unk7F02F098();
        TUnk801956A0 *pInput = TUnk801956A0::ms_pSingleton;
        TUnk801956A0::DeviceList *pList = &pInput->m_oActiveDevices;
        TUnk801956A0::DeviceList::Iterator it = pList->Unk7F013368();
        while (it != pList->Unk7F013378()) {
            TInputDevice *pDevice = it->m_pDevice;
            TUnkCommand oCommand = pInput->Unk7F027BF4(pDevice);
            {
                TUnkCommand oCommandCopy = oCommand;
                Unk7F02E6FC(&oCommandCopy);
            }
            if (TUnk80195D14::IsSingletonCreated() == TTRUE) {
                TUnk80195D14 *pManager = TUnk80195D14::ms_pSingleton;
                TINT iPlayer = pManager->Unk7F1C69C4(pDevice);
                APlayerEntity *pPlayer = pManager->GetPlayer(iPlayer);
                if (pPlayer != TNULL) {
                    TUnkCommand oCommandCopy = oCommand;
                    Unk7F02EA28(&oCommandCopy, iPlayer, pPlayer->m_iUnk314,
                                 pManager->FindUnk2DC(iPlayer));
                }
            }
            ++it;
        }
    }
}

void TUnk801956B4::Unk7F02ED38()
{
    TUnk7F02F0BCArray::Iterator it = m_oUnk78.Begin();
    TUnk7F02F0BCArray::Iterator end = m_oUnk78.End();
    TUnk80195D14 *pManager = TUnk80195D14::ms_pSingleton;
    TUnk801956A0 *pInput = TUnk801956A0::ms_pSingleton;
    for (TUnk7F02F0BCArray::Iterator it2 = m_oUnk78.Begin(); it2 != m_oUnk78.End(); ++it2) {
        if (pInput->Unk7F02783C(it2.Value().GetCommand().m_pUnk0C) == 0) {
            if (it2.Value().IsSet() == TTRUE) {
                TUnkCommand oCommand = it2.Value().GetCommand();
                oCommand.m_iCommand = 0;
                Unk7F02E498(oCommand, it2.Value().m_i10);
            }
        }
    }
    while (it != end) {
        if (it.Value().IsSet() == TTRUE) {
            TUnkCommand oCommand = it.Value().GetCommand();
            if (oCommand.m_pUnk0C != TNULL) {
                TUnkCommand oCommand2 = it.Value().GetCommand();
                if (oCommand2.m_pUnk0C->IsA(&TInputDeviceController::ms_oClass)) {
                    TUnkCommand oCommand3 = it.Value().GetCommand();
                    pManager->Unk7F1C5D64(oCommand3.m_pUnk0C, it.Value().m_i10, it.Value().m_i14,
                                          it.Value().m_i18);
                }
            }
        }
        it.Value().Reset();
        ++it;
    }
    Unk7F02EB94(0);
}

void TUnk801956B4::Unk7F02F074()
{
    m_oUnk04.Clear();
}

void TUnk801956B4::Unk7F02F098()
{
    m_oUnk78.Clear();
}

template <> void T2Vector<TUnk7F02E34CEntry, 4>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = TUnk7F02E34CEntry();
    m_iNumElements = 0;
}

template <> void T2Vector<TUnk7F02E34CEntry, 4>::PushBack(const TUnk7F02E34CEntry &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> T2Vector<TUnk7F02E34CEntry, 4>::Iterator T2Vector<TUnk7F02E34CEntry, 4>::Begin()
{
    return Iterator(0, this);
}

template <> T2Vector<TUnk7F02E34CEntry, 4>::Iterator T2Vector<TUnk7F02E34CEntry, 4>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
T2Vector<TUnk7F02E34CEntry, 4>::Iterator T2Vector<TUnk7F02E34CEntry, 4>::Erase(const Iterator &a_rIterator)
{
    TINT i = a_rIterator.Index();
    for (; i < m_iNumElements - 1; i++)
        m_aItems[i] = m_aItems[i + 1];

    m_aItems[m_iNumElements - 1] = TUnk7F02E34CEntry();
    m_iNumElements--;

    return Iterator(a_rIterator.m_iIndex, this);
}
