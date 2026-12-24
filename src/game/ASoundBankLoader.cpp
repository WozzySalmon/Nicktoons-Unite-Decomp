// Unit 0x7F039648-0x7F039DC4: ASoundBankLoader.
#include <new>
#include "game/ASoundManager.h"
#include "toshi/TStringManager.h"
#include "game/ASoundBankLoader.h"
#include "game/ASoundBank.h"

// ---- ASoundBankLoader: the sound loader ----

extern T2GlobalAllocator g_oGlobalAllocator;

ASoundBankLoader::ASoundBankLoader() : m_oUnk4(&g_oGlobalAllocator, 10, 10), m_oUnk1C(&g_oGlobalAllocator, 10, 10)
{
}

ASoundBankLoader::~ASoundBankLoader()
{
    m_oUnk4.Clear();
    m_oUnk1C.Clear();
}

TINT ASoundBankLoader::UnkStripped()
{
    return m_oUnk4.Size();
}

void ASoundBankLoader::LoadLevelBanks(const TCHAR **a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TStringPools::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->UpdateSampleFrequencies(pBank);
            AddLevelBank(pBank, 1);
        }
    }
}

void ASoundBankLoader::LoadCommonBanks(const TCHAR **a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TStringPools::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->UpdateSampleFrequencies(pBank);
            AddCommonBank(pBank);
        }
    }
}

void ASoundBankLoader::AddLevelBank(void *a_pBank, TINT a_iFlag)
{
    APreloadedSound oEntry(a_pBank, a_iFlag);
    Vector::Iterator itEnd = m_oUnk4.End();
    Vector::Iterator it = m_oUnk4.Find(oEntry);
    if (itEnd == it)
        m_oUnk4.PushBack(oEntry);
}

void ASoundBankLoader::AddCommonBank(void *a_pBank)
{
    APreloadedSound oEntry(a_pBank, 0);
    Vector::Iterator itEnd = m_oUnk1C.End();
    Vector::Iterator it = m_oUnk1C.Find(oEntry);
    if (itEnd == it)
        m_oUnk1C.PushBack(oEntry);
}

void ASoundBankLoader::UnloadLevelBanks(TINT a_iClear)
{
    for (TINT i = 0; i < m_oUnk4.Size(); i++) {
        if (m_oUnk4.At(i).m_pBank) {
            ((ASoundBank *)m_oUnk4.At(i).m_pBank)->UnloadSounds();
            m_oUnk4.At(i).m_iFlag = 0;
        }
    }
    if (a_iClear == 1)
        m_oUnk4.Clear();
}

void ASoundBankLoader::UnloadCommonBanks(TINT a_iClear)
{
    for (TINT i = 0; i < m_oUnk1C.Size(); i++) {
        if (m_oUnk1C.At(i).m_pBank) {
            ((ASoundBank *)m_oUnk1C.At(i).m_pBank)->UnloadSounds();
            m_oUnk1C.At(i).m_iFlag = 0;
        }
    }
    if (a_iClear == 1)
        m_oUnk1C.Clear();
}
