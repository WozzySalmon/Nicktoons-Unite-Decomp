// Unit 0x7F042AD0-0x7F044684: ASoundBank (include/game/ASoundBank.h), the
// sound bank loader: a "Bank_<name>.trb" file lists a bank's sounds.
#include <new>
#include "game/ASoundBank.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TTRB.h"
#include "game/ASoundManager.h"

extern const TCHAR *g_szSoundPath __asm__("g_szSoundPath");
// The memory pools' allocators (game/AMemoryPools.cpp); the banks use the
// sound pool's.
extern AMemoryPoolAllocator g_aPoolAllocators[3] __asm__("g_aPoolAllocators");
extern TMemory::MemBlock *g_apPoolBlocks[3] __asm__("g_apPoolBlocks");
extern T2GlobalAllocator g_oGlobalAllocator;

ASoundBank::ASoundBank(const TPString8 &a_rName, const TPString8 &a_rPath, TINT a_iStream)
    : m_strName(a_rName), m_iStream(a_iStream), m_pEntries(TNULL), m_iFSB(0), m_oNames(&g_aPoolAllocators[1])
{
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    TString8 strPath(g_szSoundPath, TNULL);
    strPath.Concat(*(const TString8 *)a_rPath);
    m_strPath = TPString8::Create(pPool, strPath);
    ms_oBanks.Insert(a_rName, this);
}

ASoundBank::~ASoundBank()
{
    BankMap::Iterator it = ms_oBanks.Find(m_strName);
    ms_oBanks.Remove(it);
    if (m_pEntries)
        delete[] m_pEntries;
    m_oNames.Clear();
}

TString8 ASoundBank::ms_strExtension;
ASoundBank::BankMap ASoundBank::ms_oBanks(&g_aPoolAllocators[1]);

ASoundBank *ASoundBank::LoadBank(const TString8 &a_rName, TINT a_iUnk)
{
    ASoundBank *pBank = TNULL;
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    TString8 strPath(g_szSoundPath, TNULL);
    strPath.Concat("Bank_");
    strPath.Concat(a_rName);
    strPath.Concat(".trb");
    TTRB oTRB;
    if (oTRB.Load(strPath, 0))
        return TNULL;

    TPString8 strBank = TPString8::Create(pPool, "Bank");
    TPString8 strVersion = TPString8::Create(pPool, "version");
    TPString8 strName = TPString8::Create(pPool, "name");
    TPString8 strLibrary = TPString8::Create(pPool, "library");
    TPString8 strType = TPString8::Create(pPool, "type");
    TPString8 strPathName = TPString8::Create(pPool, "path");
    TPString8 strExtension = TPString8::Create(pPool, "extension");
    PProperties oProperties;
    if (PProperties::LoadFromSymbol(oTRB.GetSymbolAddress("Main"), oProperties)) {
        PProperty *pProperty = oProperties.m_llProperties.Begin();
        PProperties *pBankProperties = pProperty->m_oValue.GetProperties();
        TPString8 oName = pProperty->m_oName.m_strSubName;
        const TString8 &rName = oName.GetString8();
        rName.Compare((const TCHAR *)a_rName);
        Find(oName);

        const PPropertyValue *pValue = pBankProperties->GetProperty(strVersion);
        if (pValue)
            pValue->GetInteger();
        TPString8 oLibrary;
        pValue = pBankProperties->GetProperty(strLibrary);
        if (pValue)
            oLibrary = pValue->GetTPString8();
        TPString8 oType;
        pValue = pBankProperties->GetProperty(strType);
        if (pValue)
            oType = pValue->GetTPString8();
        TPString8 oPath;
        pValue = pBankProperties->GetProperty(strPathName);
        if (pValue)
            oPath = pValue->GetTPString8();
        TPString8 oExtension;
        pValue = pBankProperties->GetProperty(strExtension);
        if (pValue)
            oExtension = pValue->GetTPString8();

        pBank = Create(oName, oLibrary, oType, oPath);
        pBank->m_strExtension = oExtension;
        pBank->ReadEntries(pBankProperties, a_iUnk);
    }
    return pBank;
}

void ASoundBank::Destroy(ASoundBank *a_pBank)
{
    a_pBank->UnloadSounds();
    delete a_pBank;
}

void ASoundBank::DestroyAll()
{
    BankMap::Iterator it = ms_oBanks.Begin();
    while (it != ms_oBanks.End()) {
        Destroy(it->m_Second);
        ++it;
    }
}

ASoundBank *ASoundBank::Find(const TPString8 &a_rName)
{
    ASoundBank *pBank = TNULL;
    BankMap::Iterator it = ms_oBanks.Find(a_rName);
    if (it != ms_oBanks.End())
        pBank = it->m_Second;
    return pBank;
}

TINT ASoundBank::FindIndex(const TPString8 &a_rName)
{
    TINT iIndex = -1;
    NameMap::Iterator it = m_oNames.Find(a_rName);
    if (it != m_oNames.End())
        iIndex = it->m_Second;
    return iIndex;
}

