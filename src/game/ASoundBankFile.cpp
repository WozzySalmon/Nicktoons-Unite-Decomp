// Unit 0x7F044684-0x7F045B60: the subclasses of ASoundBank
// (include/game/ASoundBank.h) that open a bank's sounds through FMOD: a
// stream file ("Music"), a sound bank file or a directory of files.
#include <new>
#include "game/ASoundBank.h"
#include "game/TLoadingCallback.h"
#include "game/TResetMonitor.h"
#include "toshi/TStringManager.h"
#include "toshi/TFile.h"
#include "toshi/TThread.h"

// FMOD, which this unit calls (their names are unknown).
extern "C" {
TINT fn_7F2D6324(const TCHAR *, TUINT, TUINT, TUINT, TINT, TINT);
TINT fn_7F2D6C28(TINT);
void fn_7F2D6398(TINT);
TINT fn_7F2D6850(TINT);
TINT fn_7F2D68BC(TINT, TINT);
const TCHAR *fn_7F2DC66C(TINT);
// Reads a sample's defaults through four int pointers and returns FMOD 3's
// signed char result (FSOUND_Sample_GetDefaults has this signature).
signed char fn_7F2DC640(TINT, TINT *, TINT *, TINT *, TINT *);
void fn_7F2DC528(TINT, TINT, TINT, TINT, TINT);
TINT fn_7F2DF59C(const TCHAR *, TUINT, TUINT, TUINT);
TINT fn_7F2E0AE0(TINT);
void fn_7F2DFDB4(TINT);
void fn_7F2DF70C(TINT);
TINT fn_7F2DB614(TINT, const TCHAR *, TUINT, TUINT, TUINT);
void fn_7F2DAD54(TINT);
}

// A native file's place with its numbers cleared by its constructor.
struct ASoundFileInfo : public TNativeFileInfo {
    ASoundFileInfo()
    {
        Offset = 0;
        Length = 0;
    }
};

// The file system's virtual functions, as this unit calls them: the flags
// are a whole word (TFileSystem's declaration has a byte). The vtable
// pointer is at 0x20, as in TFileSystem.
class ASoundFileSystem {
public:
    TUINT8 m_aUnk0[0x20];
    virtual void Unk0() = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
    virtual void Unk3() = 0;
    virtual TString8 MakeInternalPath(const TString8 &a_rcPath) = 0;
    virtual TBOOL GetFirstFile(const TString8 &a_rcPath, TString8 &a_rOutFileName, TUINT32 a_uiFlags) = 0;
    virtual TBOOL GetNextFile(TString8 &a_rOutFileName, TUINT32 a_uiFlags) = 0;
    virtual void Unk7() = 0;
    virtual TBOOL ToNative(const TString8 &a_rcPath, TNativeFileInfo &a_rOutInfo) = 0;
};

extern ASoundFileSystem *g_pSoundFileSystem __asm__("g_pSoundFileSystem");
extern TINT g_iNoSample __asm__("g_iNoSample");

// Gives the other threads and the loading screen their turn while FMOD works.
#define SOUNDBANK_WAIT() \
    do { \
        TLoadingCallback::ms_pInstance->RunCallback(); \
        TResetMonitor::ms_pSingleton->CheckReset(1); \
        TThread::Sleep(5); \
    } while (0)

ASoundBankFile::ASoundBankFile(const TPString8 &a_rName, const TPString8 &a_rPath)
    : ASoundBank(a_rName, a_rPath, 0)
{
}

ASoundBankFile::~ASoundBankFile()
{
}

