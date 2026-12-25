// Unit 0x7F2AF938-0x7F2B0324 (was toshi/TNativeFile_GC.cpp): the GameCube's
// TNativeFileSystem and TNativeFile (include/toshi/TNativeFile.h), which
// read the game's files from the disc. The file name is ours.

#include <new>
#include "toshi/TNativeFile.h"
#include "toshi/TMemory.h"
#include "toshi/TThread.h"
#include "toshi/TMath.h"
#include "game/TLoadingCallback.h"
#include "game/TResetMonitor.h"
#include <string.h>

TINT Unk80007FF0(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...) __asm__("fn_80007FF0");      // sprintf
TINT Unk800091F8(TCHAR *a_szBuffer, const TCHAR *a_szFormat, va_list a_vArgs) __asm__("fn_800091F8"); // vsprintf
TINT Unk80009254(TWCHAR *a_wszBuffer, const TWCHAR *a_wszFormat, va_list a_vArgs) __asm__("fn_80009254");
extern "C" OSThread *fn_8001A75C(); // OSGetCurrentThread

// Reads of one character, and the end of a read that isn't a whole number
// of 32-byte blocks, go through this buffer (the drive writes 32-byte
// blocks).
static TUINT8 s_aBuffer[32] __attribute__((aligned(32)));

// Turns a path into the disc's form: an optional "dvd:" device is dropped
// (another device fails), then "/" and the path with '/' separators.
TBOOL MakeDVDPath(TCHAR *a_szOut, const TCHAR *a_szPath)
{
    const TCHAR *pColon = strchr(a_szPath, ':');
    if (pColon) {
        if (strncmp(a_szPath, "dvd", pColon - a_szPath + 1) != 0) {
            strcpy(a_szOut, "");
            return TFALSE;
        }
        a_szPath = pColon + 1;
    }

    if (*a_szPath == '/' || *a_szPath == '\\')
        a_szPath++;

    Unk80007FF0(a_szOut, "/%s", a_szPath);

    for (TCHAR *p = a_szOut; *p != '\0'; p++) {
        if (*p == '\\')
            *p = '/';
    }

    return TTRUE;
}

TNativeFileSystem::TNativeFileSystem(const TCHAR *a_szName) : TFileSystem(a_szName)
{
    m_uiFlags = 0;
    TFileManager::GetSingleton()->MountFileSystem(this);
}

TNativeFileSystem::~TNativeFileSystem()
{
    TFileManager::GetSingleton()->UnmountFileSystem(this);
}

TFile *TNativeFileSystem::CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode)
{
    TNativeFile *pFile = new TNativeFile(this);
    if (pFile == TNULL)
        return TNULL;

    if (!pFile->Open(a_rcFileName, a_eFileMode)) {
        delete pFile;
        return TNULL;
    }

    return pFile;
}

void TNativeFileSystem::DestroyFile(TFile *a_pFile)
{
    if (a_pFile) {
        static_cast<TNativeFile *>(a_pFile)->Close();
        delete a_pFile;
    }
}

void TNativeFileSystem::SetPrefix(const TString8 &a_rcPrefix)
{
    if (a_rcPrefix.Compare("cdrom0:", 7) == 0)
        m_uiFlags |= FLAGS_CDROM;
    else
        m_uiFlags &= ~FLAGS_CDROM;

    TFileSystem::SetPrefix(a_rcPrefix);
}

TINT TNativeFile::ReadCallback(void *a_pBuffer, TINT a_iSize, void *a_pFile)
{
    return static_cast<TNativeFile *>(a_pFile)->ReadFile(a_pBuffer, a_iSize);
}

void TNativeFile::SeekCallback(TINT a_iOrigin, TINT a_iOffset, void *a_pFile)
{
    TNativeFile *pFile = static_cast<TNativeFile *>(a_pFile);

    switch (a_iOrigin) {
    case TSEEK_SET:
        pFile->m_iPosition = a_iOffset;
        break;
    case TSEEK_CUR:
        pFile->m_iPosition += a_iOffset;
        break;
    case TSEEK_END:
        break;
    }

    if (pFile->m_iPosition < 0)
        return;

    if (pFile->m_iPosition > pFile->m_iSize)
        pFile->m_iPosition = pFile->m_iSize;
}

TNativeFile::TNativeFile(TNativeFileSystem *a_pFileSystem)
    : TFile(a_pFileSystem), m_iSize(0), m_iPosition(0), m_oReader(0x800, 0x40)
{
    m_oReader.SetCallbacks(ReadCallback, SeekCallback);
}

TNativeFile::~TNativeFile()
{
}

