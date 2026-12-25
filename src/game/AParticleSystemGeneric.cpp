// Unit 0x7F22C4AC-0x7F22D138 (was game/AParticleSystemGeneric.cpp): the particle system
// (include/game/AParticleSystemGeneric.h): AParticleSystemCreateData, the
// "ParticleSystemType" effect type AParticleSystemType and the system,
// AParticleSystemGeneric.
#include <new>
// The original's .rodata has TRenderName.h's "" and "[ERROR]" message and
// TTextureFactory.h's two names after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AModelInstance.h"
#include "toshi/PPropertyReader.h"

// The particle manager's particle limit (game/AParticleManager.cpp sets it).
extern TINT g_iMaxParticlesPerEmitter __asm__("g_iMaxParticlesPerEmitter");

// Property names (game/APooledStrings.cpp).
extern TPString8 g_strName; // "Name"
extern TPString8 g_strAParticleSystemGeneric; // "AParticleSystemGeneric"
extern TPString8 g_strNumToPool; // "NumToPool"
extern TPString8 g_strEmitterType; // "EmitterType"

TDEFINE_CLASS_NORUNTIME(AParticleSystemCreateData, TObject, 0x10000, 1);
TDEFINE_CLASS(AParticleSystemType, TObject, 0x10000, 16);
TDEFINE_CLASS(AParticleSystemGeneric, TObject, 0x10000, 16);

AParticleSystemCreateData::AParticleSystemCreateData(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection,
                                                     TINT a_bStart)
{
    m_vPosition = a_rcPosition;
    m_vDirection = a_rcDirection;
    m_bStart = a_bStart;
}

AParticleSystemCreateData::~AParticleSystemCreateData()
{
}

AParticleSystemType::AParticleSystemType()
    : m_iUnk18(0), m_iNumSystems(0), m_iNumToPool(0)
{
}

AParticleSystemType::~AParticleSystemType()
{
}

void AParticleSystemType::Create(const PProperties *a_pProperties)
{
    a_pProperties->GetRequiredPropertyValue(m_strName, g_strName);
    // An empty string first, then the assignment (TPString8(TNULL) ends a
    // CSE block, so the copy keeps its pointer in a register).
    TPString8 strClass(TNULL);
    strClass = g_strAParticleSystemGeneric;
    a_pProperties->GetOptionalPropertyValue(m_iNumToPool, g_strNumToPool);
    m_pSystemClass = TClass::Find(strClass.GetString(), &AParticleSystemGeneric::ms_oClass);
    TQList<PProperty> &rList = const_cast<TQList<PProperty> &>(a_pProperties->m_llProperties);
    TQList<PProperty>::Iterator it = rList.Begin();
    // The end goes through the property pointer each time (rList.End() is
    // 6 instructions off).
    while (it != const_cast<PProperties *>(a_pProperties)->m_llProperties.End()) {
        if (it->m_oName.m_strName.GetPtr() == g_strEmitterType.GetPtr()) {
            CreateEmitterType(it->m_oValue.GetProperties());
            break;
        }
        ++it;
    }
}

void AParticleSystemType::AddSystem(AParticleSystemGeneric *a_pSystem)
{
    m_iNumSystems++;
}

void AParticleSystemType::CreateEmitterType(const PProperties *a_pProperties)
{
    m_oEmitterType.Create(a_pProperties);
}

AParticleSystemGeneric::AParticleSystemGeneric()
    : m_pOwner(TNULL),
      m_pType(TNULL),
      m_pEmitter(TNULL),
      m_bRunning(TFALSE),
      m_bPooled(TFALSE),
      m_bFinished(TFALSE),
      m_pModel(TNULL),
      m_iBone(-1),
      m_bFollowPosition(TFALSE),
      m_bFollowDirection(TFALSE),
      m_iUnk190(0)
{
}

AParticleSystemGeneric::~AParticleSystemGeneric()
{
}

void AParticleSystemGeneric::SetOwner(void *a_pOwner)
{
    m_pOwner = a_pOwner;
}

