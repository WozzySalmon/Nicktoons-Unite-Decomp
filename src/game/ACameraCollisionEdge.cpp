// Unit 0x7F06F61C-0x7F06FAC0: ACameraCollisionEdge (TObject, version 1.0).
// The object looks up the "camera_collision" entity, builds the collision
// filter/set/list around it and prepares the inverse collision matrix.

#include <new>
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TManagedModel.h"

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
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.RotateX(g_fHalfPi);
    oMatrix.RotateZ(g_fPi);
    g_mWorldToCollision = oMatrix;
    g_mWorldToCollision.InvertOrthogonal();
}

void ACameraCollisionEdge::DeinitialiseClass() {}

ACameraCollisionEdge::ACameraCollisionEdge()
{
    m_iUnk08 = -1;

    AModelManager *pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("camera_collision", TNULL);
        m_pObject = pManager->CreateInstance(oName);
    }

    m_pSet = new ACollisionModelSet();
    m_pList = new ACollisionModelInstance();
    m_pFilter = new ACameraCollisionObject(this, 8);

    m_pSet->Create(m_pObject->m_pSceneObject->m_pModelRef->GetModel());
    m_pList->Create(m_pSet, m_pObject->m_pSceneObject);
    m_pFilter->m_pList = m_pList;
    m_pObject->m_pSceneObject->m_TransformObject.SetMode(2);
    m_pObject->m_pSceneObject->m_TransformObject.SetMatrix(TMatrix44::IDENTITY);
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
    delete m_pFilter;
    if (m_pList)
        m_pList->Destruct(3);
    delete m_pSet;
    AModelManager::ms_pSingleton->DestroyInstance(m_pObject);
}

TClass ACameraCollisionEdge::ms_oClass("ACameraCollisionEdge", &TObject::ms_oClass, ACameraCollisionEdge::CreateTObject, ACameraCollisionEdge::CreateTObjectInPlace,
                       ACameraCollisionEdge::InitialiseClass, ACameraCollisionEdge::DeinitialiseClass, 0x10000,
                       sizeof(ACameraCollisionEdge), 4);

TMatrix44 g_mWorldToCollision;
