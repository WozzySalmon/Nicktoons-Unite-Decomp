#ifndef TOSHI_TNATIVEFILE_H
#define TOSHI_TNATIVEFILE_H

#include "toshi/TFile.h"
#include "toshi/TBufferedReader.h"
#include "dolphin/dvd.h"

// The GameCube's file system on the disc and its files (OpenBarnyard's
// TNativeFileSystem and TNativeFile, read through the SDK's DVD library).
// The code is in src/toshi/TNativeFile_GC.cpp.

// The disc's file system (0x28 bytes). Creating one mounts it.
class TNativeFileSystem : public TFileSystem {
public:
    enum {
        // Set when the prefix is "cdrom0:".
        FLAGS_CDROM = 1,
    };

    TNativeFileSystem(const TCHAR *a_szName);
    virtual ~TNativeFileSystem();
    virtual TFile *CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode);
    virtual void DestroyFile(TFile *a_pFile);
    virtual TString8 MakeInternalPath(const TString8 &a_rcPath);
    virtual void SetPrefix(const TString8 &a_rcPrefix);

    TUINT32 m_uiFlags; // 0x24
};

// A file on the disc (0x80 bytes). It can only be read.
class TNativeFile : public TFile {
public:
    TNativeFile(TNativeFileSystem *a_pFileSystem);
    virtual TUINT Read(void *a_pDst, TUINT a_uiSize);
    virtual TUINT Write(const void *a_pSrc, TUINT a_uiSize);
    virtual TBOOL Seek(TINT a_iOffset, TSEEK a_eOrigin = TSEEK_CUR);
    virtual TUINT Tell();
    virtual TINT GetSize();
    virtual TINT GetCChar();
    virtual TINT GetWChar();
    virtual TINT PutCChar(TCHAR a_cChar);
    virtual TINT PutWChar(TWCHAR a_wcChar);
    virtual TINT VCPrintf(const TCHAR *a_szFormat, va_list a_vArgs);
    virtual TINT VWPrintf(const TWCHAR *a_wszFormat, va_list a_vArgs);
    virtual ~TNativeFile();

    TBOOL Open(const TString8 &a_rcFileName, TFILEMODE a_eMode);
    void Close();

    // Reads from the disc into a_pBuffer, which must be 32-byte aligned; the
    // part of a_iSize past the last whole 32-byte block goes through a
    // buffer. Returns the bytes read, or the SDK's error.
    TINT ReadFile(void *a_pBuffer, TINT a_iSize);
    // Reads a_iSize bytes at the position and waits for the drive.
    TINT ReadAligned(void *a_pBuffer, TINT a_iSize);

    // The reader's callbacks (a_pFile is the file).
    static TINT ReadCallback(void *a_pBuffer, TINT a_iSize, void *a_pFile);
    static void SeekCallback(TINT a_iOrigin, TINT a_iOffset, void *a_pFile);
    // The DVD library's callback for ReadAligned.
    static void DVDCallback(s32 a_iResult, DVDFileInfo *a_pFileInfo);

    // The DVD library's callback stores the read's result after the file
    // information.
    struct FileInfo {
        DVDFileInfo m_oInfo; // 0x0
        s32 m_iResult;       // 0x3C
    };

    FileInfo m_oFileInfo;    // 0x8
    TINT m_iSize;            // 0x48
    TINT m_iPosition;        // 0x4C
    TBufferedReader m_oReader;  // 0x50
};

#endif
