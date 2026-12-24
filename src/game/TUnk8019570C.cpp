// Unit 0x7F039648-0x7F039DC4: TUnk8019570C.
#include <new>
#include "game/ASoundManager.h"
#include "toshi/TStringManager.h"
#include "game/TUnk8019570C.h"
#include "game/ASoundBank.h"

// ---- TUnk8019570C: the sound loader ----

extern T2GlobalAllocator lbl_80197624;

TUnk8019570C::TUnk8019570C() : m_oUnk4(&lbl_80197624, 10, 10), m_oUnk1C(&lbl_80197624, 10, 10)
{
}

TUnk8019570C::~TUnk8019570C()
{
    m_oUnk4.Clear();
    m_oUnk1C.Clear();
}

TINT TUnk8019570C::UnkStripped()
{
    return m_oUnk4.Size();
}

void TUnk8019570C::LoadLevelBanks(const TCHAR **a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TUnk80196050::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->UpdateSampleFrequencies(pBank);
            AddLevelBank(pBank, 1);
        }
    }
}

void TUnk8019570C::LoadCommonBanks(const TCHAR **a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TUnk80196050::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->UpdateSampleFrequencies(pBank);
            AddCommonBank(pBank);
        }
    }
}

void TUnk8019570C::AddLevelBank(void *a_pBank, TINT a_iFlag)
{
    TUnk8019570CEntry oEntry(a_pBank, a_iFlag);
    Vector::Iterator itEnd = m_oUnk4.End();
    Vector::Iterator it = m_oUnk4.Find(oEntry);
    if (itEnd == it)
        m_oUnk4.PushBack(oEntry);
}

void TUnk8019570C::AddCommonBank(void *a_pBank)
{
    TUnk8019570CEntry oEntry(a_pBank, 0);
    Vector::Iterator itEnd = m_oUnk1C.End();
    Vector::Iterator it = m_oUnk1C.Find(oEntry);
    if (itEnd == it)
        m_oUnk1C.PushBack(oEntry);
}

void TUnk8019570C::UnloadLevelBanks(TINT a_iClear)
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

void TUnk8019570C::UnloadCommonBanks(TINT a_iClear)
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
