// Unit 0x7F039648-0x7F039DC4: ASoundBankLoader.
#include <new>
#include "game/ASoundManager.h"
#include "toshi/TStringManager.h"
#include "game/ASoundBankLoader.h"
#include "game/ASoundBank.h"

ASoundBankLoader *ASoundBankLoader::ms_pSingleton = TNULL;

// ---- ASoundBankLoader: the sound loader ----

extern T2GlobalAllocator g_oGlobalAllocator;

ASoundBankLoader::ASoundBankLoader() : m_oCommonBanks(&g_oGlobalAllocator, 10, 10), m_oLevelBanks(&g_oGlobalAllocator, 10, 10)
{
}

ASoundBankLoader::~ASoundBankLoader()
{
    m_oCommonBanks.Clear();
    m_oLevelBanks.Clear();
}

TINT ASoundBankLoader::UnkStripped()
{
    return m_oCommonBanks.Size();
}

void ASoundBankLoader::LoadCommonBanks(const TCHAR *const *a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TStringPools::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->UpdateSampleFrequencies(pBank);
            AddCommonBank(pBank, 1);
        }
    }
}

void ASoundBankLoader::LoadLevelBanks(const TCHAR *const *a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TStringPools::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->UpdateSampleFrequencies(pBank);
            AddLevelBank(pBank);
        }
    }
}

void ASoundBankLoader::AddCommonBank(void *a_pBank, TINT a_iFlag)
{
    APreloadedSound oEntry(a_pBank, a_iFlag);
    Vector::Iterator itEnd = m_oCommonBanks.End();
    Vector::Iterator it = m_oCommonBanks.Find(oEntry);
    if (itEnd == it)
        m_oCommonBanks.PushBack(oEntry);
}

void ASoundBankLoader::AddLevelBank(void *a_pBank)
{
    APreloadedSound oEntry(a_pBank, 0);
    Vector::Iterator itEnd = m_oLevelBanks.End();
    Vector::Iterator it = m_oLevelBanks.Find(oEntry);
    if (itEnd == it)
        m_oLevelBanks.PushBack(oEntry);
}

void ASoundBankLoader::UnloadCommonBanks(TINT a_iClear)
{
    for (TINT i = 0; i < m_oCommonBanks.Size(); i++) {
        if (m_oCommonBanks.At(i).m_pBank) {
            ((ASoundBank *)m_oCommonBanks.At(i).m_pBank)->UnloadSounds();
            m_oCommonBanks.At(i).m_iFlag = 0;
        }
    }
    if (a_iClear == 1)
        m_oCommonBanks.Clear();
}

void ASoundBankLoader::UnloadLevelBanks(TINT a_iClear)
{
    for (TINT i = 0; i < m_oLevelBanks.Size(); i++) {
        if (m_oLevelBanks.At(i).m_pBank) {
            ((ASoundBank *)m_oLevelBanks.At(i).m_pBank)->UnloadSounds();
            m_oLevelBanks.At(i).m_iFlag = 0;
        }
    }
    if (a_iClear == 1)
        m_oLevelBanks.Clear();
}