void AParticleSystemGeneric::Init(AParticleSystemCreateData *a_pData)
{
    m_vPosition = a_pData->m_vPosition;
    m_vDirection = a_pData->m_vDirection;

    const TClass *pClass = m_pType->m_oEmitterType.m_pEmitterClass;
    if (pClass == &AParticleEmitterSprite::ms_oClass)
        m_pEmitter = &m_oSpriteEmitter;
    else if (pClass == &AParticleEmitterQuad::ms_oClass)
        m_pEmitter = &m_oQuadEmitter;
    else if (pClass == &AParticleEmitterMesh::ms_oClass)
        m_pEmitter = &m_oMeshEmitter;

    m_oEmitterData.Reset();
    TINT iLimit = g_iMaxParticlesPerEmitter; // the particles each emitter may use
    AParticleEmitter *pEmitter = m_pEmitter;
    pEmitter->m_pData = &m_oEmitterData;
    pEmitter->m_pData->m_iLimit = iLimit / pEmitter->GetEmitterType();
    m_pEmitter->m_pData->m_pType = &m_pType->m_oEmitterType;
    m_pEmitter->m_pData->m_pSystem = this;
    m_pEmitter->InitEmission();

    m_bPooled = m_pType->m_iNumToPool > 0;
    m_bRunning = TFALSE;
    m_bFinished = TFALSE;
    m_pModel = TNULL;
    m_iBone = -1;
    m_bFollowPosition = TFALSE;
    m_bFollowDirection = TFALSE;
    m_iUnk190 = 0;
}

void AParticleSystemGeneric::Start()
{
    m_bRunning = TTRUE;
}

void AParticleSystemGeneric::Stop()
{
    if (m_pEmitter)
        m_pEmitter->ReturnAllParticles();
    m_bRunning = TFALSE;
}

void AParticleSystemGeneric::Reset()
{
    if (m_pEmitter)
        m_pEmitter->ReturnAllParticles();
    m_bRunning = TFALSE;
}

void AParticleSystemGeneric::Update(TFLOAT a_fDeltaTime)
{
    if (m_bRunning) {
        if (m_pModel) {
            TMatrix44 oMatrix;
            m_pModel->GetBoneMatrix(m_iBone, oMatrix);
            if (m_bFollowPosition == TTRUE)
                oMatrix.GetTranslation(m_vPosition);
            if (m_bFollowDirection == TTRUE)
                oMatrix.GetBasisVector4(BASISVECTOR_RIGHT, m_vDirection);
        }
        m_bFinished = TTRUE;
        if (m_bFollowDirection == TTRUE)
            m_pEmitter->m_pData->m_vVelocity = m_vDirection;
        m_pEmitter->Update(a_fDeltaTime);
        if (!m_pEmitter->IsFinished())
            m_bFinished = TFALSE;
        if (m_bFinished == TTRUE)
            Stop();
    }
}

void AParticleSystemGeneric::Render()
{
    if (m_bRunning)
        m_pEmitter->Render();
}

void AParticleSystemGeneric::Restart(AParticleSystemCreateData &a_rData)
{
    if (m_bRunning == TTRUE)
        Stop();
    m_vPosition = a_rData.m_vPosition;
    m_vDirection = a_rData.m_vDirection;
    m_pEmitter->Restart(&a_rData);
    if (a_rData.m_bStart == TTRUE)
        Start();
    m_bFinished = TFALSE;
    m_pModel = TNULL;
    m_iBone = -1;
    m_bFollowPosition = TFALSE;
    m_bFollowDirection = TFALSE;
    m_iUnk190 = 0;
}

AParticleEmitter *AParticleSystemGeneric::GetEmitter(const TPString8 &a_rName)
{
    return m_pEmitter;
}

TBOOL AParticleSystemGeneric::AttachToBone(AModelInstance *a_pModel, TINT a_iBone, TBOOL a_bPosition,
                                          TBOOL a_bDirection)
{
    m_pModel = a_pModel;
    m_iBone = a_iBone;
    m_bFollowPosition = a_bPosition;
    m_bFollowDirection = a_bDirection;
    TMatrix44 oMatrix;
    a_pModel->GetBoneMatrix(a_iBone, oMatrix);
    if (m_bFollowPosition == TTRUE)
        oMatrix.GetTranslation(m_vPosition);
    if (m_bFollowDirection == TTRUE)
        oMatrix.GetBasisVector4(BASISVECTOR_RIGHT, m_vDirection);
    return TTRUE;
}

void AParticleSystemGeneric::StopEmitting(TINT a_iUnk1, TINT a_iUnk2)
{
    m_pEmitter->m_pData->m_iStopEmitting = a_iUnk1;
    if (a_iUnk1 == 0) {
        m_iUnk190 = a_iUnk2;
        if (a_iUnk2 == 1)
            m_pEmitter->m_pData->m_iEndTrail = a_iUnk2;
    }
}

void AParticleSystemGeneric::Kill()
{
    m_pEmitter->m_pData->m_iKilled = 1;
}
