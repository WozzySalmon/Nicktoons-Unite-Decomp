#ifndef GAME_ASKYDOME_H
#define GAME_ASKYDOME_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

class TResource;
class TShader;
class TTRB;

// The sky file's "Main" record: two texture names, the dome's two sizes,
// its rows and columns and eight packed colours.
class ASkyDomeFile {
public:
    const TCHAR *m_szName0; // 0x0
    const TCHAR *m_szName1; // 0x4
    TFLOAT m_fDomeRadius;        // 0x8
    TFLOAT m_fDomeHeight;        // 0xC
    TUINT8 m_ucColumns;       // 0x10: columns
    TUINT8 m_ucRows;       // 0x11: rows
    TUINT8 m_aucColours[8][4]; // 0x12
};
class ASysMaterial;
class AT2TextureNode;

// The sky (0x1B0 bytes) the render manager (ARenderer) owns at 0x4C; its
// four texture names are "data/sky/skysunny.ppm", "skylrain.ppm",
// "skyhrain.ppm" and "skyheat.ppm". vtable at 0x1A8. The constructor is
// ASkyDome::ASkyDome and the destructor ASkyDome::~ASkyDome (game/ARenderer.cpp); the
// object is 8-aligned (its size is 0x1B0).
class ASkyDome {
public:
    ASkyDome();
    void FreeResources();
    TBOOL Update(TFLOAT a_fDeltaTime);
    // a_fUnk is never read (the draw passes 1.0f).
    void FillDome(const TVector4 *a_pRow0, const TVector4 *a_pRow1, const TVector4 *a_pRow2,
                     const TVector4 *a_pRow3, TFLOAT a_fUnk, TINT a_iMaterial);
    void SetSkyMaterial(TINT a_iMaterial);
    void Render();
    void CreateSecondMesh();
    void CreateDomeMesh();
    void StartBlend(TFLOAT a_fTime, const TMatrix44 *a_pTarget0, const TMatrix44 *a_pTarget1, TINT a_iState);
    void Init(const TCHAR *a_szPath);

    TINT m_iNumResources; // the number of resources in m_ppResources
    TINT m_iNumLayers;
    TINT m_iRows;
    TINT m_iColumns;
    TFLOAT m_fHeight;
    TFLOAT m_fRadius;
    TINT m_iPreviousMaterial;
    TINT m_iMaterial;
    TMatrix44 m_oTopFrom;  // 0x20: every element 0.0f at first
    TMatrix44 m_oBottomFrom;  // 0x60: a copy of 0x20
    TMatrix44 m_oTopTo;  // 0xA0: a copy of 0x60
    TMatrix44 m_oBottomTo;  // 0xE0: a copy of 0xA0
    TResource **m_ppResources; // 0x120: m_iNumResources resources, freed in the destructor
    TResource *m_pMesh;
    ASysMaterial *m_pMaterial;
    ASysMaterial *m_apMaterials[4];
    AT2TextureNode *m_apTextureLibraries[4]; // reference counted
    class TTextureResourceHAL *m_apTextures[4];
    TString8 m_astrSky[4]; // 0x15C
    TVector3 *m_pVertices; // 0x18C: the dome's vertices (rows * columns, 0xC bytes each)
    TFLOAT m_fBlendDuration;
    TFLOAT m_fBlendTime;
    TINT m_iBlending;
    TINT m_iBlendStarted;
    TTRB *m_pTRB;
    ASkyDomeFile *m_pSkyData; // 0x1A4: the "Main" symbol of the sky file
    virtual ~ASkyDome();
} __attribute__((aligned(8)));

#endif
