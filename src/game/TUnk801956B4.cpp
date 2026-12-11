// Unit 0x7F02E34C-0x7F02F338: TUnk801956B4 (the command queue singleton at lbl_801956B4), split from game/Unk7F02E34C.cpp.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TObject.h"
#include "game/TUnk801956B4.h"
#include "game/TUnk801956B8.h"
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

TUnk801956B4::TUnk801956B4()
{
    m_oUnk04.m_iCount = 0;
    {
        TUnk7F02E34CEntry *p = m_oUnk04.m_aEntries;
        for (TINT i = 0; i < 4; i++) {
            p->m_iUnk00 = -1;
            p->m_iUnk04 = -1;
            p->m_iCommand = 7;
            p->m_pUnk0C = TNULL;
            p->m_i10 = 5;
            p->m_i14 = 4;
            p->m_i18 = 0;
            p++;
        }
    }
    m_oUnk78.m_iCount = 0;
    {
        TUnk7F02E34CEntry *p = m_oUnk78.m_aEntries;
        for (TINT i = 0; i < 4; i++) {
            p->m_iUnk00 = -1;
            p->m_iUnk04 = -1;
            p->m_iCommand = 7;
            p->m_pUnk0C = TNULL;
            p->m_i10 = 5;
            p->m_i14 = 4;
            p->m_i18 = 0;
            p++;
        }
    }
    m_iUnkEC = 2;
}

TUnk801956B4::~TUnk801956B4()
{
    m_oUnk04.Unk7F02F0BC();
    m_oUnk78.Unk7F02F0BC();
}

void TUnk801956B4::Unk7F02E498(TUnkCommand a_oCommand, TINT a_iValue)
{
    const TUnkCommand &key = a_oCommand;
    TUnk7F02E34CEntry e;
    if (Unk7F02E908(&key) == TFALSE) {
        e.m_iUnk00 = key.m_iUnk00;
        e.m_iUnk04 = key.m_iUnk04;
        e.m_iCommand = key.m_iCommand;
        e.m_pUnk0C = key.m_pUnk0C;
        e.m_i10 = 5;
        e.m_i14 = 4;
        e.m_i18 = a_iValue;
        m_oUnk04.Unk7F02F170(e);
    }
}

TBOOL TUnk801956B4::Unk7F02E58C(TUnkCommand a_oCommand, TINT *a_pOut)
{
    TBOOL bFound = TFALSE;
    TBOOL bAgain;
    do {
        TUnk7F02F1DCIterator it(&m_oUnk04);
        bAgain = TFALSE;
        for (;;) {
            TUnk7F02F1DCIterator end(&m_oUnk04, TUnk7F02F1F0Tag());
            if (it.m_iIndex == end.m_iIndex && it.m_pArray == end.m_pArray)
                break;
            TUnkCommand key = a_oCommand;
            TUnk7F02E34CEntry *p = &it.m_pArray->m_aEntries[it.m_iIndex];
            if (p->m_iUnk00 == key.m_iUnk00 && p->m_iUnk04 == key.m_iUnk04) {
                TINT iIndex = it.m_iIndex;
                bFound = TTRUE;
                bAgain = TTRUE;
                *a_pOut = p->m_i14;
                it.m_iIndex = iIndex;
                p->m_i14 = 0;
                p->m_i10 = 5;
                p->m_i18 = 4;
                it.Unk7F02F204(&m_oUnk04, &key, iIndex);
                break;
            }
            it.m_iIndex++;
        }
    } while (bAgain == TTRUE);
    return bFound;
}

void TUnk801956B4::Unk7F02E6FC(const TUnkCommand *a_pCommand)
{
    const TUnkCommand &key = *a_pCommand;
    TUnk7F02E34CEntry e;
    if (Unk7F02E7E8(key) == TFALSE) {
        e.m_iUnk00 = key.m_iUnk00;
        e.m_iUnk04 = key.m_iUnk04;
        e.m_iCommand = key.m_iCommand;
        e.m_pUnk0C = key.m_pUnk0C;
        e.m_i10 = 5;
        e.m_i14 = 4;
        e.m_i18 = 0;
        m_oUnk78.Unk7F02F170(e);
    }
}

TBOOL TUnk801956B4::Unk7F02E7E8(TUnkCommand a_oCommand)
{
    TUnk7F02F1DCIterator it(&m_oUnk78);
    for (;;) {
        TUnk7F02F1DCIterator end(&m_oUnk78, TUnk7F02F1F0Tag());
        if (it.m_iIndex == end.m_iIndex && it.m_pArray == end.m_pArray)
            return TFALSE;
        TUnkCommand key = a_oCommand;
        TUnk7F02E34CEntry *p = &it.m_pArray->m_aEntries[it.m_iIndex];
        if (p->m_iUnk00 == key.m_iUnk00 && p->m_iUnk04 == key.m_iUnk04)
            return TTRUE;
        it.m_iIndex++;
    }
}

TBOOL TUnk801956B4::Unk7F02E908(const TUnkCommand *a_pCommand)
{
    TUnk7F02F1DCIterator it(&m_oUnk04);
    for (;;) {
        TUnk7F02F1DCIterator end(&m_oUnk04, TUnk7F02F1F0Tag());
        if (it.m_iIndex == end.m_iIndex && it.m_pArray == end.m_pArray)
            return TFALSE;
        const TUnkCommand &key = *a_pCommand;
        const TUnk7F02E34CEntry &current = it.m_pArray->m_aEntries[it.m_iIndex];
        if (current.m_iUnk00 == key.m_iUnk00 && current.m_iUnk04 == key.m_iUnk04)
            return TTRUE;
        it.m_iIndex++;
    }
}

