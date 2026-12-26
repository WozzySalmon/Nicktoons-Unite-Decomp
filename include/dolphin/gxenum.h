#ifndef DOLPHIN_GXENUM_H
#define DOLPHIN_GXENUM_H

// The constants of GX, the GameCube's drawing library, with Nintendo's names for
// them. Only those that are near the ones the game uses. For C and C++.

// Yes and no
enum {
    GX_FALSE,
    GX_TRUE
};

// GXSetBlendMode: the way of mixing
enum {
    GX_BM_NONE,
    GX_BM_BLEND,
    GX_BM_LOGIC,
    GX_BM_SUBTRACT
};

// and its factors, for the new colour (source) and the one on the screen
enum {
    GX_BL_ZERO,
    GX_BL_ONE,
    GX_BL_SRCCLR,
    GX_BL_INVSRCCLR,
    GX_BL_SRCALPHA,
    GX_BL_INVSRCALPHA,
    GX_BL_DSTALPHA,
    GX_BL_INVDSTALPHA,
    GX_BL_DSTCLR = 2,
    GX_BL_INVDSTCLR
};

// and the operation of GX_BM_LOGIC
enum {
    GX_LO_CLEAR,
    GX_LO_AND,
    GX_LO_REVAND,
    GX_LO_COPY,
    GX_LO_INVAND,
    GX_LO_NOOP,
    GX_LO_XOR,
    GX_LO_OR,
    GX_LO_NOR,
    GX_LO_EQUIV,
    GX_LO_INV,
    GX_LO_REVOR,
    GX_LO_INVCOPY,
    GX_LO_INVOR,
    GX_LO_NAND,
    GX_LO_SET
};

// Comparisons
enum {
    GX_NEVER,
    GX_LESS,
    GX_EQUAL,
    GX_LEQUAL,
    GX_GREATER,
    GX_NEQUAL,
    GX_GEQUAL,
    GX_ALWAYS
};

// GXSetAlphaCompare: how its two comparisons are joined
enum {
    GX_AOP_AND,
    GX_AOP_OR,
    GX_AOP_XOR,
    GX_AOP_XNOR
};

// GXSetCullMode: the sides that are left out
enum {
    GX_CULL_NONE,
    GX_CULL_FRONT,
    GX_CULL_BACK,
    GX_CULL_ALL
};

// GXBegin: what is drawn
enum {
    GX_QUADS = 0x80,
    GX_TRIANGLES = 0x90,
    GX_TRIANGLESTRIP = 0x98,
    GX_TRIANGLEFAN = 0xa0,
    GX_LINES = 0xa8,
    GX_LINESTRIP = 0xb0,
    GX_POINTS = 0xb8
};

// The eight formats of a vertex
enum {
    GX_VTXFMT0,
    GX_VTXFMT1,
    GX_VTXFMT2,
    GX_VTXFMT3,
    GX_VTXFMT4,
    GX_VTXFMT5,
    GX_VTXFMT6,
    GX_VTXFMT7
};

// The parts of a vertex
enum {
    GX_VA_PNMTXIDX,
    GX_VA_TEX0MTXIDX,
    GX_VA_TEX1MTXIDX,
    GX_VA_TEX2MTXIDX,
    GX_VA_TEX3MTXIDX,
    GX_VA_TEX4MTXIDX,
    GX_VA_TEX5MTXIDX,
    GX_VA_TEX6MTXIDX,
    GX_VA_TEX7MTXIDX,
    GX_VA_POS,
    GX_VA_NRM,
    GX_VA_CLR0,
    GX_VA_CLR1,
    GX_VA_TEX0,
    GX_VA_TEX1,
    GX_VA_TEX2,
    GX_VA_TEX3,
    GX_VA_TEX4,
    GX_VA_TEX5,
    GX_VA_TEX6,
    GX_VA_TEX7
};

// GXSetVtxDesc: how a part is given
enum {
    GX_NONE,
    GX_DIRECT,
    GX_INDEX8,
    GX_INDEX16
};

// GXSetVtxAttrFmt: how many numbers a part has: of a position,
enum {
    GX_POS_XY,
    GX_POS_XYZ
};

// a normal,
enum {
    GX_NRM_XYZ,
    GX_NRM_NBT
};

// a colour
enum {
    GX_CLR_RGB,
    GX_CLR_RGBA
};

// and a texture coordinate
enum {
    GX_TEX_S,
    GX_TEX_ST
};

// and their type
enum {
    GX_U8,
    GX_S8,
    GX_U16,
    GX_S16,
    GX_F32
};

