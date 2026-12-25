// Unit 0x7F240314-0x7F240980: ASaveFile.
#include <new>
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TMemory.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/ALoadingScreenState.h"

// --- ASaveFile / AGameProgress ---

// A stripped function's zero word comes before the constructor's "NT".
static TSTRIPPED TFLOAT ASaveFile_StrippedZero() { return 0.0f; }

ASaveFile::ASaveFile(TUINT a_uiAlignment, TUINT a_uiSize, TUINT a_uiDataOffset, TUINT a_uiHeaderSize)
{
    TUINT uiHeader = a_uiHeaderSize + 0xD0;
    TUINT uiSize = a_uiDataOffset + uiHeader;
    TUINT uiAllocSize = ((uiSize + a_uiAlignment) - 1) & ~(a_uiAlignment - 1);
    m_uiSize = uiSize;
    m_uiAllocSize = uiAllocSize;
    m_pData = (TUINT8 *)TMemalign(a_uiSize, uiAllocSize);
    TUtil::MemSet(m_pData, 0, m_uiAllocSize);
    m_pSaveData = (ASaveFileData *)(m_pData + a_uiDataOffset);
    TUtil::MemCopy(m_pSaveData, "NT", 2);
    m_pSaveData->m_uiSize = 0xD0;
    InitData();
}

ASaveFile::~ASaveFile()
{
    TFree(m_pData);
}

void ASaveFileData::Init()
{
    m_oSettings.SetDefaults();
}

void ASaveFile::InitData()
{
    ((ASaveFileData *)m_pSaveData)->Init();
}

void ASaveFile::InitHeader()
{
    TUtil::MemSet(m_pSaveData, 0, 0xC);
    TUtil::MemCopy(m_pSaveData, "NT", 2);
    m_pSaveData->m_uiSize = 0xD0;
    m_pSaveData->m_uiChecksum = 0;
}

void ASaveFile::UpdateChecksum()
{
    m_pSaveData->m_uiChecksum = CalculateChecksum();
}

TBOOL ASaveFile::IsValid()
{
    if (TStringManager::String8CompareNoCase((TCHAR *)m_pSaveData, "NT", 2) != 0) {
        return TFALSE;
    }
    if (m_pSaveData->m_uiSize != 0xD0) {
        return TFALSE;
    }
    if (m_pSaveData->m_uiChecksum != CalculateChecksum()) {
        return TFALSE;
    }
    if (!m_pSaveData->m_oSettings.IsValid()) {
        return TFALSE;
    }
    return TTRUE;
}

TUINT32 ASaveFile::CalculateChecksum()
{
    TUINT32 uiOld = m_pSaveData->m_uiChecksum;
    m_pSaveData->m_uiChecksum = 0;
    TUINT32 uiCrc = TUtil::CRC32(m_pData, m_uiSize);
    m_pSaveData->m_uiChecksum = uiOld;
    return uiCrc;
}

void ASaveFile::CopyFrom(ASaveFile *a_pOther)
{
    TUtil::MemCopy(m_pData, a_pOther->m_pData, m_uiSize);
}

TINT Unk8001A008() __asm__("fn_8001A008");

void AGameSettings::SetDefaults()
{
    m_fSoundVolume = 1.0f;
    m_fMusicVolume = 0.5f;
    if (Unk8001A008() == 0)
        m_iSpeakerMode = 2;
    else
        m_iSpeakerMode = 4;
    m_bVibration = 0;
}

void ApplyVolumes(AGameSettings *a_pThis)
{
    if (ASoundManager::IsSingletonCreated()) {
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame", TNULL), a_pThis->m_fSoundVolume, 0.0f);
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "GUI", TNULL), a_pThis->m_fSoundVolume, 0.0f);
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "VO", TNULL), a_pThis->m_fSoundVolume, 0.0f);
        ASoundManager::GetSingleton()->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "Music", TNULL), a_pThis->m_fMusicVolume, 0.0f);
        if (Unk8001A008() == 0)
            a_pThis->m_iSpeakerMode = 2;
        else
            a_pThis->m_iSpeakerMode = 4;
        ASoundManager::GetSingleton()->SetSpeakerMode(a_pThis->GetSpeakerMode());
    }
    if (AVibratorManager::ms_pSingleton)
        AVibratorManager::ms_pSingleton->SetEnabled(a_pThis->m_bVibration == TTRUE);
}

TBOOL AGameSettings::IsValid()
{
    if (m_fSoundVolume < 0.0f || m_fSoundVolume > 1.0f) {
        return TFALSE;
    }
    if (m_fMusicVolume < 0.0f || m_fMusicVolume > 1.0f) {
        return TFALSE;
    }
    if (m_iSpeakerMode != 2 && m_iSpeakerMode != 4) {
        return TFALSE;
    }
    return m_bVibration <= 1;
}

void AGameSettings::SetSoundVolume(TFLOAT a_fValue)
{
    m_fSoundVolume = a_fValue;
}

void AGameSettings::SetMusicVolume(TFLOAT a_fValue)
{
    m_fMusicVolume = a_fValue;
}

void AGameSettings::SetSpeakerMode(TUINT8 a_iValue)
{
    m_iSpeakerMode = a_iValue;
}

void AGameSettings::SetFlag(TBOOL a_bValue)
{
    if (a_bValue) {
        m_bVibration = 1;
    }
    else {
        m_bVibration = 0;
    }
}

TUINT8 AGameSettings::GetSpeakerMode()
{
    return m_iSpeakerMode;
}

// fn_7F24091C
// Keeps the larger of the stored value at 0x4 and a_iValue (as shorts);
// values 0xE to 0x11 go through GetLevelOrder first.
void AGameProgress::ReachLevel(TINT a_iValue)
{
    switch (a_iValue) {
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
        a_iValue = GetLevelOrder(a_iValue);
    }
    TINT16 iValue = a_iValue;
    m_aProgress[2] = iValue < (TINT16)m_aProgress[2] ? m_aProgress[2] : iValue;
}
