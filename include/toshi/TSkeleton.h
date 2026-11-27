#ifndef TOSHI_TSKELETON_H
#define TOSHI_TSKELETON_H

#include "toshi/Defines.h"
#include "toshi/TQList.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

class TFile;
class TSkeleton;
class TSkeletonInstance;

// Toshi's keyframe animation (OpenBarnyard's TAnimation.h and TSkeleton.h),
// in an older form: the keys are compressed (a quaternion is 4 TINT16s, a
// translation 3 TINT16s scaled by TKeyframeLibrary::ms_vTranslationScale)
// and the skeleton data is relocated by hand (TSkeleton::Relocate). The
// code is in src/toshi/TSkeleton.cpp. Names as in OpenBarnyard; the ones it
// doesn't have keep their address names.

// The compressed keys.
struct TAnimQuaternionKey {
    TINT16 x, y, z, w;
};
struct TAnimTranslationKey {
    TINT16 x, y, z;
};

class TKeyframeLibrary : public TQList<TKeyframeLibrary>::TNode {
public:
    TBOOL IsName(const TCHAR *a_szName)
    {
        TUINT8 uiLength = TStringManager::String8Length(a_szName);
        return m_iNameLength == uiLength ? TStringManager::String8CompareNoCase(m_szName, a_szName, m_iNameLength) == 0 : TFALSE;
    }

    TKeyframeLibrary() __asm__("fn_7F2A1BB8");

    static TKeyframeLibrary *CreateFromData(const TCHAR *a_szName, TINT a_iNumTranslations, TINT a_iNumQuaternions, TINT a_iNumScales, const TVector3 &a_rcSomeVector) __asm__("fn_7F2A1BE8");
    void Delete() __asm__("fn_7F2A1CF4");

    // Stores the name, with a warning when it is too long (the string is
    // also OpenBarnyard's TMaterial::SetName's).
    void SetName(const TCHAR *a_szName)
    {
        m_iNameLength = TStringManager::String8Length(a_szName);
        if (m_iNameLength > 0x1C)
            TUtil::Log("[ERROR] %s is to long, needs to be less then %d characters\n", a_szName, 0x1C);
        TStringManager::String8Copy(m_szName, a_szName, -1);
    }

    // The scale of the compressed translations (lbl_800B8680, 1/256 at
    // first): fn_7F2A247C sets it from the skeleton's library.
    static TVector4 ms_vTranslationScale __asm__("lbl_800B8680");

    TUINT8 m_iNameLength;           // 0x8
    TCHAR m_szName[31];             // 0x9
    TVector3 m_SomeVector;          // 0x28
    TINT m_iReferenceCount;         // 0x34
    TINT m_iNumTranslations;        // 0x38
    TINT m_iNumQuaternions;         // 0x3C
    TINT m_iNumScales;              // 0x40
    TINT m_iTranslationSize;        // 0x44
    TINT m_iQuaternionSize;         // 0x48
    TINT m_iScaleSize;              // 0x4C
    TAnimTranslationKey *m_pTranslations; // 0x50
    TAnimQuaternionKey *m_pQuaternions;   // 0x54
    TFLOAT *m_pScales;              // 0x58
};

class TKeyframeLibraryInstance {
public:
    TKeyframeLibrary *CreateEx(TKeyframeLibrary *a_pLibrary, TINT a_iTKeyCount, TINT a_iQKeyCount, TINT a_iSKeyCount, TINT a_iTBaseIndex, TINT a_iQBaseIndex, TINT a_iSBaseIndex) __asm__("fn_7F2A1D38");
    void Destroy() __asm__("fn_7F2A1D14");

    TKeyframeLibrary *m_pLibrary;         // 0x0
    TINT m_iTBaseIndex;                   // 0x4
    TINT m_iQBaseIndex;                   // 0x8
    TINT m_iSBaseIndex;                   // 0xC
    TINT m_iTKeyCount;                    // 0x10
    TINT m_iQKeyCount;                    // 0x14
    TINT m_iSKeyCount;                    // 0x18
    TAnimTranslationKey *m_pTranslations; // 0x1C
    TAnimQuaternionKey *m_pQuaternions;   // 0x20
    TFLOAT *m_pScales;                    // 0x24
};

class TKeyframeLibraryManager {
public:
    TKeyframeLibraryManager() __asm__("fn_7F2A1DEC");
    ~TKeyframeLibraryManager();

    // Reads a library from a file (OpenBarnyard reads a TRB file instead).
    TKeyframeLibrary *LoadLibrary(TFile *a_pFile) __asm__("fn_7F2A1E80");
    TKeyframeLibrary *LoadLibrary(const TCHAR *a_szFilePath) __asm__("fn_7F2A1F64");
    void UnloadLibrary(TKeyframeLibrary *a_pLibrary) __asm__("fn_7F2A1FE8");
    TKeyframeLibrary *GetLibrary(const TCHAR *a_szName) __asm__("fn_7F2A2044");

