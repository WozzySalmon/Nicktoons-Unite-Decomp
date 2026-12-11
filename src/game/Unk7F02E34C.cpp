// Unit 0x7F02F338-0x7F02FE88: TUnk801956B8 (the singleton at lbl_801956B8) and TUnk7F02FA7C.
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

void Unk7F2AC144(TINT a_i0, TINT a_i1) __asm__("Unk7F2AC144__17TUnk7F2ABEBCEntryPQ224TInputGCDeviceController12MotorCommandi");

TBOOL Unk7F2ABF10(TUnk7F2ABEBCEntry *a_pEntry) __asm__("Unk7F2ABF10__17TUnk7F2ABEBCEntryP24TInputGCDeviceController");

void *Unk7F2ADD64(const char *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");

void Unk7F2ADDA4(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

TUnk801956B8::TUnk801956B8()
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
    m_i404 = -1;
    m_iUnk408 = 0;
}

TUnk801956B8::~TUnk801956B8()
{
    Unk7F02F654();
}

void TUnk801956B8::Unk7F02F408(TFLOAT a_fDeltaTime)
{
    TINT ai00[4], ai18[4];
    for (TINT i = 0; i < 4; i++) {
        ai00[i] = -1;
        ai18[i] = -1;
    }
    TUnk7F02F74CEntry *pEntries = m_aEntries;
    for (TINT i = 0; i < 32; i++) {
        TUnk7F02F74CEntry *p = &pEntries[i];
        if (!(p->m_f04 >= 0.0f)) {
            if (p->m_i10 == 1)
                p->m_f04 = p->m_f08;
            else {
                p->m_i00 = 5;
                p->m_f04 = -1.0f;
                p->m_f08 = 0.0f;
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
    if (TUnk801956A0::IsSingletonCreated() == TTRUE && TUnk80195D14::IsSingletonCreated() == TTRUE) {
        TUnk801956A0 *pInput = TUnk801956A0::ms_pSingleton;
        TUnk80195D14 *pManager = TUnk80195D14::ms_pSingleton;
        for (TINT i = 0; i < 4; i++) {
            TINT iIndex = ai00[i];
            APlayerEntity *pPlayer = pManager->GetPlayer(i);
            if (pPlayer != TNULL && iIndex != -1) {
                if (pPlayer->Unk7F080388() == TTRUE && pManager->m_aiControllers[i] != 0) {
                    TInputDevice *pDevice = (TInputDevice *)pManager->m_aiControllers[i];
                    TUnk7F2ABEBCEntry *pMap = pInput->Unk7F027D18(pDevice);
                    if (pMap != TNULL && m_iUnk408 == 0) {
                        TUnk7F02F74CEntry *p = &pEntries[iIndex];
                        reinterpret_cast<TUnk7F2ABEBCEntry *>(pMap)->Unk7F2AC144(
                            reinterpret_cast<TInputGCDeviceController::MotorCommand *>(p->m_i18), p->m_i1C);
                    }
                }
            }
        }
    }
    for (TINT i = 0; i < 32; i++) {
        TUnk7F02F74CEntry *p = &pEntries[i];
        if (p->m_i14 != -1 && !(p->m_f04 < 0.0f))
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
    if (Unk7F02FA48(a_iIndex, &pSounds, &iCount) == 1) {
        const TUnk800B7048Float *pEnd = pSounds + iCount;
        return pEnd[-1].m_fValue;
    }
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
    m_pEntries = new TUnk7F2ABEBCEntry[4];
    m_iCount = 4;
    m_iFlags = 1;
    Unk7F02FCFC(g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.m_bUnk9 == 1);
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
        if (m_pEntries[i].m_pController != TNULL)
            m_pEntries[i].Unk7F2ABFA4(a_iValue);
    }
    m_iFlags = (a_iValue != 0) ? (m_iFlags | 1) : (m_iFlags & ~1);
}

TUnk7F2ABEBCEntry *TUnk7F02FA7C::Unk7F02FDA0()
{
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_pController == TNULL) {
            if (Unk7F2ABF10(&m_pEntries[i]) != 0) {
                m_pEntries[i].Unk7F2ABFA4(m_iFlags & 1);
                return &m_pEntries[i];
            }
            m_pEntries[i].Unk7F2ABF2C();
            return TNULL;
        }
    }
    return TNULL;
}

TBOOL TUnk7F02FA7C::Unk7F02FE44(TUINT a_iIndex, const TUnk800B7048Float **a_ppSounds, TINT *a_pCount)
{
    if (a_iIndex <= 9) {
        *a_ppSounds = s_aUnk7F02FAC8Table[a_iIndex].m_pSounds;
        *a_pCount = s_aUnk7F02FAC8Table[a_iIndex].m_iCount;
        return TTRUE;
    }
    *a_ppSounds = TNULL;
    *a_pCount = 0;
    return TFALSE;
}
