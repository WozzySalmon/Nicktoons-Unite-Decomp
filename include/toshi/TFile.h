#ifndef TOSHI_TFILE_H
#define TOSHI_TFILE_H

#include "toshi/Defines.h"
#include "toshi/TDList.h"
#include "toshi/TMutex.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"
#include <stdarg.h>

class TFile;

enum TSEEK {
    TSEEK_SET,
    TSEEK_CUR,
    TSEEK_END,
};

// How a file is opened (OpenBarnyard's TFILEMODE).
typedef TUINT16 TFILEMODE;
enum TFILEMODE_ {
    TFILEMODE_READ = 1 << 0,
    TFILEMODE_WRITE = 1 << 1,
    TFILEMODE_READWRITE = 1 << 2,
    TFILEMODE_CREATENEW = 1 << 3,
    TFILEMODE_NOBUFFER = 1 << 4,
};

// Where a file is in its file system (TFileSystem::ToNative).
struct TNativeFileInfo {
    TString8 InternalPath; // 0x0
    TUINT32 Offset;        // 0xC
    TUINT32 Length;        // 0x10
};

// Toshi's file system (0x24 bytes), as in OpenBarnyard: a node in the file
// manager's lists, its name and its prefix; the vtable pointer is at 0x20.
// The code is in src/toshi/TFile.cpp.
class TFileSystem : public TDList<TFileSystem>::TNode {
public:
    TFileSystem(const TCHAR *a_szName);

    virtual ~TFileSystem() = 0;
    virtual TFile *CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode) = 0;
    virtual void DestroyFile(TFile *a_pFile) = 0;
    virtual TBOOL RemoveFile(const TString8 &a_rcFileName);
    virtual TString8 MakeInternalPath(const TString8 &a_rcPath) = 0;
    virtual TBOOL GetFirstFile(const TString8 &a_rcPath, TString8 &a_rOutFileName, TUINT8 a_ui8Flags);
    virtual TBOOL GetNextFile(TString8 &a_rOutFileName, TUINT8 a_ui8Flags);
    virtual void SetPrefix(const TString8 &a_rcPrefix);
    virtual TBOOL ToNative(const TString8 &a_rcPath, TNativeFileInfo &a_rOutInfo);

    // No inline members: GCC 2.95 would emit them out of line in TFile.cpp,
    // where the class's virtual functions are.
    TString8 m_Name;   // 0x8
    TString8 m_Prefix; // 0x14
};

// Toshi's file (OpenBarnyard's TFile): the file system it belongs to, then
// the vtable pointer at 0x4. The code is in src/toshi/TFile.cpp.
class TFile {
public:
    TFile(TFileSystem *a_pFileSystem);

    virtual TUINT Read(void *a_pDst, TUINT a_uiSize) = 0;                  // vtable 0x8
    virtual TUINT Write(const void *a_pSrc, TUINT a_uiSize) = 0;           // vtable 0x10
    virtual TBOOL Seek(TINT a_iOffset, TSEEK a_eOrigin = TSEEK_CUR) = 0;   // vtable 0x18
    virtual TUINT Tell() = 0;                                              // vtable 0x20
    virtual void FlushBuffers();                                           // vtable 0x28
    virtual TINT GetSize() = 0;                                            // vtable 0x30
    virtual TUINT32 GetDate();                                             // vtable 0x38
    virtual TINT GetCChar() = 0;                                           // vtable 0x40
    virtual TINT GetWChar() = 0;                                           // vtable 0x48
    virtual TINT PutCChar(TCHAR a_cChar) = 0;                              // vtable 0x50
    virtual TINT PutWChar(TWCHAR a_wcChar) = 0;                            // vtable 0x58
    virtual TINT VCPrintf(const TCHAR *a_szFormat, va_list a_vArgs) = 0;   // vtable 0x60
    virtual TINT VWPrintf(const TWCHAR *a_wszFormat, va_list a_vArgs) = 0; // vtable 0x68
    virtual ~TFile() = 0;                                                  // vtable 0x70

    // printf into the file.
    TINT CPrintf(const TCHAR *a_szFormat, ...);

    // Opens a file through the file manager (a_eMode 1 is reading) and
    // gives it back to its file system.
    static TFile *Create(const TString8 &a_rcFileName, TFILEMODE a_eMode);
    static void Destroy(TFile *a_pFile);
    void Destroy();

    static TString8 ConcatPath(const TString8 &a_rcPath1, const TString8 &a_rcPath2);
    static TString8 SimplifyPath(const TString8 &a_rcPath);

    TFileSystem *m_pFileSystem; // 0x0
};

// Toshi's file manager (0x4C bytes), as in OpenBarnyard, but the mutex is a
// member. The TSingleton base takes the 4 bytes at 0x0. The code is in
// src/toshi/TFile.cpp; Create and Destroy, which mount and unmount the
// game's file systems, are in src/toshi/TFileManager_GC.cpp.
class TFileManager : public TSingleton<TFileManager> {
public:
    // Walks the file system names of a path separated by ';'.
    class TSysPathIter {
    public:
        TSysPathIter(const TString8 &a_rcString) : m_String(a_rcString), m_Position(-1) {}

        TBOOL First(TString8 &a_rPath);
        TBOOL Next(TString8 &a_rPath);

        const TString8 &m_String; // 0x0
        TINT m_Position;          // 0x4
    };

    TFileManager();
    ~TFileManager();

    // Create the instance and its mutex (returns TTRUE), and destroy them.
    static TBOOL CreateCommon();
    static void DestroyCommon();
    // Mount the game's file systems and unmount them.
    static TBOOL Create();
    static void Destroy();

    TFile *CreateFile(const TString8 &a_rcName, TFILEMODE a_eMode);
    void DestroyFile(TFile *a_pFile);
    TBOOL GetFileInfo(const TString8 &a_rcPath, TNativeFileInfo &a_rNativeInfo);
    void SetSystemPath(const TString8 &a_rcPath);
    TString8 MakeAbsolutePath(const TString8 &a_rcRelativePath);
    void ValidateSystemPath();
    void InvalidateSystemPath();
    static TFileSystem *FindFileSystem(TDList<TFileSystem> &a_rList, const TString8 &a_rcName);
    TFileSystem *FindFileSystem(const TString8 &a_rcName);
    void MountFileSystem(TFileSystem *a_pFileSystem);
    void UnmountFileSystem(TFileSystem *a_pFileSystem);

    TBOOL m_IsValidated;                // 0x4
    TString8 m_SysPath;                 // 0x8
    TString8 m_WorkingDirectory;        // 0x14
    TUINT32 m_ValidatedCount;           // 0x20
    TDList<TFileSystem> m_Validated;    // 0x24
    TDList<TFileSystem> m_Invalidated;  // 0x2C
    TMutex m_oMutex;                    // 0x34
};

#endif
