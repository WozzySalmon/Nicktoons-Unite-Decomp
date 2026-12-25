#ifndef GAME_AKEYFRAMELIBRARYMANAGER_H
#define GAME_AKEYFRAMELIBRARYMANAGER_H

#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/T2Map.h"
#include "toshi/TMutex.h"
#include "toshi/TString8.h"
#include "toshi/TSkeleton.h"

class TFile;
class TTRB;

// Orders the manager's TString8 keys with TString8::Compare, as the
// comparisons in LoadLibrary and the tree's Insert show.
struct AKeyLibraryNameComparator {
    static TINT Compare(const TString8 &a_rFirst, const TString8 &a_rSecond)
    {
        return a_rFirst.Compare(a_rSecond, -1);
    }
};

// AKeyFrameLibraryManager (0x38 bytes), as in OpenBarnyard's
// AKeyFrameLibraryManager.h, with an older TString8-keyed map instead of a
// TPString8-keyed one. The code is in src/game/AKeyFrameLibraryManager.cpp.
class AKeyFrameLibraryManager : public TObject, public TSingleton<AKeyFrameLibraryManager> {
    TDECLARE_CLASS();

public:
    typedef T2Map<TString8, TKeyframeLibrary *, AKeyLibraryNameComparator> LibraryMap;

    AKeyFrameLibraryManager();
    virtual ~AKeyFrameLibraryManager();

    // The second parameter (OpenBarnyard's a_pTRB) isn't read; both
    // callers pass TNULL.
    TBOOL LoadLibrary(const TCHAR *a_szName, TTRB *a_pTRB = TNULL);
    TBOOL LoadLibrary(TFile *a_pFile, const TCHAR *a_szName);
    TBOOL UnrefLibrary(const TCHAR *a_szName);
    void UnloadAllLibraries();
    void UnloadLibrary(LibraryMap::Node *&a_rpNode);

    LibraryMap m_oLibraries; // 0x8
    TMutex m_oMutex;         // 0x20
};

#endif