TINT TNativeFile::ReadFile(void *a_pBuffer, TINT a_iSize)
{
    TINT iRemaining = m_iSize - m_iPosition;
    TINT iAligned;
    TINT iTail;
    TINT iRead;

    if (a_iSize >= iRemaining) {
        iTail = 0;
        iAligned = (iRemaining + 31) & ~31;
        if (iAligned > a_iSize) {
            iAligned = iRemaining & ~31;
            iTail = iRemaining - iAligned;
        }
    } else {
        iAligned = a_iSize;
        iTail = 0;
    }

    if (iAligned != 0) {
        iRead = ReadAligned(a_pBuffer, iAligned);
        if (iRead < 0)
            return iRead;
        a_pBuffer = (TUINT8 *)a_pBuffer + iAligned;
        m_iPosition += iRead;
    }

    if (iTail != 0) {
        iRead = ReadAligned(s_aBuffer, sizeof(s_aBuffer));
        if (iRead < 0)
            return iRead;
        memcpy(a_pBuffer, s_aBuffer, iTail);
        m_iPosition += iRead;
    }

    if (m_iPosition > m_iSize)
        m_iPosition = m_iSize;

    return TMath::Min(a_iSize, iRemaining);
}

TINT TNativeFile::ReadAligned(void *a_pBuffer, TINT a_iSize)
{
    TThread *pThread = TThreadManager::ms_pSingleton->FindThread(fn_8001A75C());

    DVDReadAsyncPrio(&m_oFileInfo.m_oInfo, a_pBuffer, a_iSize, m_iPosition, DVDCallback, 2);

    while (DVDGetCommandBlockStatus(&m_oFileInfo.m_oInfo.cb) != 0) {
        if (pThread == TNULL) {
            TLoadingCallback::ms_pInstance->RunCallback();
            TResetMonitor::GetSingleton()->CheckReset(1);
        } else {
            if (TResetMonitor::GetSingleton()->IsReset(1))
                TThread::ExitCurrent();
            TThread::Sleep(1);
        }
    }

    return m_oFileInfo.m_iResult;
}

void TNativeFile::DVDCallback(s32 a_iResult, DVDFileInfo *a_pFileInfo)
{
    reinterpret_cast<FileInfo *>(a_pFileInfo)->m_iResult = a_iResult;
}

TINT TNativeFile::GetSize()
{
    return m_iSize;
}

TINT TNativeFile::GetCChar()
{
    return Read(s_aBuffer, 1) == 1 ? s_aBuffer[0] : -1;
}

TINT TNativeFile::GetWChar()
{
    if (Read(s_aBuffer, 2) != 2)
        return -1;
    return s_aBuffer[0] | (s_aBuffer[1] << 8);
}

TINT TNativeFile::PutCChar(TCHAR a_cChar)
{
    if (Write(&a_cChar, 1) != 1)
        return -1;
    return a_cChar;
}

TINT TNativeFile::PutWChar(TWCHAR a_wcChar)
{
    if (Write(&a_wcChar, 2) != 2)
        return -1;
    return a_wcChar;
}

TUINT TNativeFile::Tell()
{
    return m_oReader.Tell();
}

TINT TNativeFile::VCPrintf(const TCHAR *a_szFormat, va_list a_vArgs)
{
    TCHAR szBuffer[0x200];
    TINT iLength = Unk800091F8(szBuffer, a_szFormat, a_vArgs);
    return Write(szBuffer, iLength);
}

TINT TNativeFile::VWPrintf(const TWCHAR *a_wszFormat, va_list a_vArgs)
{
    TWCHAR wszBuffer[0x200];
    TINT iLength = Unk80009254(wszBuffer, a_wszFormat, a_vArgs);
    return Write(wszBuffer, iLength * sizeof(TWCHAR)) / sizeof(TWCHAR);
}

TBOOL TNativeFile::Open(const TString8 &a_rcFileName, TFILEMODE a_eMode)
{
    TCHAR szPath[0x80];

    if (!MakeDVDPath(szPath, a_rcFileName.m_pBuffer))
        return TFALSE;

    if (a_eMode & TFILEMODE_CREATENEW)
        return TFALSE;

    if (!DVDOpen(szPath, &m_oFileInfo.m_oInfo))
        return TFALSE;

    m_iPosition = 0;
    m_iSize = m_oFileInfo.m_oInfo.length;
    m_oReader.Unk7F2BB500(0, m_iSize, this);
    return TTRUE;
}

void TNativeFile::Close()
{
    m_oReader.Unk7F2BB530();
    DVDClose(&m_oFileInfo.m_oInfo);
}

TUINT TNativeFile::Read(void *a_pDst, TUINT a_uiSize)
{
    return m_oReader.Read(a_pDst, a_uiSize);
}

TUINT TNativeFile::Write(const void *a_pSrc, TUINT a_uiSize)
{
    return 0;
}

TBOOL TNativeFile::Seek(TINT a_iOffset, TSEEK a_eOrigin)
{
    switch (a_eOrigin) {
    case TSEEK_SET:
        m_oReader.Seek(0, a_iOffset);
        break;
    case TSEEK_CUR:
        m_oReader.Seek(1, a_iOffset);
        break;
    case TSEEK_END:
        break;
    }

    return TTRUE;
}

TString8 TNativeFileSystem::MakeInternalPath(const TString8 &a_rcPath)
{
    TCHAR szPath[0x400];
    MakeDVDPath(szPath, a_rcPath.m_pBuffer);
    TString8 strPath(szPath);
    return strPath;
}