// or the type of a colour
enum {
    GX_RGB565,
    GX_RGB8,
    GX_RGBX8,
    GX_RGBA4,
    GX_RGBA6,
    GX_RGBA8
};

// The colour channels
enum {
    GX_COLOR0,
    GX_COLOR1,
    GX_ALPHA0,
    GX_ALPHA1,
    GX_COLOR0A0,
    GX_COLOR1A1,
    GX_COLOR_ZERO,
    GX_COLOR_NULL = 0xff
};

// GXSetChanCtrl: where a colour comes from: a register or the vertex
enum {
    GX_SRC_REG,
    GX_SRC_VTX
};

// its diffuse function
enum {
    GX_DF_NONE,
    GX_DF_SIGN,
    GX_DF_CLAMP
};

// and how light gets weaker
enum {
    GX_AF_SPEC,
    GX_AF_SPOT,
    GX_AF_NONE
};

// The lights
enum {
    GX_LIGHT_NULL,
    GX_LIGHT0,
    GX_LIGHT1,
    GX_LIGHT2 = 4,
    GX_LIGHT3 = 8,
    GX_LIGHT4 = 16,
    GX_LIGHT5 = 32,
    GX_LIGHT6 = 64,
    GX_LIGHT7 = 128
};

// The stages that mix colours and textures (TEV)
enum {
    GX_TEVSTAGE0,
    GX_TEVSTAGE1,
    GX_TEVSTAGE2,
    GX_TEVSTAGE3,
    GX_TEVSTAGE4,
    GX_TEVSTAGE5,
    GX_TEVSTAGE6,
    GX_TEVSTAGE7,
    GX_TEVSTAGE8,
    GX_TEVSTAGE9,
    GX_TEVSTAGE10,
    GX_TEVSTAGE11,
    GX_TEVSTAGE12,
    GX_TEVSTAGE13,
    GX_TEVSTAGE14,
    GX_TEVSTAGE15
};

// The texture coordinates
enum {
    GX_TEXCOORD0,
    GX_TEXCOORD1,
    GX_TEXCOORD2,
    GX_TEXCOORD3,
    GX_TEXCOORD4,
    GX_TEXCOORD5,
    GX_TEXCOORD6,
    GX_TEXCOORD7,
    GX_TEXCOORD_NULL = 0xff
};

// The textures
enum {
    GX_TEXMAP0,
    GX_TEXMAP1,
    GX_TEXMAP2,
    GX_TEXMAP3,
    GX_TEXMAP4,
    GX_TEXMAP5,
    GX_TEXMAP6,
    GX_TEXMAP7,
    GX_TEXMAP_NULL = 0xff
};

// GXSetTevOp
enum {
    GX_MODULATE,
    GX_DECAL,
    GX_BLEND,
    GX_REPLACE,
    GX_PASSCLR
};

// GXSetTevColorIn: the inputs of a stage
enum {
    GX_CC_CPREV,
    GX_CC_APREV,
    GX_CC_C0,
    GX_CC_A0,
    GX_CC_C1,
    GX_CC_A1,
    GX_CC_C2,
    GX_CC_A2,
    GX_CC_TEXC,
    GX_CC_TEXA,
    GX_CC_RASC,
    GX_CC_RASA,
    GX_CC_ONE,
    GX_CC_HALF,
    GX_CC_KONST,
    GX_CC_ZERO
};

// GXSetTevAlphaIn
enum {
    GX_CA_APREV,
    GX_CA_A0,
    GX_CA_A1,
    GX_CA_A2,
    GX_CA_TEXA,
    GX_CA_RASA,
    GX_CA_KONST,
    GX_CA_ZERO
};

// GXSetTevColorOp, GXSetTevAlphaOp: the operation,
enum {
    GX_TEV_ADD,
    GX_TEV_SUB
};

// what is added,
enum {
    GX_TB_ZERO,
    GX_TB_ADDHALF,
    GX_TB_SUBHALF
};

// the factor
enum {
    GX_CS_SCALE_1,
    GX_CS_SCALE_2,
    GX_CS_SCALE_4,
    GX_CS_DIVIDE_2
};

// and where the result goes
enum {
    GX_TEVPREV,
    GX_TEVREG0,
    GX_TEVREG1,
    GX_TEVREG2
};

// GXSetTevSwapMode: the tables that swap colours
enum {
    GX_TEV_SWAP0,
    GX_TEV_SWAP1,
    GX_TEV_SWAP2,
    GX_TEV_SWAP3
};

// and what is in them
enum {
    GX_CH_RED,
    GX_CH_GREEN,
    GX_CH_BLUE,
    GX_CH_ALPHA
};