    TQList<TKeyframeLibrary> m_List; // 0x0
    TINT m_iNumLibraries;            // 0x8
};

class TSkeletonSequenceBone {
public:
    struct Key {
        TFLOAT m_fTime;            // 0x0
        TUINT16 m_uiTranslation;   // 0x4
        TUINT16 m_uiQuaternion;    // 0x6
    };

    // Finds the two keys around a_fTime, starting at a_rCurrentKey, and
    // returns how far a_fTime is between them.
    TFLOAT GetKeyPair(TFLOAT a_fTime, TUINT16 &a_rCurrentKey, TINT &a_rLerpFromIndex, TINT &a_rLerpToIndex) __asm__("fn_7F2A35A4");

    TUINT16 m_eFlags;  // 0x0: 1 = translate animated
    TUINT16 m_iNumKeys; // 0x2
    Key m_aKeys[1];    // 0x4
};

class TSkeletonSequence {
public:
    TBOOL IsOverlay() const { return m_eFlags & 1; }
    TBOOL IsName(const TCHAR *a_szName, TINT a_iLength)
    {
        return m_iNameLength == (TUINT8)a_iLength ? TStringManager::String8CompareNoCase(m_szName, a_szName, a_iLength) == 0 : TFALSE;
    }

    TUINT8 m_iNameLength;    // 0x0
    TCHAR m_szName[29];      // 0x1
    TUINT16 m_eFlags;        // 0x1E: 1 = overlay
    TINT m_eMode;            // 0x20: 0 looped
    TINT m_iNumUsedBones;    // 0x24
    TFLOAT m_fDuration;      // 0x28
    TSkeletonSequenceBone *m_apBones[1]; // 0x2C
};

class TSkeletonBone {
public:
    TBOOL IsName(const TCHAR *a_szName, TINT a_iLength)
    {
        return m_iNameLength == (TUINT8)a_iLength ? TStringManager::String8CompareNoCase(m_szName, a_szName, a_iLength) == 0 : TFALSE;
    }

    TQuaternion m_Rotation;    // 0x0
    TMatrix44 m_Transform;     // 0x10
    TMatrix44 m_TransformInv;  // 0x50
    TUINT8 m_iNameLength;      // 0x90
    TCHAR m_szName[31];        // 0x91
    TINT16 m_iParentBone;      // 0xB0
    TVector3 m_Position;       // 0xB4
};

class TSkeleton {
public:
    TINT GetAutoBoneCount() const { return (TINT16)(m_iBoneCount - m_iManualBoneCount); }
    TSkeletonBone *GetBone(TINT a_iBone) { return &m_pBones[a_iBone]; }

    // Turns the file offsets in the skeleton data into pointers.
    TBOOL Relocate(void *a_pOrigin) __asm__("fn_7F2A20F0");
    void Delete() __asm__("fn_7F2A2190");
    TSkeletonInstance *CreateInstance(TBOOL a_bSetBasePose) __asm__("fn_7F2A21C8");
    TINT GetBoneID(const TCHAR *a_szBoneName, TINT a_iLength) __asm__("fn_7F2A2314");
    TINT GetSequenceID(const TCHAR *a_szSequenceName, TINT a_iLength) __asm__("fn_7F2A23C8");
    // Sets the translation scale from the library and decompresses every
    // key (the results aren't kept). The name is unknown.
    void Unk7F2A247C(TBOOL a_bDecompress) __asm__("fn_7F2A247C");

    TINT m_iUnk00;                                  // 0x0
    TINT16 m_iBoneCount;                            // 0x4
    TINT16 m_iManualBoneCount;                      // 0x6
    TINT16 m_iSequenceCount;                        // 0x8
    TINT16 m_iAnimationMaxCount;                    // 0xA
    TINT16 m_iInstanceCount;                        // 0xC
    TKeyframeLibraryInstance m_KeyLibraryInstance;  // 0x10
    TSkeletonBone *m_pBones;                        // 0x38
    TSkeletonSequence **m_ppSequences;              // 0x3C
};

struct TSkeletonInstanceBone {
    TQuaternion m_Rotation;  // 0x0
    TVector3 m_Position;     // 0x10
    TINT m_iUnk1C;           // 0x1C
    TMatrix44 m_Transform;   // 0x20
};

class TAnimation : public TQList<TAnimation>::TNode {
public:
    enum {
        Flags_Active = 1,
        Flags_Managed = 2,
        Flags_UpdateStateOnRemove = 8,
    };
    enum {
        STATE_BLENDING_IN,
        STATE_PLAYING,
        STATE_BLENDING_OUT,
    };

