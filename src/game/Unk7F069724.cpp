// Unit 0x7F069724-0x7F069938: the search callback base and the team filter.
#include <new>
#include "game/AAINetwork.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "game/ASkinShader.h"
#include "game/ANTEntityManager.h"
#include "game/ASSeqController.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D30.h"
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ATerrainInterface.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F06A114.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk7F069A64.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPlane.h"
#include "toshi/TPString8Static.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"

// The mesh a_i of the list's set, with the offset first in the address
// as the original has it.
#define MESH(a_i) (*(TUnk7F06741C **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


extern const TFLOAT lbl_8004FE64[];
extern const TFLOAT lbl_8004FE68[];
extern const TFLOAT lbl_8004FE6C[];
extern const TFLOAT lbl_8004FFA0[];
extern const TFLOAT lbl_80050094[];
extern const TFLOAT lbl_80050090[];
extern const TFLOAT lbl_801984F0;
extern const TFLOAT lbl_80050088[];
extern const TFLOAT lbl_8005008C[];
extern const TFLOAT lbl_80050420[];
void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);

// The search callbacks. The base's trivial slots are defined here; the
// 8-byte filter below keeps the team to accept (vtable lbl_8004FEF0), and the
// ground search (vtable lbl_8004FF50) is TUnk8004FF50 in the header.
TINT TUnk7F1808E0Base::Unk1() { return 0; }
TINT TUnk7F1808E0Base::Unk2() { return 0; }
TINT TUnk7F1808E0Base::Unk3() { return 0; }
TBOOL TUnk7F1808E0Base::Unk4(const TVector4 &) { return TFALSE; }
void TUnk7F1808E0Base::Unk6() {}

// Accepts the collision objects of the characters of one team (fn_7F069724
// builds it, fn_7F069904 deletes it).
class TUnk7F069724Filter : public TUnk7F1808E0Base {
public:
    TUnk7F069724Filter() __asm__("fn_7F069724");
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit) __asm__("fn_7F06984C");
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("fn_7F069740");
    virtual ~TUnk7F069724Filter();

    void *m_pTeam; // 0x4
};

TUnk7F069724Filter::TUnk7F069724Filter()
{
    m_pTeam = TNULL;
}

TUnk7F069724Filter::~TUnk7F069724Filter() {}

static inline void *GetCharTeam(TObject &a_rObject)
{
    return static_cast<ANTCharEntity &>(a_rObject).Unk7F0803B8();
}

TBOOL TUnk7F069724Filter::Unk5(TUnk7F068444 *a_pHit)
{
    TBOOL bResult;
    TObject *pObject;
    if (a_pHit == TNULL || (pObject = a_pHit->m_pUnk34, !pObject->IsA(&ANTCharEntity::ms_oClass)) ||
        GetCharTeam(*pObject) != m_pTeam)
        bResult = TFALSE;
    else
        bResult = TTRUE;
    return bResult;
}

// Takes the collision object (TUnk7F068444) where the base's declaration has
// the entity: it reads the owner at 0x34.
TBOOL TUnk7F069724Filter::Unk7(ANTWorldEntity *a_pEntity)
{
    TObject &rObject = *((TUnk7F068444 *)a_pEntity)->m_pUnk34;
    if (rObject.IsA(&ANTWorldEntity::ms_oClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (!rEntity.Unk7F084614() || rObject.IsA(&APropPlatform::ms_oClass))
            return TTRUE;
        if (rObject.IsA(&ANTCharEntity::ms_oClass) && rEntity.Unk7F084688())
            return TTRUE;
    }
    return TFALSE;
}