// GXSetTexCoordGen2: how a texture coordinate is made,
enum {
    GX_TG_MTX3x4,
    GX_TG_MTX2x4,
    GX_TG_SRTG = 10
};

// from what,
enum {
    GX_TG_POS,
    GX_TG_NRM,
    GX_TG_BINRM,
    GX_TG_TANGENT,
    GX_TG_TEX0,
    GX_TG_TEX1,
    GX_TG_TEX2,
    GX_TG_TEX3,
    GX_TG_TEX4,
    GX_TG_TEX5,
    GX_TG_TEX6,
    GX_TG_TEX7,
    GX_TG_COLOR0 = 19,
    GX_TG_COLOR1
};

// with which matrix,
enum {
    GX_TEXMTX0 = 30,
    GX_TEXMTX1 = 33,
    GX_TEXMTX2 = 36,
    GX_TEXMTX3 = 39,
    GX_TEXMTX4 = 42,
    GX_TEXMTX5 = 45,
    GX_TEXMTX6 = 48,
    GX_TEXMTX7 = 51,
    GX_TEXMTX8 = 54,
    GX_TEXMTX9 = 57,
    GX_IDENTITY = 60
};

// and the one after it
enum {
    GX_PTIDENTITY = 125
};

// GXLoadTexMtxImm
enum {
    GX_MTX3x4,
    GX_MTX2x4
};

// The matrices of positions and normals
enum {
    GX_PNMTX0,
    GX_PNMTX1 = 3,
    GX_PNMTX2 = 6,
    GX_PNMTX3 = 9,
    GX_PNMTX4 = 12,
    GX_PNMTX5 = 15,
    GX_PNMTX6 = 18,
    GX_PNMTX7 = 21,
    GX_PNMTX8 = 24,
    GX_PNMTX9 = 27
};

// GXSetProjection
enum {
    GX_PERSPECTIVE,
    GX_ORTHOGRAPHIC
};

// The formats of textures: grey (I), with alpha (IA), colours, depths (Z) and indexed ones (C)
enum {
    GX_TF_I4,
    GX_TF_I8,
    GX_TF_IA4,
    GX_TF_IA8,
    GX_TF_RGB565,
    GX_TF_RGB5A3,
    GX_TF_RGBA8,
    GX_TF_C4 = 8,
    GX_TF_C8,
    GX_TF_C14X2,
    GX_TF_CMPR = 14,
    GX_TF_Z8 = 17,
    GX_TF_Z16 = 19,
    GX_TF_Z24X8 = 22
};

// and of their palettes
enum {
    GX_TL_IA8,
    GX_TL_RGB565,
    GX_TL_RGB5A3
};

// Where palettes are kept
enum {
    GX_TLUT0,
    GX_TLUT1,
    GX_TLUT2,
    GX_TLUT3
};

// GXInitTexObj: outside a texture
enum {
    GX_CLAMP,
    GX_REPEAT,
    GX_MIRROR
};

// and between its points
enum {
    GX_NEAR,
    GX_LINEAR,
    GX_NEAR_MIP_NEAR,
    GX_LIN_MIP_NEAR,
    GX_NEAR_MIP_LIN,
    GX_LIN_MIP_LIN
};

// GXSetFog
enum {
    GX_FOG_NONE,
    GX_FOG_PERSP_LIN = 2,
    GX_FOG_PERSP_EXP = 4,
    GX_FOG_PERSP_EXP2,
    GX_FOG_PERSP_REVEXP,
    GX_FOG_PERSP_REVEXP2,
    GX_FOG_ORTHO_LIN = 10
};

// GXSetPixelFmt
enum {
    GX_PF_RGB8_Z24,
    GX_PF_RGBA6_Z24,
    GX_PF_RGB565_Z16
};

// and the depth of GX_PF_RGB565_Z16
enum {
    GX_ZC_LINEAR,
    GX_ZC_NEAR,
    GX_ZC_MID,
    GX_ZC_FAR
};

// GXSetDispCopyGamma
enum {
    GX_GM_1_0,
    GX_GM_1_7,
    GX_GM_2_2
};

// GXInitTexObjLOD
enum {
    GX_ANISO_1,
    GX_ANISO_2,
    GX_ANISO_4
};

// GXInitTexCacheRegion: how large the region is
enum {
    GX_TEXCACHE_32K,
    GX_TEXCACHE_128K,
    GX_TEXCACHE_512K,
    GX_TEXCACHE_NONE
};

// GXSetClipMode
enum {
    GX_CLIP_ENABLE,
    GX_CLIP_DISABLE
};

// The largest depth
enum {
    GX_MAX_Z24 = 0xffffff
};

#endif
