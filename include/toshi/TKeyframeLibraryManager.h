#ifndef TOSHI_TKEYFRAMELIBRARYMANAGER_H
#define TOSHI_TKEYFRAMELIBRARYMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TQList.h"

class TFile;
class TKeyframeLibrary;

// The renderer's list of loaded keyframe libraries (TSkeleton.h has the
// libraries). TRenderInterface embeds one at 0x160, so this header keeps
// the class apart from the rest of TSkeleton.h.
class TKeyframeLibraryManager {
public:
    TKeyframeLibraryManager();
    ~TKeyframeLibraryManager();

    // Reads a library from a file (OpenBarnyard reads a TRB file instead).
    TKeyframeLibrary *LoadLibrary(TFile *a_pFile);
    TKeyframeLibrary *LoadLibrary(const TCHAR *a_szFilePath);
    void UnloadLibrary(TKeyframeLibrary *a_pLibrary);
    TKeyframeLibrary *GetLibrary(const TCHAR *a_szName);

    TQList<TKeyframeLibrary> m_List; // 0x0
    TINT m_iNumLibraries;            // 0x8
};

#endif
