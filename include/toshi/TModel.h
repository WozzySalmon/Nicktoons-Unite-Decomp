#ifndef TOSHI_TMODEL_H
#define TOSHI_TMODEL_H

#include "toshi/TObject.h"
#include "toshi/TMesh.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TSphere.h"

class TFile;
class TModelInstance;
class TResource;
class TSkeleton;
class TSkeletonInstance;
class TTRB;
struct TTMD;

// The global allocator object, in toshi/TMemory.cpp.
extern T2GlobalAllocator lbl_80197624;


// A model's collision mesh (0x28 bytes), as in OpenBarnyard. Its vectors
// have no virtual destructor, and their template copies are written out as
// ordinary functions at the end of src/toshi/TModel.cpp (address names).
class TModelCollisionData {
public:
    // A pair of 16-bit values (OpenBarnyard: nothing reads them).
    struct S1 {
        S1() {}
        ~S1() {}

        TUINT16 uiUnk1; // 0x0
        TUINT16 uiUnk2; // 0x2
    };

    class S1Vector : public T2GenericDynamicVector {
    public:
        S1Vector() : T2GenericDynamicVector(&lbl_80197624, 0x40, 0x40, sizeof(S1)) {}
        ~S1Vector()
        {
            Clear();
            if (m_pAllocator)
                Reallocate(0, sizeof(S1));
            else
                m_poElements = TNULL;
        }

        // T2DynamicVector<T>::Clear for an element without a destructor,
        // the copy in AApplication.
        void Clear() __asm__("fn_7F0061DC");
        struct Iterator {
            Iterator(TINT a_iIndex, S1Vector *a_pVector) : m_iIndex(a_iIndex), m_pVector(a_pVector) {}
            Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}
            TINT m_iIndex;
            S1Vector *m_pVector;
        };

        Iterator Erase(Iterator a_itFrom, Iterator a_itTo) __asm__("Erase__Q219TModelCollisionData8S1VectorGQ319TModelCollisionData8S1Vector8IteratorT1");
        void SetSize(TINT a_iNewSize) __asm__("SetSize__Q219TModelCollisionData8S1Vectori");
        S1 &operator[](TINT a_iIndex) { return *(S1 *)(a_iIndex * sizeof(S1) + (TUINT)m_poElements); }
    };

    // One collision group (0x24 bytes).
    struct CollGroup {
        CollGroup() : strName(TNULL), uiUnk1(0), uiNumFaces(0), uiUnk3(0) {}

        TPString8 strName;  // 0x0
        TUINT32 uiUnk1;     // 0x4
        TUINT32 uiNumFaces; // 0x8
        S1Vector vecS1;     // 0xC
        TUINT32 uiUnk3;     // 0x20
    };

    class CollGroupVector : public T2GenericDynamicVector {
    public:
        CollGroupVector() : T2GenericDynamicVector(&lbl_80197624, 0x40, 0x40, sizeof(CollGroup)) {}
        ~CollGroupVector()
        {
            Clear();
            if (m_pAllocator)
                Reallocate(0, sizeof(CollGroup));
            else
                m_poElements = TNULL;
        }

        void Clear() __asm__("Clear__Q219TModelCollisionData15CollGroupVector");
        // T2DynamicVector<T>::Size, a copy in AApplication.
        TINT Size() const __asm__("fn_7F0061FC");
        struct Iterator {
            Iterator(TINT a_iIndex, CollGroupVector *a_pVector) : m_iIndex(a_iIndex), m_pVector(a_pVector) {}
            Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}
            TINT m_iIndex;
            CollGroupVector *m_pVector;
        };

        Iterator Erase(Iterator a_itFrom, Iterator a_itTo) __asm__("Erase__Q219TModelCollisionData15CollGroupVectorGQ319TModelCollisionData15CollGroupVector8IteratorT1");
        void SetSize(TINT a_iNewSize) __asm__("SetSize__Q219TModelCollisionData15CollGroupVectori");
        // OpenBarnyard's Data(): the element pointer (indexing it adds the
        // element pointer first, operator[] the offset first).
        CollGroup *Data() { return (CollGroup *)m_poElements; }
        // The offset comes first in the original's adds.
        CollGroup &operator[](TINT a_iIndex) { return *(CollGroup *)(a_iIndex * sizeof(CollGroup) + (TUINT)m_poElements); }
    };

    TModelCollisionData();
    ~TModelCollisionData();

    // Frees the vertices and indices and clears the groups.
    void Unk7F2A4E7C();
    // The group that a_iFace is in (OpenBarnyard's?).
    TINT Unk7F2A4EE0(TINT a_iFace);
    // The three vertices of a triangle.
    void Unk7F2A4F5C(TINT a_iTriangle, void **a_ppVertices);

    TINT m_iBoneID;              // 0x0
    TUINT8 *m_pVertices;         // 0x4: 0xC bytes each
    TUINT32 m_uiNumVertices;     // 0x8
    TUINT16 *m_pIndices;         // 0xC: three per triangle
    TUINT32 m_uiNumIndices;      // 0x10
    CollGroupVector m_vecCollGroups; // 0x14
};

