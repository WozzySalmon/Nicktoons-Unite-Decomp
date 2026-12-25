#ifndef GAME_ASSEQCONTROLLER_H
#define GAME_ASSEQCONTROLLER_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/T2Map.h"
#include "toshi/T2Allocator.h"
#include "toshi/TFile.h"
#include "toshi/TBitField.h"
#include "toshi/TMatrix44.h"
#include "game/ASSeq.h"
#include "game/ASSeqFade.h"

class ANTWorldEntity;
class ASSeqActor;
class TUnk7F23AB94;
class ASSeqFade;

// An actor of the actor list (Actors.ini): its id and its mesh.
struct TUnk7F23B224Value {
    // Inline accessors: the copies RemoveUnusedActors reads through them keep their
    // stack slots until the end of the statement.
    const TString8 &GetId() const { return m_strId; }
    const TString8 &GetMesh() const { return m_strMesh; }
    // The id's characters. RemoveUnusedActors compares the ids through it: an inline
    // call's result keeps the copy's stack slot busy to the end of the block.
    const TCHAR *GetIdString() const { return m_strId.m_pBuffer; }

    TString8 m_strId;   // 0x0
    TString8 m_strMesh; // 0xC
};

// The actor map's key order: equal, lower or higher index.
struct ASSeqControllerComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA == a_iB ? 0 : (a_iA < a_iB ? -1 : 1); }
};

// The actor map: the actor's index in the list and its value. A template
// instance: its members are written among the unit's other template
// instances, in the order of first use.
typedef T2Map<TINT, TUnk7F23B224Value, ASSeqControllerComparator> TUnk7F23C050;
typedef TUnk7F23C050::Pair TUnk7F23B224;

// One of the controller's 16 slots (0x60 bytes). Each takes the next id.
// An entity's slot 6 saves its transform (0x10) and a bit per component
// (0x50: was the component's 0x10 set) here while a sequence runs.
struct ASSeqActorSlot {
    inline ASSeqActorSlot();

    TUINT8 m_cId;
    TINT m_iTaken;
    TMatrix44 m_oSavedTransform __attribute__((aligned(16))); // 0x10
    TBitField<32> m_oSavedComponents;
    TINT m_iSavedCollisionFlags;           // 0x54: the entity's 0x24 flags, kept for the end
    TUINT8 m_aUnk58[0x8];
};

struct TUnk7F23B5A0 {
    TUINT8 m_aUnk00[0xC];
    TINT m_aiUnk0C[2];
    TINT m_iUnk14;
};

// The scripted-sequence controller (0x6A0 bytes). The class and the names
// other units use are OpenBarnyard's / main's; the layout is this game's.
class ASSeqController : public TObject, public TSingleton<ASSeqController> {
    TDECLARE_CLASS();

public:
    ASSeqController();
    virtual ~ASSeqController();

    // Main's declarations (no address labels: this unit defines them).
    ANTWorldEntity *GetActor(TINT a_iActor);
    void ClearActorFlags();
    void SetActorFlag(TINT a_iActor, TINT a_iFlag);
    TBOOL IsActorFlagSet(TINT a_iActor, TINT a_iFlag) const;
    void TakeActor(TINT a_iActor, TINT a_iUnk);
    void OnScriptEnded(ASSeq *a_pSeq);
    TBOOL IsPlaying();
    ASSeq *FindScript(const TCHAR *a_szName);
    ASSeq *StartScript(const TCHAR *a_szName);

    void Update(TFLOAT a_fDeltaTime);
    void DeleteScripts();
    TBOOL LoadScript(const TCHAR *a_szFileName);
    ASSeq *FindScriptByName(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szName);
    ASSeq *FindScriptByFile(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szFileName);
    void CreateActors(TINT a_iCount);
    void DestroyActors();
    void SetActor(TINT a_iIndex, ANTWorldEntity *a_pActor, TBOOL a_bUpdate);
    void FindActors();
    void LoadList(const TCHAR *a_szFileName);
    void RemoveUnusedActors();
    ASSeqActorSlot *TakeSlot();
    void FreeSlot(ASSeqActorSlot *a_pSlot);

    static TUINT8 ms_iNextSlotId __asm__("lbl_80195F04");

    T2DynamicVector<ASSeq *> m_vecScripts;         // 0x08
    T2DynamicVector<ASSeq *> m_vecPlaying;         // 0x20
    TINT m_iNumActors;                           // 0x38
    ASSeqActor **m_apActors;                   // 0x3C: the actors' sequence interfaces (their entities)
    TUINT *m_puiActorBits;                            // 0x40: one bit per actor
    T2DynamicVector<ASSeqActor *> m_vecActors; // 0x44: the actors taking part (their sequence interface)
    ASSeqFade *m_pFade;                          // 0x5C
    TBOOL m_bStartNextSequence;                              // 0x60
    TString8 m_strNextSequence;                         // 0x64
    TINT m_iUnk70;                               // 0x70
    TINT m_iFirstActor;                               // 0x74
    TINT m_iLastActor;                               // 0x78
    TINT m_iOverridesFog;                               // 0x7C
    TFLOAT m_fFogStart;                             // 0x80
    TFLOAT m_fFogEnd;                             // 0x84
    TUnk7F23C050 m_oTree;                        // 0x88
    ASSeqActorSlot m_aActorSlots[16];               // 0xA0
};

// The original clears m_apUnk50 with a counter and a pointer that walks
// down from the first element (subic. / bge); an indexed loop compares the
// pointer instead.
inline ASSeqActorSlot::ASSeqActorSlot()
{
    m_cId = ASSeqController::ms_iNextSlotId++;
    m_iTaken = 0;
}

#endif
