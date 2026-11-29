// Unit 0x7F06F61C-0x7F06FAC0: ACameraCollisionEdge (TObject, version 1.0).
// The object looks up the "camera_collision" entity, builds the collision
// filter/set/list around it and prepares the inverse collision matrix.

#include <new>
#include "game/ACameraCollisionEdge.h"

// Stand-in for a removed inline function that used an empty name before the
// lookup string was parsed: it leaves the four zero bytes at 0x80052AEC.
TSTRIPPED static void ACameraCollisionEdge_StrippedEmptyName()
{
    const TCHAR *szEmpty = "";
    (void)szEmpty;
}

TClass *ACameraCollisionEdge::GetClass() const { return &ms_oClass; }
TObject *ACameraCollisionEdge::CreateTObject() { return new ACameraCollisionEdge(); }
TObject *ACameraCollisionEdge::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACameraCollisionEdge(); }

void ACameraCollisionEdge::InitialiseClass()
{
    TMatrix44 oMatrix = lbl_8012EE10;
    oMatrix.RotateX(lbl_801984CC);
    oMatrix.RotateZ(lbl_801984C8);
    lbl_80126A10 = oMatrix;
    lbl_80126A10.InvertOrthogonal();
}

void ACameraCollisionEdge::DeinitialiseClass() {}

ACameraCollisionEdge::ACameraCollisionEdge()
{
    m_iUnk08 = -1;

    TUnk801958A0 *pManager = TUnk801958A0::ms_pSingleton;
    {
        TString8 oName("camera_collision", TNULL);
        m_pObject = pManager->Unk7F05F25C(oName);
    }

    m_pSet = new TUnk7F067434();
    m_pList = new TUnk7F067DE0();
    m_pFilter = new TUnk7F06FA48(this, 8);

    m_pSet->Unk7F0674F8(*m_pObject->m_pEntity->m_pUnk00);
    m_pList->Unk7F067E24(m_pSet, m_pObject->m_pEntity);
    m_pFilter->m_pList = m_pList;
    m_pObject->m_pEntity->m_oTransform.SetMode(2);
    m_pObject->m_pEntity->m_oTransform.SetMatrix(lbl_8012EE10);
}

// Stand-ins for functions whose code the original linker removed: only
// their constants and strings were left in .rodata. The four floats appear
// at 0x80052B04/0x80052B4C, between "camera_collision" and the vtable, in
// the order below.
TSTRIPPED static TFLOAT ACameraCollisionEdge_StrippedFloats(TFLOAT a_fValue)
{
    if (a_fValue < 0.5f)
        return 10.0f;
    return 1.0f;
}

TSTRIPPED static void ACameraCollisionEdge_StrippedStrings()
{
    const TCHAR *szLeft = "Touched left";
    const TCHAR *szRight = "Touched right";
    const TCHAR *szFar = "Touched far";
    const TCHAR *szNear = "Touched near";
    (void)szLeft; (void)szRight; (void)szFar; (void)szNear;
}

TSTRIPPED static TFLOAT ACameraCollisionEdge_StrippedMinusOne(TFLOAT a_fValue)
{
    return a_fValue < -1.0f ? a_fValue : -1.0f;
}

ACameraCollisionEdge::~ACameraCollisionEdge()
{
    if (m_pFilter)
        m_pFilter->Unk7F06FA48(3);
    if (m_pList)
        m_pList->Unk7F067DFC(3);
    if (m_pSet)
        m_pSet->Unk7F06745C(3);
    TUnk801958A0::ms_pSingleton->Unk7F05F410(m_pObject);
}

TClass ACameraCollisionEdge::ms_oClass("ACameraCollisionEdge", &TObject::ms_oClass, ACameraCollisionEdge::CreateTObject, ACameraCollisionEdge::CreateTObjectInPlace,
                       ACameraCollisionEdge::InitialiseClass, ACameraCollisionEdge::DeinitialiseClass, 0x10000,
                       sizeof(ACameraCollisionEdge), 4);
