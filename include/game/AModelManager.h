#ifndef GAME_AMODELMANAGER_H
#define GAME_AMODELMANAGER_H

#include "toshi/TString8.h"
#include "toshi/TFile.h"
#include "toshi/TTRB.h"
#include "toshi/T2Map.h"
#include "toshi/T2SList.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/ASaveLoadJobs.h"
#include "game/AModel.h"

// 0x24 bytes, at AApplication+0x40. The two functions here are the ones the
// ghost weapons' unit calls; the rest of the class is still the original's
// code, so they keep their addresses' names.
class TManagedModel;

// Orders the model map's TString8 keys with TString8::Compare.
struct Unk7F05EF50Comparator {
    static TINT Compare(const TString8 &a_rFirst, const TString8 &a_rSecond)
    {
        return a_rFirst.Compare(a_rSecond, -1);
    }
};

// The 4 bytes at 0 are a singleton base like TSingleton, but its pointer is
// the main program's g_pModelManager, not a template static.
class AModelManager;
class AModelManagerBase {
public:
    AModelManagerBase();
    ~AModelManagerBase();
};

class AModelManager : public AModelManagerBase {
public:
    typedef T2Map<TString8, AModel *, Unk7F05EF50Comparator> ModelMap;

    AModelManager();
    ~AModelManager(); // fn_7F05EFD4

    static AModelManager *ms_pUnk801958A0 __asm__("g_pModelManager");
    // Finds a model by its name; the caller passes the result's slot in r3.
    // The loaded model with this name (TNULL: none).
    AModel *FindModel(const TString8 &a_rName);
    // TTRUE if a model of that name is in the map.
    TBOOL HasModel(const TString8 &a_rName);

    AModelInstance *CreateInstance(const TString8 &a_rName);
    AModelInstance *CreateInstanceOf(AModel *a_pEntry);
    void UnloadAll();
    AModel *NewModel(const TString8 &a_rFirst, const TString8 &a_rSecond);
    AModel *NewModel(TFile *a_pFile, const TString8 &a_rName);
    void DeleteModel(AModel *a_pEntry);
    ModelMap::Iterator FindByModel(ModelMap *a_pMap, AModel *a_pEntry);
    TBOOL LoadModel(const TString8 &a_rName, const TString8 &a_rFile);
    AModel *LoadModelAsync(const TString8 &a_rName, const TString8 &a_rFile, TTRB::t_MemoryFuncAlloc a_fnAlloc, TTRB::t_MemoryFuncDealloc a_fnDealloc);
    void UnloadModel(const TString8 &a_rName);
    void Update(TFLOAT a_fUnk);
    void Render();
    void ForEachModel(void (*a_pFunc)(AModel *));
    void DestroyInstance(AModelInstance *a_pModel);
    // TTRUE while it still has work; AGameLoader calls it until it is done.
    TBOOL UpdateLoading();
    TBOOL LoadModel(TFile *a_pFile, const TString8 &a_rName);
    static void DestroyMaterials();

    static AModelManager *ms_pSingleton __asm__("g_pModelManager");

    // A node of the two job lists: a list link, a model loader job and the
    // entry the job loads (0x80 bytes).
    class JobNode : public T2SList<JobNode>::Node {
    public:
        AModelLoaderJob m_oJob;      // 0x4
        AModel *m_pEntry;      // 0x7C
    };

    ModelMap m_oModels;      // 0x4
    T2SList<JobNode> m_oActive; // 0x1C: the jobs that are loading
    T2SList<JobNode> m_oFree;   // 0x20: spare jobs
};

inline AModelManagerBase::AModelManagerBase()
{
    AModelManager::ms_pSingleton = static_cast<AModelManager *>(this);
}

inline AModelManagerBase::~AModelManagerBase()
{
    AModelManager::ms_pSingleton = TNULL;
}

#endif
