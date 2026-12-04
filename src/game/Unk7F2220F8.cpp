#include <new>
#include "game/ARandom.h"
#include "game/TUnk7F2220F8.h"


extern "C" TFLOAT fn_7F312518(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F312390(TFLOAT a_fValue);

template <class T, class P>
TParticleBlockArray<T *> TParticlePageArray<T, P>::ms_oPool(10, 0);

// Makes the three arrays hold pages for m_uiCount particles; the count is cut
// to what the pool could supply.
inline void TUnk7F2220F8::AllocatePages()
{
    if (!m_oPositions.SetPageCount(m_oPositions.PagesFor(m_uiCount)))
        m_uiCount = m_oPositions.m_oPages.Size() << g_iPageShiftVec4;
    if (!m_oAges.SetPageCount(m_oAges.PagesFor(m_uiCount)))
        m_uiCount = m_oAges.m_oPages.Size() << g_iPageShiftFloat;
    if (!m_oColours.SetPageCount(m_oColours.PagesFor(m_uiCount)))
        m_uiCount = m_oColours.m_oPages.Size() << g_iPageShiftColour;
}

TUnk7F2220F8::TUnk7F2220F8()
{
    m_uiCount = 0;
    TUnk7F2220F8::Reset();
}

TUnk7F2220F8::~TUnk7F2220F8() {}


void TUnk7F2220F8::SetCount(TINT a_iCount)
{
    m_uiCount = a_iCount;
    AllocatePages();
    if (m_uiUnk2 > m_uiCount)
        m_uiUnk2 = m_uiCount;
}

// Places every particle on a spiral around the emitter.
TBOOL TUnk7F2220F8::Unk14()
{
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oPositions[i] = m_vUnk10;
        TFLOAT fIndex = i;
        m_oPositions[i].y -= fIndex;
        m_oPositions[i].x += fn_7F312518(fIndex);
        m_oPositions[i].z += fn_7F312390(fIndex);
        m_oAges[i] = 0.8f;
        TUINT uiColour = 0x7F7FE57F;
        m_oColours[i] = uiColour;
    }
    return TTRUE;
}


// Gives every particle a random age, the emitter position and a white colour.
void TUnk7F2220F8::Unk12()
{
    AllocatePages();
    TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oAges[i] = 1.0f - rRandom.GetFloat() * 0.3f;
        m_oPositions[i] = m_vUnk10;
        m_oColours[i] = -1;
    }
}

void TUnk7F2220F8::Reset()
{
    SetCount(0);
    m_uiUnk2 = 0;
    m_fUnk60 = 0.2f;
    m_fUnk64 = 10.0f;
    m_fUnk68 = 2.0f;
    m_iUnk20 = 0;
}

// Writes one quad per particle into the render batches.
void TUnk7F2220F8::Unk15()
{
    if (m_uiUnk2 == 0)
        return;
    TUINT uiBytesLeft = (m_uiUnk2 & 0x3FFF) << 2;
    TUINT i = 0;
    TINT iFrame = 0;
    TINT iDone = 0;
    do {
        TUnk7F221854Batch *pBatch = Unk7F21E884(g_pUnk7F221854View, uiBytesLeft, Unk7F2220B4(1), m_iUnk24);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        TINT iQuads = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iQuads == 0)
            return;
        if (iQuads + (TINT)i >= (TINT)m_uiUnk2) {
            iQuads = m_uiUnk2 - i;
            iDone = 1;
        }
        TINT iBytes = iQuads * 4;
        uiBytesLeft = (TUINT16)(uiBytesLeft - (TUINT16)iBytes);
        if (iQuads > 0) {
            TINT iVertex = 0, iVertex1 = 1, iVertex2 = 2, iVertex3 = 3;
            TINT iRemaining = iQuads;
            do {
                TINT iMode = m_iUnk20;
                switch (iMode) {
                case 0:
                    break;
                case 1:
                    if (!(m_oAges[i] <= 0.0f))
                        iFrame = (TUINT)(m_oAges[i] * 2.9f);
                    else
                        iFrame = 0;
                    break;
                case 2:
                    iFrame = i & 3;
                    break;
                case 3:
                    if (!(m_oAges[i] <= 0.0f))
                        iFrame = (TUINT)(m_oAges[i] * 15.9f);
                    else
                        iFrame = 0;
                    break;
                case 4: {
                    TFLOAT fOne = 1.0f;
                    TFLOAT fStep = (1.0f - m_oAges[i]) * 4.0f;
                    const TFLOAT *pMin = &fOne;
                    if (!(fOne <= fStep))
                        pMin = &fStep;
                    fStep = *pMin;
                    if (!(m_oAges[i] <= 0.0f))
                        iFrame = (TUINT)(fStep * 10.0f);
                    else
                        iFrame = 10;
                    break;
                }
                }
                GetFrameUVs(&pBatch->m_pUVs[iVertex1], &pBatch->m_pUVs[iVertex3], &pBatch->m_pUVs[iVertex], &pBatch->m_pUVs[iVertex2], iFrame, iMode);
                TUINT uiColour = m_oColours[i];
                pBatch->m_pColours[iVertex] = uiColour;
                pBatch->m_pColours[iVertex1] = uiColour;
                pBatch->m_pColours[iVertex2] = uiColour;
                pBatch->m_pColours[iVertex3] = uiColour;
                TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fUnk64 - m_fUnk68) + m_fUnk68;
                TVector4 vCorner0, vCorner1, vCorner2, vCorner3;
                vCorner0.Multiply(g_pUnk7F221854View->m_aCorners[0], fSize);
                vCorner1.Multiply(g_pUnk7F221854View->m_aCorners[2], fSize);
                vCorner2.Multiply(g_pUnk7F221854View->m_aCorners[1], fSize);
                vCorner3.Multiply(g_pUnk7F221854View->m_aCorners[3], fSize);
                TVector4 &rPos = m_oPositions[i];
                i++;
                pBatch->m_pPositions[iVertex].x = vCorner0.x + rPos.x;
                pBatch->m_pPositions[iVertex].y = vCorner0.y + rPos.y;
                pBatch->m_pPositions[iVertex].z = vCorner0.z + rPos.z;
                pBatch->m_pPositions[iVertex1].x = vCorner1.x + rPos.x;
                pBatch->m_pPositions[iVertex1].y = vCorner1.y + rPos.y;
                pBatch->m_pPositions[iVertex1].z = vCorner1.z + rPos.z;
                pBatch->m_pPositions[iVertex2].x = vCorner2.x + rPos.x;
                pBatch->m_pPositions[iVertex2].y = vCorner2.y + rPos.y;
                pBatch->m_pPositions[iVertex2].z = vCorner2.z + rPos.z;
                pBatch->m_pPositions[iVertex3].x = vCorner3.x + rPos.x;
                pBatch->m_pPositions[iVertex3].y = vCorner3.y + rPos.y;
                pBatch->m_pPositions[iVertex3].z = vCorner3.z + rPos.z;
                iVertex += 4;
                iVertex1 += 4;
                iVertex2 += 4;
                iVertex3 += 4;
            } while (--iRemaining != 0);
        }
        pBatch->Unk7F21BF6C(iBytes & 0xFFFC, pBatch->Unk7F21C12C(iQuads));
    } while (!iDone);
}

void TUnk7F2220F8::Unk7F2220E0(TFLOAT a_fA, TFLOAT a_fB)
{
    m_fUnk68 = a_fA;
    m_fUnk64 = a_fB;
}
