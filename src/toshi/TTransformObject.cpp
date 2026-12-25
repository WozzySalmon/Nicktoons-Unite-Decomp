// Unit 0x7F2A73BC-0x7F2A7A04 (split from toshi/TTransformObject.cpp):
// TTransformObject (include/toshi/TTransformObject.h), as in OpenBarnyard
// with the constructor written through the setters.

#include <new>
#include "toshi/TTransformObject.h"
#include "toshi/TQuaternion.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderName.h"

// TQuaternion's identity (in toshi/TQuaternion.cpp).
extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

// The renderer's matrix stack.
static inline TMatrixStack &GetTransforms(TRenderInterface *a_pRender)
{
    return *(TMatrixStack *)((TUINT8 *)a_pRender + 0x190);
}

TTransformObject::TTransformObject()
{
    SetEulerOrder(2, 1, 0);
    SetMode(MODE_QUAT);
    SetQuat(g_oIdentityQuat);
    SetTranslate(TVector3::VEC_ZERO);
    m_vScale.Set(1.0f, 1.0f, 1.0f);
}

TTransformObject::~TTransformObject()
{
}

TINT TTransformObject::SetMode(TINT a_eMode)
{
    TINT eOldMode = m_eMode;
    m_eMode = a_eMode;
    return eOldMode;
}

void TTransformObject::SetEuler(const TVector3 &a_rcEuler)
{
    SetMode(MODE_EULER);
    *(TVector3 *)&m_Matrix = a_rcEuler;
}

void TTransformObject::SetQuat(const TQuaternion &a_rcQuat)
{
    SetMode(MODE_QUAT);
    *(TQuaternion *)&m_Matrix = a_rcQuat;
}

void TTransformObject::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    SetMode(MODE_MATRIX);
    m_Matrix = a_rcMatrix;
    m_vTranslation = *(const TVector3 *)&a_rcMatrix.m_f41;
}

void TTransformObject::SetTranslate(const TVector3 &a_rcTranslation)
{
    m_vTranslation = a_rcTranslation;
    if (m_eMode == MODE_MATRIX)
        *(TVector3 *)&m_Matrix.m_f41 = m_vTranslation;
}

void TTransformObject::SetEulerOrder(TINT a_eX, TINT a_eY, TINT a_eZ)
{
    m_aEulerOrder[0] = a_eX;
    m_aEulerOrder[1] = a_eY;
    m_aEulerOrder[2] = a_eZ;
}

void TTransformObject::GetLocalMatrixImp(TMatrix44 &a_rOutMatrix)
{
    if (m_eMode == MODE_QUAT) {
        a_rOutMatrix.SetFromQuaternion(*(TQuaternion *)&m_Matrix);
        *(TVector3 *)&a_rOutMatrix.m_f41 = GetTranslation();
        a_rOutMatrix.Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else if (m_eMode == MODE_EULER) {
        a_rOutMatrix.Identity();
        *(TVector3 *)&a_rOutMatrix.m_f41 = GetTranslation();
        for (TINT i = 0; i < 3; i++) {
            TUINT8 eAxis = m_aEulerOrder[i];
            if (eAxis == 0)
                a_rOutMatrix.RotateX(((TVector3 *)&m_Matrix)->x);
            else if (eAxis == 1)
                a_rOutMatrix.RotateY(((TVector3 *)&m_Matrix)->y);
            else if (eAxis == 2)
                a_rOutMatrix.RotateZ(((TVector3 *)&m_Matrix)->z);
        }
        a_rOutMatrix.Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else {
        a_rOutMatrix = m_Matrix;
    }
}

void TTransformObject::Push()
{
    TMatrixStack &rTransforms = GetTransforms(TRenderInterface::GetSingleton());
    TMatrix44 *pPrevTransform = &rTransforms.Top();
    rTransforms.PushNull();
    TMatrix44 *pPushTransform = &rTransforms.Top();

    if (m_eMode == MODE_QUAT) {
        pPushTransform->PushQuaternion(*(TQuaternion *)&m_Matrix, *pPrevTransform, m_vTranslation);
        pPushTransform->Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else if (m_eMode == MODE_EULER) {
        *pPushTransform = *pPrevTransform;
        TMatrix44::TransformVector(*(TVector3 *)&pPushTransform->m_f41, *pPushTransform, GetTranslation());
        for (TINT i = 0; i < 3; i++) {
            TUINT8 eAxis = m_aEulerOrder[i];
            if (eAxis == 0)
                pPushTransform->RotateX(((TVector3 *)&m_Matrix)->x);
            else if (eAxis == 1)
                pPushTransform->RotateY(((TVector3 *)&m_Matrix)->y);
            else if (eAxis == 2)
                pPushTransform->RotateZ(((TVector3 *)&m_Matrix)->z);
        }
        pPushTransform->Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else {
        pPushTransform->Multiply(*pPrevTransform, m_Matrix);
    }

    TRenderInterface::GetSingleton()->GetCurrentContext()->SetModelViewMatrix(rTransforms.Top());
}

void TTransformObject::Pop()
{
    TRenderInterface *pRender = TRenderInterface::GetSingleton();
    TMatrixStack &rTransforms = GetTransforms(pRender);
    rTransforms.Pop();
    pRender->GetCurrentContext()->SetModelViewMatrix(rTransforms.Top());
}

void TMatrixStack::PushNull()
{
    m_iTop++;
}