TINT ASoundBankFile::LoadSounds()
{
    TINT iResult = 0;
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    TFileManager *pFileManager = TFileManager::ms_pSingleton;
    TString8 strFile(*(const TString8 *)m_strPath, TNULL);
    strFile.Concat(".");
    strFile.Concat("fsb");
    if (strFile.Find("Music", 0) <= 0) {
        TINT iSound = strFile.Find("Sound", 0);
        TString8 strHead = strFile.Left(iSound);
        TINT iTail = strFile.Length() - iSound - 6;
        TString8 strTail = strFile.Right(iTail);
        strHead.Concat("Sound/Memory/");
        strHead.Concat(strTail);
        strFile = strHead;
    }
    ASoundFileInfo oInfo;
    pFileManager->GetFileInfo(strFile, oInfo);
    TINT iFSB = fn_7F2D6324(oInfo.InternalPath.m_pBuffer, oInfo.Offset, oInfo.Length, 0x1000000, 0, 0);
    while (fn_7F2D6C28(iFSB) == -2)
        SOUNDBANK_WAIT();
    if (iFSB == 0) {
        TString8 strAlt(*(const TString8 *)m_strPath, TNULL);
        TINT iPos;
        if ((iPos = strAlt.Find("11", 0)) > 0 || (iPos = strAlt.Find("22", 0)) > 0 || (iPos = strAlt.Find("44", 0)) > 0) {
            TString8 strHead = strAlt.Left(iPos);
            TINT iTail = strAlt.Length() - iPos - 3;
            TString8 strTail = strAlt.Right(iTail);
            strHead.Concat("Memory/");
            strHead.Concat(strTail);
            strAlt = strHead;
            strAlt.Concat(".");
            strAlt.Concat("fsb");
            ASoundFileInfo oAltInfo;
            pFileManager->GetFileInfo(strAlt, oAltInfo);
            iFSB = fn_7F2D6324(oAltInfo.InternalPath.m_pBuffer, oAltInfo.Offset, oAltInfo.Length, 0x1000000, 0, 0);
            while (fn_7F2D6C28(iFSB) == -2)
                SOUNDBANK_WAIT();
        }
    }
    if (iFSB != 0) {
        m_iFSB = iFSB;
        TINT iCount = fn_7F2D6850(iFSB);
        for (TINT i = 0; i < iCount; i++) {
            TINT iSample = fn_7F2D68BC(iFSB, i);
            TString8 strName(fn_7F2DC66C(iSample), TNULL);
            strName = strName.Mid(0, strName.Length() - 4);
            strName.MakeUpper();
            TINT iIndex = FindIndex(TPString8::Create(pPool, strName));
            if (iIndex != -1) {
                ASoundBankEntry &rEntry = GetEntry(iIndex);
                rEntry.m_iHandle = iSample;
                rEntry.m_iIndex = i;
                rEntry.m_uiFlags |= 0xC;
                TINT iFrequency, iVolume, iPan, iPriority;
                fn_7F2DC640(iSample, &iFrequency, &iVolume, &iPan, &iPriority);
                rEntry.m_iFrequency = iFrequency;
                fn_7F2DC528(iSample, iFrequency, iVolume, iPan, iPriority > 0x80 ? 0x80 : iPriority);
            }
        }
    } else {
        iResult = -1;
    }
    return iResult;
}

TINT ASoundBankFile::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntry(i);
        rEntry.m_iHandle = 0;
        rEntry.m_iIndex = -1;
        rEntry.m_uiFlags &= ~0xC;
    }
    TINT iFSB = m_iFSB;
    if (fn_7F2D6C28(iFSB) == -2) {
        while (fn_7F2D6C28(iFSB) == -2)
            SOUNDBANK_WAIT();
    }
    fn_7F2D6398(iFSB);
    m_iFSB = 0;
    return 0;
}

ASoundBankStream::ASoundBankStream(const TPString8 &a_rName, const TPString8 &a_rPath)
    : ASoundBank(a_rName, a_rPath, 1)
{
}

ASoundBankStream::~ASoundBankStream()
{
}

TINT ASoundBankStream::LoadSounds()
{
    TINT iResult = 0;
    TFileManager *pFileManager = TFileManager::ms_pSingleton;
    TString8 strFile(*(const TString8 *)m_strPath, TNULL);
    strFile.Concat(".");
    strFile.Concat("fsb");
    ASoundFileInfo oInfo;
    pFileManager->GetFileInfo(strFile, oInfo);
    TUINT uiMode = (GetEntry(0).m_uiFlags & 2) ? 0x1001130 : 0x1080130;
    TINT iFSB = fn_7F2DF59C(oInfo.InternalPath.m_pBuffer, uiMode, oInfo.Offset, oInfo.Length);
    if (iFSB) {
        m_iFSB = iFSB;
        for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
            ASoundBankEntry &rEntry = GetEntry(i);
            rEntry.m_iIndex = i;
            rEntry.m_uiFlags |= 0xC;
            rEntry.m_iHandle = iFSB;
        }
    } else {
        iResult = -1;
    }
    return iResult;
}