// One level of detail (0x20 bytes).
struct TModelLOD {
    TModelLOD()
    {
        m_BoundingSphere.Set(0.0f, 0.0f, 0.0f, 0.0f);
        iNumMeshes = 0;
        ppMeshes = TNULL;
    }

    // The resource interface of mesh a_iIndex (a mesh is a render resource;
    // the terrain callback destroys the meshes through it).
    TResource *GetMeshResource(TINT a_iIndex) { return (TResource *)ppMeshes[a_iIndex]; }

    TSphere m_BoundingSphere;    // 0x0
    TINT iNumMeshes;             // 0x10
    TMesh **ppMeshes;            // 0x14
    TUINT8 m_aUnk18[8];          // 0x18
};

// A loaded model (0xE0 bytes), as in OpenBarnyard's TModel without the
// asset files. The code is in src/toshi/TModel.cpp.
class TModel {
public:
    enum { MAX_NUM_LODS = 5 };
    enum { FLAGS_CREATED = 1 << 0, FLAGS_LOADED = 1 << 1 };

    typedef TBOOL (*t_ModelLoaderTRBCallback)(TTRB *a_pTRB, TModel *a_pModel);

    TModel();
    virtual TBOOL Create(TTMD *a_pTMD, TBOOL a_bLoad) = 0;
    virtual TBOOL Create(const TCHAR *a_szFileName, TBOOL a_bLoad) = 0;
    virtual void Delete() = 0;
    virtual TBOOL LoadFromFile(const TCHAR *a_szFileName) = 0;
    virtual void Unload() = 0;
    virtual ~TModel();
    virtual TBOOL GetUnknownFlag() = 0;

    // Reads the file with LoadTRB(TFile *) (the names are unknown).
    TBOOL Unk7F2A514C(TFile *a_pFile);
    TBOOL Unk7F2A516C(const TCHAR *a_szFileName);
    TBOOL LoadTRB(const TCHAR *a_szFileName);
    TBOOL LoadTRB(TFile *a_pFile);
    TBOOL LoadTRB(TTRB *a_pTRB);
    TBOOL LoadTRB();
    TModelInstance *CreateInstance();

    // No inline member functions: ~TModel is the class's first non-inline
    // virtual, so TModel.cpp would emit every inline member out of line,
    // and the original's TModel.cpp has none (callers read m_LODs).
    static t_ModelLoaderTRBCallback ms_cbModelLoaderTRB __asm__("lbl_801960D8");

    TUINT32 m_eFlags;                          // 0x0
    TINT m_iNumInstances;                      // 0x4
    TINT m_iNumLODs;                           // 0x8
    TFLOAT m_fUnk0C;                           // 0xC: APropDoor doubles it with LOD 0's radius
    TSkeleton *m_pSkeleton;                    // 0x10
    TUINT8 m_aUnk14[0xC];                      // 0x14
    TModelLOD m_LODs[MAX_NUM_LODS];            // 0x20
    TFLOAT m_aLODDistances[4];                 // 0xC0: LOD i + 1 is used beyond distance i
    TINT m_iNumCollisionMeshes;                // 0xD0
    TModelCollisionData *m_pCollisionMeshes;   // 0xD4
    TTRB *m_pTRB;                              // 0xD8
    // 0xDC: the vtable pointer.
};

// One instance of a model (0x18 bytes), as in OpenBarnyard.
class TModelInstance {
public:
    typedef void (*t_PreRenderCB)(TModelInstance *a_pInstance);
    typedef void (*t_CustomRenderCB)(TModelInstance *a_pInstance, void *a_pUserData);

    TModelInstance(TModel *a_pModel);
    ~TModelInstance();

    void Delete();
    void Update(TFLOAT a_fDeltaTime);
    void Render();

    TModel *GetModel() const { return m_pModel; }
    void SetLOD(TINT a_iLOD) { m_iCurrentLOD = a_iLOD; }

    TModel *m_pModel;                       // 0x0
    TSkeletonInstance *m_pSkeletonInstance; // 0x4
    t_PreRenderCB m_fnPreRenderCb;          // 0x8
    t_CustomRenderCB m_fnCustomRenderCb;    // 0xC
    void *m_pCustomRenderCbUserData;        // 0x10
    TINT m_iCurrentLOD;                     // 0x14
};

#endif
