// Unit 0x7F02E34C-0x7F03014C (was game/Unk7F02E34C.cpp).

#include <new>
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

// Other units' functions and objects.
TUnk7F02FA7C *TUnk7F02FA7C::ms_pSingleton = TNULL;
// The ten controller-glyph tables in this unit's .data. The first has four
// records, the others two; the values are the floats the game uses for the
// button prompts (0.25, 0.5, 0.75, 0.1, 0.2, 0.3, 0.4, 0.6, 0.3, 0.6, 0.9).
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs0[4] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.25f, { 0, 0, 0, 1 } },
    { 0.50f, { 0, 0, 0, 0 } },
    { 0.75f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs1[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.10f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs2[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.20f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs3[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.30f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs4[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.20f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs5[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.40f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs6[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.60f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs7[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.30f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs8[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.60f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Float s_aUnk7F02FAC8Glyphs9[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.90f, { 0, 0, 0, 2 } },
};
static TUnk800B7048Entry s_aUnk7F02FAC8Table[10] = {
    { s_aUnk7F02FAC8Glyphs0, 4 },
    { s_aUnk7F02FAC8Glyphs1, 2 },
    { s_aUnk7F02FAC8Glyphs2, 2 },
    { s_aUnk7F02FAC8Glyphs3, 2 },
    { s_aUnk7F02FAC8Glyphs4, 2 },
    { s_aUnk7F02FAC8Glyphs5, 2 },
    { s_aUnk7F02FAC8Glyphs6, 2 },
    { s_aUnk7F02FAC8Glyphs7, 2 },
    { s_aUnk7F02FAC8Glyphs8, 2 },
    { s_aUnk7F02FAC8Glyphs9, 2 },
};
void Unk7F2AC144(TINT a_i0, TINT a_i1) __asm__("fn_7F2AC144");
TBOOL Unk7F2ABF10() __asm__("fn_7F2ABF10");
void *Unk7F2ADD64(const char *a_szName) __asm__("fn_7F2ADD64");
void Unk7F2ADDA4(void *a_pFont) __asm__("fn_7F2ADDA4");

TUnk801956B4::TUnk801956B4()
{
    ms_pSingleton = this;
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
    ms_pSingleton = TNULL;
}

void TUnk801956B4::Unk7F02E498(TINT a_iUnk, const TUnkCommand *a_pCommand, TINT a_iValue)
{
    const TUnkCommand &key = *a_pCommand;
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

TBOOL TUnk801956B4::Unk7F02E58C(const TUnkCommand *a_pCommand, TINT *a_pOut)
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
            TUnkCommand key = *a_pCommand;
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
    if (Unk7F02E7E8(&key) == TFALSE) {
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

TBOOL TUnk801956B4::Unk7F02E7E8(const TUnkCommand *a_pCommand)
{
    TUnk7F02F1DCIterator it(&m_oUnk78);
    for (;;) {
        TUnk7F02F1DCIterator end(&m_oUnk78, TUnk7F02F1F0Tag());
        if (it.m_iIndex == end.m_iIndex && it.m_pArray == end.m_pArray)
            return TFALSE;
        TUnkCommand key = *a_pCommand;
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
        TUnk801956A0::DeviceList::Iterator it = TUnk801956A0::ms_pSingleton->m_oActiveDevices.Unk7F013368();
        TUnk801956A0::DeviceList::Iterator end = TUnk801956A0::ms_pSingleton->m_oActiveDevices.Unk7F013378();
        while (it != end) {
            TInputDevice *pDevice = it->m_pDevice;
            TUnkCommand oCommand = TUnk801956A0::ms_pSingleton->Unk7F027BF4(pDevice);
            Unk7F02E6FC(&oCommand);
            if (TUnk80195D14::ms_pSingleton != TNULL) {
                TINT iPlayer = TUnk80195D14::ms_pSingleton->Unk7F1C69C4(pDevice);
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(iPlayer);
                if (pPlayer != TNULL) {
                    TUINT8 iSlot = 4;
                    for (TUINT8 i = 0; i < 4; i++) {
                        if (TUnk80195D14::ms_pSingleton->m_aiControllers[i] == iPlayer) {
                            iSlot = i;
                            break;
                        }
                    }
                    Unk7F02EA28(&oCommand, iPlayer, pPlayer->m_iUnk314, iSlot);
                }
            }
            it = it->m_pNext;
        }
    }
}

void TUnk801956B4::Unk7F02ED38(TINT a_iUnk)
{
    TUnk7F02F1DCIterator it(&m_oUnk78);
    TUnk7F02F1DCIterator it2(&m_oUnk78);
    for (;;) {
        TUnk7F02F1DCIterator end2(&m_oUnk78, TUnk7F02F1F0Tag());
        if (it2.m_iIndex == end2.m_iIndex && it2.m_pArray == end2.m_pArray)
            break;
        TUnk7F02E34CEntry *p = &it2.m_pArray->m_aEntries[it2.m_iIndex];
        TUnk7F02E34CEntry key = *p;
        if (TUnk801956A0::ms_pSingleton->Unk7F02783C(key.m_pUnk0C) == 0 && key.m_i10 != 5 && key.m_i14 != 4) {
            TUnk7F02E34CEntry copy = key;
            Unk7F02E498(0, &copy, p->m_i14);
        }
        it2.m_iIndex++;
    }
    for (;;) {
        TUnk7F02F1DCIterator end(&m_oUnk78, TUnk7F02F1F0Tag());
        if (it.m_iIndex == end.m_iIndex && it.m_pArray == end.m_pArray)
            break;
        TUnk7F02E34CEntry *p = &it.m_pArray->m_aEntries[it.m_iIndex];
        if (p->m_i10 != 5 && p->m_i14 != 4) {
            if (p->m_pUnk0C != TNULL) {
                TUnk7F02E34CEntry copy = *p;
                TObject *pObject = copy.m_pUnk0C;
                TClass *pClass = pObject->GetClass();
                if (pClass->IsA(&TInputDeviceController::ms_oClass) != 0) {
                    TUnk80195D14::ms_pSingleton->Unk7F1C5D64(copy.m_pUnk0C, p->m_i10, p->m_i14, p->m_i18, p, copy.m_iCommand, it.m_iIndex);
                }
            }
            p->m_i18 = 0;
            p->m_i10 = 5;
            p->m_i14 = 4;
        }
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

TUnk801956B8::TUnk801956B8()
{
    ms_pSingleton = this;
    TUnk7F02F74CEntry *p = m_aEntries;
    for (TINT i = 0; i < 32; i++) {
        p->m_i00 = 5;
        p->m_f04 = -1.0f;
        p->m_f08 = 0.0f;
        p->m_i0C = TNULL;
        p->m_i10 = 0;
        p->m_i14 = -1;
        p->m_i18 = 0;
        p->m_i1C = 0;
        p++;
    }
    m_i404 = -1;
    m_iUnk408 = 0;
}

TUnk801956B8::~TUnk801956B8()
{
    Unk7F02F654();
    ms_pSingleton = TNULL;
}

void TUnk801956B8::Unk7F02F408(TFLOAT a_fDeltaTime)
{
    TFLOAT fZero = 0.0f;
    TINT ai00[4], ai18[4];
    for (TINT i = 0; i < 4; i++) {
        ai00[i] = -1;
        ai18[i] = -1;
    }
    for (TINT i = 0; i < 32; i++) {
        TUnk7F02F74CEntry *p = &m_aEntries[i];
        if (p->m_f04 >= -1.0f) {
            if (p->m_i10 == 1)
                p->m_f04 = p->m_f08;
            else {
                p->m_i00 = 5;
                p->m_f04 = -1.0f;
                p->m_f08 = fZero;
                p->m_i0C = TNULL;
                p->m_i10 = 0;
                p->m_i14 = -1;
                p->m_i18 = 0;
                p->m_i1C = 0;
            }
        }
        if (p->m_f04 == p->m_f08 && p->m_i00 != 5) {
            TINT iIndex = p->m_i00;
            if (Unk7F02F7FC(ai18[iIndex], p->m_i0C) == TTRUE) {
                ai00[iIndex] = i;
                ai18[iIndex] = p->m_i0C;
            }
        }
    }
    if (TUnk801956A0::ms_pSingleton != TNULL && TUnk80195D14::ms_pSingleton != TNULL) {
        for (TINT i = 0; i < 4; i++) {
            APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers[i];
            TINT iIndex = ai00[i];
            if (pPlayer != TNULL && iIndex != -1) {
                if (pPlayer->Unk7F080388() == TTRUE && TUnk80195D14::ms_pSingleton->m_aiControllers[i] != 0) {
                    TInputDevice *pDevice = (TInputDevice *)TUnk80195D14::ms_pSingleton->m_aiControllers[i];
                    TUnk801956BC *pMap = TUnk801956A0::ms_pSingleton->Unk7F027D18(pDevice);
                    if (pMap != TNULL && m_iUnk408 == 0) {
                        TUnk7F02F74CEntry *p = &m_aEntries[iIndex];
                        Unk7F2AC144(p->m_i18, p->m_i1C);
                    }
                }
            }
        }
    }
    for (TINT i = 0; i < 32; i++) {
        TUnk7F02F74CEntry *p = &m_aEntries[i];
        if (p->m_i14 != -1 && p->m_f04 >= -1.0f)
            p->m_f04 -= a_fDeltaTime;
    }
}

void TUnk801956B8::Unk7F02F654()
{
    TUnk7F02F74CEntry *p = m_aEntries;
    for (TINT i = 0; i < 32; i++) {
        p->m_i00 = 5;
        p->m_f04 = -1.0f;
        p->m_f08 = 0.0f;
        p->m_i0C = TNULL;
        p->m_i10 = 0;
        p->m_i14 = -1;
        p->m_i18 = 0;
        p->m_i1C = 0;
        p++;
    }
}

void TUnk801956B8::Unk7F02F6A8(TINT a_iIndex)
{
    TUnk7F02F74CEntry *p = &m_aEntries[a_iIndex];
    p->m_i00 = 5;
    p->m_f04 = -1.0f;
    p->m_f08 = 0.0f;
    p->m_i0C = TNULL;
    p->m_i10 = 0;
    p->m_i14 = -1;
    p->m_i18 = 0;
    p->m_i1C = 0;
}

TINT TUnk801956B8::Unk7F02F6F4(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    return Unk7F02F74C(a_i0, Unk7F02F90C(a_i1, a_i2), a_i3, a_i4);
}

TINT TUnk801956B8::Unk7F02F74C(TINT a_i0, TINT a_iSound, TINT a_i2, TINT a_i3)
{
    TUnk7F02F74CEntry entry;
    entry.m_i00 = 5;
    entry.m_f04 = -1.0f;
    entry.m_f08 = 0.0f;
    entry.m_i0C = 0;
    entry.m_i10 = 0;
    entry.m_i14 = -1;
    entry.m_i18 = 0;
    entry.m_i1C = 0;
    entry.m_i00 = a_iSound;
    entry.m_i18 = a_i2;
    const TUnk800B7048Float *pSounds;
    TINT iCount;
    Unk7F02FA48(a_i0, &pSounds, &iCount);
    TFLOAT f = Unk7F02F9EC(a_i0);
    entry.m_i10 = a_i3;
    entry.m_f04 = f;
    entry.m_f08 = f;
    return Unk7F02F81C(entry);
}

TBOOL TUnk801956B8::Unk7F02F7FC(TINT a_i0, TINT a_i1)
{
    if (a_i1 == 999)
        return TTRUE;
    return a_i1 > a_i0;
}

TINT TUnk801956B8::Unk7F02F81C(const TUnk7F02F74CEntry &a_rEntry)
{
    TINT i = Unk7F02F8A8();
    if (i == -1)
        return -1;
    m_aEntries[i] = a_rEntry;
    return i;
}

TINT TUnk801956B8::Unk7F02F8A8()
{
    TINT i = m_i404 + 1;
    TUnk7F02F74CEntry *p = &m_aEntries[i];
    if (i == 32) {
        p = m_aEntries;
        i = 0;
    }
    for (;;) {
        if (i == m_i404)
            return -1;
        if (p->m_f04 < 0.0f)
            break;
        p++;
        i++;
        if (i == 32) {
            p = m_aEntries;
            i = 0;
        }
    }
    m_i404 = i;
    return i;
}

TINT TUnk801956B8::Unk7F02F90C(TINT a_i0, TINT a_i1)
{
    switch (a_i0) {
    case 0:
        switch (a_i1) {
        case 0: return 9;
        case 1: return 8;
        case 2: return 7;
        }
        break;
    case 1:
        switch (a_i1) {
        case 0: return 6;
        case 1: return 5;
        case 2: return 4;
        }
        break;
    case 2:
        switch (a_i1) {
        case 0: return 3;
        case 1: return 2;
        case 2: return 1;
        }
        break;
    }
    return -1;
}

TFLOAT TUnk801956B8::Unk7F02F9EC(TINT a_iIndex)
{
    const TUnk800B7048Float *pSounds = TNULL;
    TINT iCount = 0;
    if (Unk7F02FA48(a_iIndex, &pSounds, &iCount) == 1)
        return pSounds[iCount - 1].m_fValue;
    return -1.0f;
}

TBOOL TUnk801956B8::Unk7F02FA48(TINT a_iIndex, const TUnk800B7048Float **a_ppSounds, TINT *a_pCount)
{
    TUnk7F02FA7C *pSingleton = TUnk7F02FA7C::ms_pSingleton;
    if (pSingleton != TNULL)
        return pSingleton->Unk7F02FE44(a_iIndex, a_ppSounds, a_pCount);
    return TFALSE;
}

TUnk7F02FA7C::TUnk7F02FA7C()
{
    m_pEntries = TNULL;
    m_iCount = 0;
    m_iFlags = 0;
    ms_pSingleton = this;
}

TUnk7F02FA7C::~TUnk7F02FA7C()
{
    ms_pSingleton = TNULL;
}

TBOOL TUnk7F02FA7C::Unk7F02FAC8()
{
    TUnk7F2ABEBCEntry *p = new TUnk7F2ABEBCEntry[4];
    for (TINT i = 3; i >= 0; i--)
        p[i].Unk7F2ABEBC();
    m_iCount = 4;
    m_pEntries = p;
    m_iFlags = 1;
    TBOOL b = (g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.m_bUnk9 ^ 1) != 0;
    Unk7F02FCFC(b);
    return TTRUE;
}

void TUnk7F02FA7C::Unk7F02FB6C(TFLOAT a_fValue)
{
    if (((m_iFlags & 1) || TUnk801956B4::ms_pSingleton->m_iUnkEC == 0) && !(m_iFlags & 2)) {
        for (TINT i = 0; i < m_iCount; i++)
            m_pEntries[i].Unk7F2ABFF0(a_fValue);
    }
}

void TUnk7F02FA7C::Unk7F02FBFC()
{
    if (m_pEntries != TNULL) {
        TUnk7F2ABEBCEntry *pEnd = m_pEntries + m_iCount;
        while (m_pEntries != pEnd) {
            pEnd--;
            pEnd->Unk7F2ABEE8(0);
        }
        delete[] m_pEntries;
    }
    m_pEntries = TNULL;
    m_iCount = 0;
}

void TUnk7F02FA7C::Unk7F02FC78(TINT a_iValue)
{
    for (TINT i = 0; i < m_iCount; i++)
        m_pEntries[i].Unk7F2AC0E0(a_iValue);
    m_iFlags = (a_iValue != 0) ? (m_iFlags | 2) : (m_iFlags & ~2);
}

void TUnk7F02FA7C::Unk7F02FCFC(TINT a_iValue)
{
    g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.Unk7F2408F8(a_iValue);
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_i04 != 0)
            m_pEntries[i].Unk7F2ABFA4(a_iValue);
    }
    m_iFlags = (a_iValue != 0) ? (m_iFlags | 1) : (m_iFlags & ~1);
}

void *TUnk7F02FA7C::Unk7F02FDA0()
{
    for (TINT i = 0; i < m_iCount; i++) {
        TUnk7F2ABEBCEntry *p = &m_pEntries[i];
        if (p->m_i04 == 0) {
            if (Unk7F2ABF10() != 0) {
                p->Unk7F2ABFA4(m_iFlags & 1);
                return p;
            }
            p->Unk7F2ABF2C();
            return TNULL;
        }
    }
    return TNULL;
}

TBOOL TUnk7F02FA7C::Unk7F02FE44(TUINT a_iIndex, const TUnk800B7048Float **a_ppSounds, TINT *a_pCount)
{
    if (a_iIndex <= 9) {
        const TUnk800B7048Entry *pEntry = &s_aUnk7F02FAC8Table[a_iIndex];
        *a_ppSounds = pEntry->m_pSounds;
        *a_pCount = pEntry->m_iCount;
        return TTRUE;
    }
    *a_ppSounds = TNULL;
    *a_pCount = 0;
    return TFALSE;
}

void Unk7F02FE88()
{
    TUnk801956C0::ms_pSingleton = static_cast<TUnk801956C0 *>(Unk7F2ADD64("Rekord_16"));
    TUnk801956C4::ms_pValue = Unk7F2ADD64("CCThatsAllFolks_18");
    TUnk801956C8::ms_pSingleton = Unk7F2ADD64("Elektron");
    TUnk801956CC::ms_pSingleton = static_cast<TUnk801956CC *>(Unk7F2ADD64("CCThatsAllFolks_28"));
    TUnk801956D0::ms_pSingleton = Unk7F2ADD64("DebugFont");
}

void Unk7F02FEF4()
{
    Unk7F2ADDA4(TUnk801956C0::ms_pSingleton);
    TUnk801956C0::ms_pSingleton = TNULL;
    Unk7F2ADDA4(TUnk801956C4::ms_pValue);
    TUnk801956C4::ms_pValue = TNULL;
    Unk7F2ADDA4(TUnk801956C8::ms_pSingleton);
    TUnk801956C8::ms_pSingleton = TNULL;
    Unk7F2ADDA4(TUnk801956CC::ms_pSingleton);
    TUnk801956CC::ms_pSingleton = TNULL;
    Unk7F2ADDA4(TUnk801956D0::ms_pSingleton);
    TUnk801956D0::ms_pSingleton = TNULL;
}

TDEFINE_CLASS(AGUIAudioContext, TGUIAudioContext, 0x10000, 4);

AGUIAudioContext::AGUIAudioContext()
{
}

void AGUIAudioContext::PlaySound(TINT16 a_iSoundID)
{
    if (a_iSoundID >= 0)
        TUnk80195730::ms_pSingleton->Unk7F03CBE8(a_iSoundID);
}