TINT ASoundBankStream::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntry(i);
        rEntry.m_iHandle = 0;
        rEntry.m_iIndex = -1;
        rEntry.m_uiFlags &= ~0xC;
    }
    TINT iFSB = m_iFSB;
    if (iFSB) {
        if (fn_7F2E0AE0(iFSB) == -2) {
            while (fn_7F2E0AE0(iFSB) == -2)
                SOUNDBANK_WAIT();
        }
        fn_7F2DFDB4(iFSB);
        fn_7F2DF70C(iFSB);
        m_iFSB = 0;
    }
    return 0;
}

ASoundBankSamples::~ASoundBankSamples()
{
}

TINT ASoundBankSamples::LoadSounds()
{
    TString8 strExtension;
    if (((const TString8 *)m_strExtension)->Length() == 0)
        strExtension = ms_strExtension.m_pBuffer;
    else
        strExtension = *(const TString8 *)m_strExtension;
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    ASoundFileSystem *pFileSystem = g_pSoundFileSystem;
    TString8 strDirectory(*(const TString8 *)m_strPath, TNULL);
    {
        TString8 strInternal = pFileSystem->MakeInternalPath(strDirectory);
        strDirectory = strInternal;
    }
    TString8 strFile;
    if (pFileSystem->GetFirstFile(strDirectory, strFile, 0xFFFFFFF) == 1) {
        do {
            TINT iLength = strFile.Length();
            TString8 strSuffix = strFile.Mid(iLength - 3, iLength - 1);
            if (strSuffix == strExtension) {
                TString8 strUpper = strFile.Mid(0, strFile.Length() - 4).MakeUpper();
                TPString8 strKey = TPString8::Create(pPool, strUpper);
                TINT iIndex = FindIndex(strKey);
                if (iIndex != -1) {
                    ASoundBankEntry &rEntry = GetEntry(iIndex);
                    rEntry.m_iIndex = 0;
                    rEntry.m_uiFlags |= 4;
                }
            }
        } while (pFileSystem->GetNextFile(strFile, 0xFFFFFFF) == 1);
    }
    return 0;
}

TINT ASoundBankSamples::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntry(i);
        TUINT32 uiFlags = rEntry.m_uiFlags;
        rEntry.m_uiFlags = uiFlags & ~4;
        if (uiFlags & 8) {
            TINT iHandle = rEntry.m_iHandle;
            if (iHandle) {
                if (fn_7F2E0AE0(iHandle) == -2) {
                    while (fn_7F2E0AE0(iHandle) == -2)
                        SOUNDBANK_WAIT();
                }
                fn_7F2DFDB4(iHandle);
                fn_7F2DF70C(iHandle);
                rEntry.m_iHandle = 0;
            }
            rEntry.m_uiFlags &= ~8;
        }
    }
    return 0;
}

TINT ASoundBankSamples::GetHandle(TINT a_iIndex, TINT a_iUnk)
{
    ASoundBankEntry &rEntry = GetEntry(a_iIndex);
    TFileManager *pFileManager = TFileManager::ms_pSingleton;
    TString8 strExtension;
    if (((const TString8 *)m_strExtension)->Length() == 0)
        strExtension = ms_strExtension.m_pBuffer;
    else
        strExtension = *(const TString8 *)m_strExtension;
    TString8 strPath(*(const TString8 *)m_strPath, TNULL);
    if (strPath[strPath.Length() - 1] != 0x5C && strPath[strPath.Length() - 1] != 0x2F)
        strPath.Concat("/");
    strPath.Concat(*(const TString8 *)rEntry.m_strName);
    strPath.Concat(".");
    strPath.Concat(strExtension);
    ASoundFileInfo oInfo;
    pFileManager->GetFileInfo(strPath, oInfo);
    TUINT uiMode = (a_iUnk == 0) ? 0x1000000 : 0;
    if (rEntry.m_uiFlags & 2)
        uiMode |= 0x1130;
    else
        uiMode |= 0x80130;
    TINT iHandle = fn_7F2DF59C(oInfo.InternalPath.m_pBuffer, uiMode | 0x1000000, oInfo.Offset, oInfo.Length);
    if (!(uiMode & 0x1000000)) {
        while (fn_7F2E0AE0(iHandle) == -2)
            SOUNDBANK_WAIT();
    }
    if (g_iNoSample != iHandle)
        rEntry.m_uiFlags |= 8;
    return iHandle;
}

