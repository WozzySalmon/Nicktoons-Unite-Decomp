// Unit 0x7F29C090-0x7F29C358 (split from game/Unk7F29ACF0.cpp): the
// GameCube's TFileManager::Create and Destroy, which mount and unmount the
// game's file systems (OpenBarnyard's TFileManager_Win.cpp and
// TFileManager::Destroy). The file name is ours.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TFile.h"

// The disc's file system (0x28 bytes), in game/Unk7F2AE338.cpp: only its
// constructor is used here.
class TNativeFileSystem {
public:
    TNativeFileSystem(const TCHAR *a_szName) __asm__("fn_7F2AFA14");

    TUINT8 m_aUnk00[0x28];
};

TBOOL TFileManager::Create()
{
    CreateCommon();
    new TNativeFileSystem("local");
    GetSingleton()->SetSystemPath("local");
    return TTRUE;
}

// Deletes the file systems that Create and the rest of the game mount. Each
// is one statement: the name's temporary is destroyed after the delete.
void TFileManager::Destroy()
{
    delete GetSingleton()->FindFileSystem("mem");
    delete GetSingleton()->FindFileSystem("null");
    delete GetSingleton()->FindFileSystem("memcard");
    delete GetSingleton()->FindFileSystem("iso");
    delete GetSingleton()->FindFileSystem("abs");
    delete GetSingleton()->FindFileSystem("local");
    GetSingleton()->SetSystemPath("");
    DestroyCommon();
}