TINT ASoundBank::GetRawHandle(TINT a_iIndex) { return m_pEntries[a_iIndex].m_iHandle; }

TINT ASoundBank::LoadHandle(TINT a_iIndex, TINT a_iUnk)
{
    if (m_pEntries[a_iIndex].m_iHandle == 0)
        m_pEntries[a_iIndex].m_iHandle = GetHandle(a_iIndex, a_iUnk);
    return m_pEntries[a_iIndex].m_iHandle;
}

TINT ASoundBank::GetIndex(TINT a_iIndex) { return m_pEntries[a_iIndex].m_iIndex; }
TPString8 *ASoundBank::GetName(TINT a_iIndex) { return &m_pEntries[a_iIndex].m_strName; }
TINT ASoundBank::GetFrequency(TINT a_iIndex) { return m_pEntries[a_iIndex].m_iFrequency; }
TFLOAT ASoundBank::GetLength(TINT a_iIndex) { return m_pEntries[a_iIndex].m_fLength; }
TINT ASoundBank::GetHandle(TINT a_iIndex, TINT a_iUnk) { return m_pEntries[a_iIndex].m_iHandle; }

void ASoundBank::SetMemory(TINT a_iIndex)
{
    m_pEntries[a_iIndex].m_uiFlags &= ~2;
    m_pEntries[a_iIndex].m_uiFlags |= 1;
}

void ASoundBank::SetStream(TINT a_iIndex)
{
    m_pEntries[a_iIndex].m_uiFlags &= ~1;
    m_pEntries[a_iIndex].m_uiFlags |= 2;
}

ASoundBankEntry &ASoundBank::GetEntry(TINT a_iIndex)
{
    return m_pEntries[a_iIndex];
}

// An unread "" of a function the linker removed (see the .rodata pool).
static TSTRIPPED const TCHAR *ASoundBank_StrippedString() { return ""; }

ASoundBank *ASoundBank::Create(const TPString8 &a_rName, const TPString8 &a_rLibrary, const TPString8 &a_rType, const TPString8 &a_rPath)
{
    ASoundBank *pBank = TNULL;
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    TPString8 strFMOD = TPString8::Create(pPool, "FMOD");
    TPString8 strDir = TPString8::Create(pPool, "Dir");
    TPString8 strFile = TPString8::Create(pPool, "File");
    TPString8 strStream = TPString8::Create(pPool, "Stream");
    if (a_rLibrary == strFMOD) {
        if (a_rType == strDir)
            pBank = new ASoundBankDir(a_rName, a_rPath);
        else if (a_rType == strFile)
            pBank = new ASoundBankFile(a_rName, a_rPath);
        else if (a_rType == strStream)
            pBank = new ASoundBankStream(a_rName, a_rPath);
    }
    return pBank;
}

void ASoundBank::ReadEntries(PProperties *a_pProperties, TINT a_iUnk)
{
    TINT iCount = 0;
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    TPString8 strWave = TPString8::Create(pPool, "Wave");
    TPString8 strFlags = TPString8::Create(pPool, "flags");
    TPString8 strFrequency = TPString8::Create(pPool, "frequency");
    TPString8 strLength = TPString8::Create(pPool, "length");
    TQList<PProperty>::Iterator itProperty = a_pProperties->m_llProperties.Begin();
    EntryVector aEntries(&g_oGlobalAllocator, 0x80, 0x80);

    const PProperty *pProperty;
    while ((pProperty = a_pProperties->FindProperty(strWave, itProperty)) != TNULL) {
        PProperties *pWave = pProperty->m_oValue.GetProperties();
        ASoundBankEntry oEntry;
        oEntry.m_strName = pProperty->m_oName.m_strSubName;
        FindIndex(oEntry.m_strName);

        const PPropertyValue *pValue = pWave->GetProperty(strFlags);
        if (pValue) {
            if (((const TString8 *)oEntry.m_strName)->Mid(0, 6).CompareNoCase("phr_ss") == 0)
                oEntry.m_uiFlags = 1;
            else if (a_iUnk == 0)
                oEntry.m_uiFlags = pValue->GetInteger();
            else
                oEntry.m_uiFlags = a_iUnk;
        }
        pValue = pWave->GetProperty(strFrequency);
        if (pValue) {
            if (m_iStream == 1)
                oEntry.m_iFrequency = pValue->GetInteger();
            else
                oEntry.m_iFrequency = ASoundManager::ms_pSingleton->m_iGlobalFrequency;
        }
        pValue = pWave->GetProperty(strLength);
        if (pValue)
            oEntry.m_fLength = pValue->GetFloat();
        aEntries.Append(oEntry);
        iCount++;
    }

    m_pEntries = new (g_apPoolBlocks[1]) ASoundBankEntry[iCount];
    for (TINT i = 0; i < iCount; i++) {
        m_pEntries[i] = aEntries.Data()[i];
        m_oNames.Insert(m_pEntries[i].m_strName, i);
    }
    aEntries.Clear();
}