void ASoundBankSamples::Release(TINT a_iIndex)
{
    ASoundBankEntry &rEntry = GetEntry(a_iIndex);
    TINT iHandle = rEntry.m_iHandle;
    if (iHandle) {
        if (fn_7F2E0AE0(iHandle) == -2) {
            while (fn_7F2E0AE0(iHandle) == -2)
                SOUNDBANK_WAIT();
        }
        fn_7F2DFDB4(iHandle);
        fn_7F2DF70C(iHandle);
        rEntry.m_iHandle = 0;
        rEntry.m_uiFlags &= ~8;
    }
}

ASoundBankDir::ASoundBankDir(const TPString8 &a_rName, const TPString8 &a_rPath)
    : ASoundBank(a_rName, a_rPath, 0)
{
}

ASoundBankDir::~ASoundBankDir()
{
}

TINT ASoundBankDir::LoadSounds()
{
    TINT iResult = 0;
    TString8 strExtension;
    if (((const TString8 *)m_strExtension)->Length() == 0)
        strExtension = ms_strExtension.m_pBuffer;
    else
        strExtension = *(const TString8 *)m_strExtension;
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    ASoundFileSystem *pFileSystem = g_pSoundFileSystem;
    TString8 strDirectory(*(const TString8 *)m_strPath, TNULL);
    TINT iCount = 0;
    {
        TString8 strInternal = pFileSystem->MakeInternalPath(strDirectory);
        strDirectory = strInternal;
    }
    TString8 strFile;
    if (pFileSystem->GetFirstFile(strDirectory, strFile, 0xFFFFFFF) == 1) {
        do {
            TINT iLength = strFile.Length();
            TString8 strSuffix = strFile.Mid(iLength - 3, iLength - 1);
            if (strSuffix == strExtension) {
                TString8 strUpper = strFile.Mid(0, strFile.Length() - 4).MakeUpper();
                TPString8 strKey = TPString8::Create(pPool, strUpper);
                TINT iIndex = FindIndex(strKey);
                if (iIndex != -1) {
                    ASoundBankEntry &rEntry = GetEntry(iIndex);
                    TString8 strPath(*(const TString8 *)m_strPath, TNULL);
                    if (strPath[strPath.Length() - 1] != 0x5C && strPath[strPath.Length() - 1] != 0x2F)
                        strPath.Concat("/");
                    strPath.Concat(*(const TString8 *)rEntry.m_strName);
                    strPath.Concat(".");
                    strPath.Concat(strExtension);
                    ASoundFileInfo oInfo;
                    pFileSystem->ToNative(strPath, oInfo);
                    TUINT uiMode = 0;
                    if (rEntry.m_uiFlags & 2)
                        uiMode |= 0x1130;
                    else
                        uiMode |= 0x80130;
                    TINT iHandle = fn_7F2DB614(-1, oInfo.InternalPath.m_pBuffer, uiMode, oInfo.Offset, oInfo.Length);
                    rEntry.m_iHandle = iHandle;
                    rEntry.m_iIndex = iCount;
                    if (g_iNoSample != iHandle) {
                        rEntry.m_uiFlags |= 0xC;
                        TINT iFrequency, iVolume, iPan, iPriority;
                        fn_7F2DC640(iHandle, &iFrequency, &iVolume, &iPan, &iPriority);
                        iCount++;
                        rEntry.m_iFrequency = iFrequency;
                        fn_7F2DC528(iHandle, iFrequency, iVolume, iPan, 0xFF);
                    }
                }
            }
        } while (pFileSystem->GetNextFile(strFile, 0xFFFFFFF) == 1);
    }
    if (iCount == 0)
        iResult = -1;
    return iResult;
}

TINT ASoundBankDir::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntry(i);
        TUINT32 uiFlags = rEntry.m_uiFlags;
        rEntry.m_uiFlags = uiFlags & ~4;
        if (uiFlags & 8) {
            fn_7F2DAD54(rEntry.m_iHandle);
            rEntry.m_iHandle = 0;
            rEntry.m_uiFlags &= ~8;
        }
    }
    return 0;
}
