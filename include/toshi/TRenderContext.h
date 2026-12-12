#ifndef TOSHI_TRENDERCONTEXT_H
#define TOSHI_TRENDERCONTEXT_H

#include "toshi/TMatrix44.h"
#include "toshi/TPlane.h"
#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

class TCameraObject;
class TRenderInterface;

// tanf, in the C library at the end of vmtext.bin.
extern "C" TFLOAT fn_7F3125F4(TFLOAT a_fValue);

// A bounding sphere (OpenBarnyard's TSphere: the origin and the radius).
struct TSphere {
    TSphere() {}
    // A whole-object copy: memberwise (OpenBarnyard's) copies the radius
    // through a float register, and game/Unk7F1ABBCC.cpp copies it as a word.
    TSphere(const TSphere &a_rOther) { *this = a_rOther; }
    TSphere(const TVector3 &a_rOrigin, TFLOAT a_fRadius) : m_Origin(a_rOrigin), m_fRadius(a_fRadius) {}
    TSphere(TFLOAT a_fOriginX, TFLOAT a_fOriginY, TFLOAT a_fOriginZ, TFLOAT a_fRadius)
        : m_Origin(a_fOriginX, a_fOriginY, a_fOriginZ), m_fRadius(a_fRadius)
    {}

    TVector3 m_Origin; // 0x0
    TFLOAT m_fRadius;  // 0xC
};

// The renderer's state for one view (0x3D0 bytes), as in OpenBarnyard's
// TRenderContext without the light IDs and the lighting bounds. The code is
// in src/toshi/TRenderContext.cpp; members other code uses keep the names it
// gave them.
class TRenderContext {
public:
    enum {
        FLAG_DIRTY = 1 << 0,
        FLAG_FOG = 1 << 1,
        FLAG_HAS_MODELWORLDMATRIX = 1 << 2,
        FLAG_HAS_VIEWWORLDMATRIX = 1 << 3,
        FLAG_UNK4 = 1 << 4,
        FLAG_UNK5 = 1 << 5,
        FLAG_HAS_WORLDPLANES = 1 << 6,
        FLAG_HAS_GUARDWORLDPLANES = 1 << 7,
        FLAG_DIRTY_WORLDMODELMATRIX = 1 << 8,
        FLAG_DIRTY_VIEWMODELMATRIX = 1 << 9,
    };

    enum { NUM_PLANES = 6 };

    struct VIEWPORTPARAMS {
        // As OpenToshi's PROJECTIONPARAMS::Set. AGUIDisplayContext's
        // BeginScene only matches when it fills its viewport through it.
        void Set(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight, TFLOAT a_fMinZ, TFLOAT a_fMaxZ)
        {
            fX = a_fX;
            fY = a_fY;
            fWidth = a_fWidth;
            fHeight = a_fHeight;
            fMinZ = a_fMinZ;
            fMaxZ = a_fMaxZ;
        }

        TFLOAT fX;      // 0x0
        TFLOAT fY;      // 0x4
        TFLOAT fWidth;  // 0x8
        TFLOAT fHeight; // 0xC
        TFLOAT fMinZ;   // 0x10
        TFLOAT fMaxZ;   // 0x14
    };

    struct PROJECTIONPARAMS {
        // Out of line in OpenBarnyard; inline here (the constructor has it).
        // The order of the statements gives the original's registers and
        // stores: the tangent first, then the halves.
        void SetFromFOV(TFLOAT a_fViewportWidth, TFLOAT a_fViewportHeight, TFLOAT a_fFOV, TFLOAT a_fNearPlane,
                        TFLOAT a_fFarPlane)
        {
            TFLOAT fTan = fn_7F3125F4(a_fFOV * 0.5f);
            TFLOAT fHalfWidth = a_fViewportWidth * 0.5f;
            TFLOAT fHalfHeight = a_fViewportHeight * 0.5f;
            TFLOAT fProj = fHalfHeight / fTan;
            m_Centre.x = fHalfWidth;
            m_fFarClip = a_fFarPlane;
            m_fNearClip = a_fNearPlane;
            m_Proj.x = fProj;
            m_Proj.y = fProj;
            m_Centre.y = fHalfHeight;
        }

        // Two floats each, not TVector2s (OpenBarnyard's): a local
        // PROJECTIONPARAMS must not run TVector2's constructor, or GCC keeps
        // the local's address in a saved register (ABINKMoviePlayer's
        // BeginRender and AGUIDisplayContext's BeginScene only match
        // without it).
        struct FLOATPAIR {
            TFLOAT x;
            TFLOAT y;
        };

        FLOATPAIR m_Centre; // 0x0
        FLOATPAIR m_Proj;   // 0x8
        TFLOAT m_fNearClip; // 0x10
        TFLOAT m_fFarClip;  // 0x14
    };