TBOOL TUnk801956B4::Unk7F02EA28(const TUnkCommand *a_pCommand, TINT a_i0, TINT a_i1, TINT a_i2)
{
    TUnk7F02F1DCIterator it(&m_oUnk78);
    for (;;) {
        TUnk7F02F1DCIterator end(&m_oUnk78, TUnk7F02F1F0Tag());
        if (it.m_iIndex == end.m_iIndex && it.m_pArray == end.m_pArray)
            return TFALSE;
        TUnkCommand key = *a_pCommand;
        TUnk7F02E34CEntry *p = &it.m_pArray->m_aEntries[it.m_iIndex];
        if (p->m_iUnk00 == key.m_iUnk00 && p->m_iUnk04 == key.m_iUnk04) {
            p->m_i10 = a_i0;
            p->m_i14 = a_i1;
            p->m_i18 = a_i2;
            return TTRUE;
        }
        it.m_iIndex++;
    }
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
    TUnk7F02F1DCIterator it(&m_oUnk78);
    TUnk7F02F1DCIterator end(&m_oUnk78, TUnk7F02F1F0Tag());
    TUnk7F02F1DCIterator it2(&m_oUnk78);
    TUnk801956A0 *pInput = TUnk801956A0::ms_pSingleton;
    TUnk80195D14 *pManager = TUnk80195D14::ms_pSingleton;
    while (it2 != TUnk7F02F1DCIterator(&m_oUnk78, TUnk7F02F1F0Tag())) {
        TUnk7F02E34CEntry *p = &it2.m_pArray->m_aEntries[it2.m_iIndex];
        TUnkCommand key = *p;
        if (pInput->Unk7F02783C(key.m_pUnk0C) == 0 && (p->m_i10 != 5 && p->m_i14 != 4) == TTRUE) {
            TUnkCommand oCommand;
            oCommand.m_iUnk00 = p->m_iUnk00;
            oCommand.m_iUnk04 = p->m_iUnk04;
            oCommand.m_iCommand = 0;
            oCommand.m_pUnk0C = p->m_pUnk0C;
            Unk7F02E498(oCommand, p->m_i10);
        }
        it2.m_iIndex++;
    }
    while (it != end) {
        TUnk7F02E34CEntry *p = &it.m_pArray->m_aEntries[it.m_iIndex];
        if ((p->m_i10 != 5 && p->m_i14 != 4) == TTRUE) {
            TUnkCommand oCommand = *p;
            if (oCommand.m_pUnk0C != TNULL) {
                TUnkCommand oCommandCopy = *p;
                TObject *pObject = oCommandCopy.m_pUnk0C;
                if (pObject->GetClass()->IsA(&TInputDeviceController::ms_oClass) != 0) {
                    TUnkCommand oCommandCopy2 = *p;
                    pManager->Unk7F1C5D64((TInputDevice *)oCommandCopy2.m_pUnk0C, p->m_i10, p->m_i14,
                                          p->m_i18);
                }
            }
        }
        p->m_i18 = 0;
        p->m_i10 = 5;
        p->m_i14 = 4;
        it.m_iIndex++;
    }
    Unk7F02EB94(0);
}

void TUnk801956B4::Unk7F02F074()
{
    m_oUnk04.Unk7F02F0BC();
}

void TUnk801956B4::Unk7F02F098()
{
    m_oUnk78.Unk7F02F0BC();
}

void TUnk7F02F0BCArray::Unk7F02F0BC()
{
    TINT i = 0;
    if (i < m_iCount) {
        do {
            TUnk7F02E34CEntry e;
            e.m_iUnk00 = -1;
            e.m_iUnk04 = -1;
            e.m_iCommand = 7;
            e.m_pUnk0C = TNULL;
            e.m_i10 = 5;
            e.m_i14 = 4;
            e.m_i18 = 0;
            m_aEntries[i] = e;
            i++;
        } while (i < m_iCount);
    }
    m_iCount = 0;
}

void TUnk7F02F0BCArray::Unk7F02F170(const TUnk7F02E34CEntry &a_rEntry)
{
    TUnk7F02E34CEntry *p = &m_aEntries[m_iCount];
    *p = a_rEntry;
    m_iCount++;
}

TUnk7F02F1DCIterator::TUnk7F02F1DCIterator(TUnk7F02F0BCArray *a_pArray)
    : m_iIndex(0), m_pArray(a_pArray)
{
}

// The end iterator.
TUnk7F02F1DCIterator::TUnk7F02F1DCIterator(TUnk7F02F0BCArray *a_pArray, TUnk7F02F1F0Tag)
    : m_iIndex(a_pArray->m_iCount), m_pArray(a_pArray)
{
}

void TUnk7F02F1DCIterator::Unk7F02F204(TUnk7F02F0BCArray *a_pArray, const TUnkCommand *a_pCommand, TINT a_iIndex)
{
    TINT i = a_pCommand->m_iUnk00;
    if (i < a_pArray->m_iCount - 1) {
        TUnk7F02E34CEntry *p = &a_pArray->m_aEntries[i];
        do {
            TUnk7F02E34CEntry o = p[1];
            *p = o;
            i++;
            p++;
        } while (i < a_pArray->m_iCount - 1);
    }
    TUnk7F02E34CEntry e;
    e.m_iUnk00 = -1;
    e.m_iUnk04 = -1;
    e.m_iCommand = 7;
    e.m_pUnk0C = TNULL;
    e.m_i10 = 5;
    e.m_i14 = 4;
    e.m_i18 = 0;
    a_pArray->m_aEntries[a_pArray->m_iCount - 1] = e;
    a_pArray->m_iCount--;
    m_iIndex = a_pCommand->m_iUnk00;
    m_pArray = a_pArray;
}