    TAnimation() { m_eFlags = 0; }

    TSkeletonSequence *GetSequencePtr() const;

    TBOOL UpdateTime(TFLOAT a_fDeltaTime) __asm__("fn_7F2A3710");
    TBOOL IsFinishing(TFLOAT a_fDeltaTime) const __asm__("fn_7F2A39C4");
    TBOOL SetUpdateStateOnRemove(TBOOL a_bUpdateState) __asm__("fn_7F2A3A30");
    void RemoveAnimation(TFLOAT a_fBlendOutSpeed) __asm__("fn_7F2A3A5C");
    TFLOAT SetWeight(TFLOAT a_fWeight) __asm__("fn_7F2A3A8C");
    TFLOAT SetDestWeight(TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed) __asm__("fn_7F2A3AA4");
    TFLOAT SetTime(TFLOAT a_fTime) __asm__("fn_7F2A3AD8");

    TUINT16 *GetBones() { return (TUINT16 *)(this + 1); }

    TSkeletonInstance *m_pSkeletonInstance; // 0x8
    TINT16 m_iSeqID;                         // 0xC
    TUINT16 m_eFlags;                        // 0xE
    TINT16 m_iUnk3;                          // 0x10
    TINT m_eState;                           // 0x14
    TFLOAT m_fSpeed;                         // 0x18
    TFLOAT m_fWeight;                        // 0x1C
    TFLOAT m_fDestWeight;                    // 0x20
    TFLOAT m_fTotalTime;                     // 0x24
    TFLOAT m_fSeqTime;                       // 0x28
    TFLOAT m_fBlendInSpeed;                  // 0x2C
    TFLOAT m_fBlendOutSpeed;                 // 0x30
};

class TSkeletonInstance {
public:
    enum {
        FLAGS_UPDATE_STATE = 1,
    };

    TSkeletonInstance(TSkeleton *a_pSkeleton, TUINT32 a_iSize)
        : m_eFlags(0), m_iSize(a_iSize), m_pSkeleton(a_pSkeleton), m_iBaseAnimationCount(0), m_iOverlayAnimationCount(0)
    {
    }


    void Delete() __asm__("fn_7F2A25E0");

    TAnimation *AddAnimation(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed) __asm__("fn_7F2A2610");
    TAnimation *AddManagedAnimation(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed, TFLOAT a_fBlendOutSpeed) __asm__("fn_7F2A263C");
    TAnimation *AddAnimationFull(TINT16 a_iSequenceIndex, TFLOAT a_fDestWeight, TFLOAT a_fBlendInSpeed, TFLOAT a_fBlendOutSpeed, TUINT16 a_eFlags) __asm__("fn_7F2A2660");
    void RemoveAnimation(TAnimation *a_pAnimation, TFLOAT a_fBlendOutSpeed) __asm__("fn_7F2A2910");
    void RemoveAllAnimations(TFLOAT a_fBlendOutSpeed) __asm__("fn_7F2A2A28");
    TAnimation *GetAnimation(TINT16 a_iSeqId) __asm__("fn_7F2A2B6C");
    void UpdateTime(TFLOAT a_fDeltaTime) __asm__("fn_7F2A2C0C");
    void UpdateState() __asm__("fn_7F2A2D4C");
    void SetStateFromBasePose() __asm__("fn_7F2A33B8");
    TMatrix44 &GetBoneTransformCurrent(TINT a_iBone, TMatrix44 &a_rOutTransform) __asm__("fn_7F2A348C");
    TINT GetBoneID(const TCHAR *a_szBoneName) __asm__("fn_7F2A357C");

    TUINT32 m_eFlags;                       // 0x0
    TUINT32 m_iSize;                        // 0x4
    TSkeleton *m_pSkeleton;                 // 0x8
    TINT16 m_iBaseAnimationCount;           // 0xC
    TINT16 m_iOverlayAnimationCount;        // 0xE
    TQList<TAnimation> m_BaseAnimations;    // 0x10
    TQList<TAnimation> m_OverlayAnimations; // 0x18
    TQList<TAnimation> m_FreeAnimations;    // 0x20
    TSkeletonInstanceBone *m_pBones;        // 0x28
    TAnimation *m_pAnimations;              // 0x2C
    TFLOAT m_fTotalWeight;                  // 0x30
    TINT m_iLastUpdateTimeFrame;            // 0x34
    TINT m_iLastUpdateStateFrame;           // 0x38
    TINT m_iUnk3C;                          // 0x3C
};

inline TSkeletonSequence *TAnimation::GetSequencePtr() const
{
    return m_pSkeletonInstance->m_pSkeleton->m_ppSequences[m_iSeqID];
}

#endif
