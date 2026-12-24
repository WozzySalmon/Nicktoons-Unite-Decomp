// Unit 0x7F240314-0x7F240980: TUnk7F240314.
#include <new>
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TMemory.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/ALoadingScreenState.h"

// --- TUnk7F240314 / TUnk7F2402AC ---

// A stripped function's zero word comes before the constructor's "NT".
static TSTRIPPED TFLOAT TUnk7F240314_StrippedZero() { return 0.0f; }

TUnk7F240314::TUnk7F240314(TUINT a_uiAlignment, TUINT a_uiSize, TUINT a_uiDataOffset, TUINT a_uiHeaderSize)
{
    TUINT uiHeader = a_uiHeaderSize + 0xD0;
    TUINT uiSize = a_uiDataOffset + uiHeader;
    TUINT uiAllocSize = ((uiSize + a_uiAlignment) - 1) & ~(a_uiAlignment - 1);
    m_uiSize = uiSize;
    m_uiAllocSize = uiAllocSize;
    m_pData = (TUINT8 *)TMemalign(a_uiSize, uiAllocSize);
    TUtil::MemSet(m_pData, 0, m_uiAllocSize);
    m_pUnkC = (TUnk7F240314_C *)(m_pData + a_uiDataOffset);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_uiUnk4 = 0xD0;
    InitData();
}

TUnk7F240314::~TUnk7F240314()
{
    TFree(m_pData);
}

void TUnk7F240314_C::Init()
{
    m_oUnkC0.SetDefaults();
}

void TUnk7F240314::InitData()
{
    ((TUnk7F240314_C *)m_pUnkC)->Init();
}

void TUnk7F240314::InitHeader()
{
    TUtil::MemSet(m_pUnkC, 0, 0xC);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_uiUnk4 = 0xD0;
    m_pUnkC->m_uiUnk8 = 0;
}

void TUnk7F240314::UpdateChecksum()
{
    m_pUnkC->m_uiUnk8 = CalculateChecksum();
}

TBOOL TUnk7F240314::IsValid()
{
    if (TStringManager::String8CompareNoCase((TCHAR *)m_pUnkC, "NT", 2) != 0) {
        return TFALSE;
    }
    if (m_pUnkC->m_uiUnk4 != 0xD0) {
        return TFALSE;
    }
    if (m_pUnkC->m_uiUnk8 != CalculateChecksum()) {
        return TFALSE;
    }
    if (!m_pUnkC->m_oUnkC0.IsValid()) {
        return TFALSE;
    }
    return TTRUE;
}

TUINT32 TUnk7F240314::CalculateChecksum()
{
    TUINT32 uiOld = m_pUnkC->m_uiUnk8;
    m_pUnkC->m_uiUnk8 = 0;
    TUINT32 uiCrc = TUtil::CRC32(m_pData, m_uiSize);
    m_pUnkC->m_uiUnk8 = uiOld;
    return uiCrc;
}

void TUnk7F240314::CopyFrom(TUnk7F240314 *a_pOther)
{
    TUtil::MemCopy(m_pData, a_pOther->m_pData, m_uiSize);
}

TINT Unk8001A008() __asm__("fn_8001A008");

void TUnk7F240314_C0::SetDefaults()
{
    m_fUnk0 = 1.0f;
    m_fUnk4 = 0.5f;
    if (Unk8001A008() == 0)
        m_iUnk8 = 2;
    else
        m_iUnk8 = 4;
    m_bUnk9 = 0;
}

void ApplyVolumes(TUnk7F240314_C0 *a_pThis)
{
    if (ASoundManager::IsSingletonCreated()) {
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame", TNULL), a_pThis->m_fUnk0, 0.0f);
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI", TNULL), a_pThis->m_fUnk0, 0.0f);
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO", TNULL), a_pThis->m_fUnk0, 0.0f);
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music", TNULL), a_pThis->m_fUnk4, 0.0f);
        if (Unk8001A008() == 0)
            a_pThis->m_iUnk8 = 2;
        else
            a_pThis->m_iUnk8 = 4;
        ASoundManager::GetSingleton()->SetSpeakerMode(a_pThis->GetSpeakerMode());
    }
    if (TUnk7F02FA7C::ms_pSingleton)
        TUnk7F02FA7C::ms_pSingleton->Unk7F02FCFC(a_pThis->m_bUnk9 == TTRUE);
}

TBOOL TUnk7F240314_C0::IsValid()
{
    if (m_fUnk0 < 0.0f || m_fUnk0 > 1.0f) {
        return TFALSE;
    }
    if (m_fUnk4 < 0.0f || m_fUnk4 > 1.0f) {
        return TFALSE;
    }
    if (m_iUnk8 != 2 && m_iUnk8 != 4) {
        return TFALSE;
    }
    return m_bUnk9 <= 1;
}

void TUnk7F240314_C0::SetSoundVolume(TFLOAT a_fValue)
{
    m_fUnk0 = a_fValue;
}

void TUnk7F240314_C0::SetMusicVolume(TFLOAT a_fValue)
{
    m_fUnk4 = a_fValue;
}

void TUnk7F240314_C0::SetSpeakerMode(TUINT8 a_iValue)
{
    m_iUnk8 = a_iValue;
}

void TUnk7F240314_C0::SetFlag(TBOOL a_bValue)
{
    if (a_bValue) {
        m_bUnk9 = 1;
    }
    else {
        m_bUnk9 = 0;
    }
}

TUINT8 TUnk7F240314_C0::GetSpeakerMode()
{
    return m_iUnk8;
}

// fn_7F24091C
// Keeps the larger of the stored value at 0x4 and a_iValue (as shorts);
// values 0xE to 0x11 go through GetLevelOrder first.
void TUnk7F2402AC::ReachLevel(TINT a_iValue)
{
    switch (a_iValue) {
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
        a_iValue = GetLevelOrder(a_iValue);
    }
    TINT16 iValue = a_iValue;
    m_aUnk00[2] = iValue < (TINT16)m_aUnk00[2] ? m_aUnk00[2] : iValue;
}