    TRenderContext(TRenderInterface *a_pRenderer);
    virtual ~TRenderContext();
    virtual void SetModelViewMatrix(const TMatrix44 &a_rMatrix);
    virtual void SetWorldViewMatrix(const TMatrix44 &a_rMatrix);
    virtual void Update() = 0;

    const TMatrix44 &GetViewWorldMatrix();
    void SetViewportParameters(const VIEWPORTPARAMS &a_rParams);
    void SetProjectionParams(const PROJECTIONPARAMS &a_rParams);
    void SetCameraMode(TINT a_eMode);
    void SetFogDistance(TFLOAT a_fStart, TFLOAT a_fEnd);
    void SetDirty(TBOOL a_bDirty);
    TBOOL IsDirty() const;
    // The frustum planes in world space, and the same for the guard planes.
    const TPlane *GetWorldPlanes();
    const TPlane *GetUnkPlanes();
    void GetWorldPlanes(TPlane *a_pOutPlanes, TINT a_iNumPlanes);
    // < 0: outside, 0: inside every plane, > 0: the planes it crosses.
    static TINT CullSphereToFrustum(const TSphere &a_rSphere, const TPlane *a_pPlanes, TINT a_iClipFlags,
                                    TINT a_iClipFlagsMask);

    // GCC 2.95 emits every inline member function of a class with virtual
    // functions out of line in the file that defines the first of them, and
    // the original has no such copies: TRenderContext.cpp doesn't see these.
#ifndef TOSHI_TRENDERCONTEXT_CPP
    const VIEWPORTPARAMS &GetViewportParams() const { return m_oParams; }
    TFLOAT GetWidth() const { return m_oParams.fWidth; }
    TFLOAT GetHeight() const { return m_oParams.fHeight; }
    const PROJECTIONPARAMS &GetProjectionParams() const { return m_ProjParams; }
    // OpenBarnyard's SetAmbientColour; the other three are the lighting
    // values next to it (TLightingNode sets and restores all four).
    void SetAmbientColour(const TVector4 &a_rcColour) { m_AmbientColor = a_rcColour; }
    // OpenBarnyard's: the colour with w 0.0f.
    void SetAmbientColour(TFLOAT a_fRed, TFLOAT a_fGreen, TFLOAT a_fBlue)
    {
        m_AmbientColor.Set(a_fRed, a_fGreen, a_fBlue, 0.0f);
    }
    void SetUnk180(const TVector4 &a_rcValue) { m_vUnk180 = a_rcValue; }
    void SetUnk190(const TVector3 &a_rcValue) { m_vUnk190 = a_rcValue; }
    void SetUnk19C(const TVector2 &a_rcValue) { m_vUnk19C = a_rcValue; }
#endif

    TRenderInterface *m_pRenderer;            // 0x0
    TUINT32 m_eFlags;                         // 0x4
    TUINT32 m_uiClipFlags;                    // 0x8
    TINT m_iUnkClip;                          // 0xC: the guard flags
    TINT m_eCameraMode;                       // 0x10
    VIEWPORTPARAMS m_oParams;                 // 0x14
    PROJECTIONPARAMS m_ProjParams;            // 0x2C
    void *m_pCurrentSkeletonInstance;         // 0x44
    TUINT8 m_aUnk48[8];                       // 0x48
    TMatrix44 m_oModelViewMatrix;             // 0x50
    TMatrix44 m_oWorldViewMatrix;             // 0x90
    TMatrix44 m_oModelWorldMatrix;            // 0xD0
    TMatrix44 m_oViewWorldMatrix;             // 0x110
    TVector4 m_AmbientColor;                  // 0x150
    TVector4 m_FogColor;                      // 0x160
    TVector4 m_vUnk170;                       // 0x170: w is a distance fade
    TVector4 m_vUnk180;                       // 0x180
    TVector3 m_vUnk190;                       // 0x190
    TVector2 m_vUnk19C;                       // 0x19C: copied as a pair (TLightingNode)
    TFLOAT m_fFogDistanceStart;               // 0x1A4
    TFLOAT m_fFogDistanceEnd;                 // 0x1A8
    TUINT8 m_aUnk1AC[4];                      // 0x1AC
    TPlane m_aFrustumPlanes[NUM_PLANES];      // 0x1B0
    TPlane m_aWorldPlanes[NUM_PLANES];        // 0x210
    TPlane m_aGuardPlanes[NUM_PLANES];        // 0x270
    TPlane m_aGuardWorldPlanes[NUM_PLANES];   // 0x2D0
    TMatrix44 m_oWorldModelMatrix;            // 0x330
    TMatrix44 m_oViewModelMatrix;             // 0x370
    TFLOAT m_fUnk3B0;                         // 0x3B0: the alpha blend
    TFLOAT m_fUnk3B4;                         // 0x3B4: a distance fade
    TFLOAT m_fUnk3B8;                         // 0x3B8: the shade coefficient
    TBOOL m_bUnk3BC;                          // 0x3BC
    TCameraObject *m_pCamera;                 // 0x3C0
};

#endif
