#ifndef GAME_AENTITYPARAMS_H
#define GAME_AENTITYPARAMS_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The property list passed to the world entities' slot 34 (ProcessParams).
// Its float getter takes the property name as a plain C string (AEntityParams::GetFloat
// compares it case-insensitively), so it is not PProperties.
class TPString8;
class AEntityParamList;

class AEntityParams {
public:
    TBOOL GetValue(TFLOAT &a_rValue, const char *a_pName) const;
    // Each writes the value of the property a_pName to a_rValue (an int and
    // a flag: AMusicTrigger reads "Music" and "PlayImmediately" with them).
    TBOOL GetValue(TINT &a_rValue, const char *a_pName) const;
    TBOOL GetIntAsBool(TBOOL &a_rValue, const char *a_pName) const;
    // Reads an integer property ("Counter" in ATriggerCounter).
    TBOOL GetInt(TINT &a_rValue, const char *a_pName) const;
    TBOOL GetFloat(TFLOAT &a_rValue, const char *a_pName) const;
    // Finds a string property of a_pName and writes it to a_rValue.
    TBOOL GetString(const char *&a_rValue, const char *a_pName) const;
    // Writes the value of the property a_pName to a_rValue (ATeleporterHelper
    // reads entity names with it).
    TBOOL GetValue(const char *&a_rValue, const char *a_pName) const;
    // Fills a vector from four named floats.
    TBOOL GetVector(TVector4 &a_rValue, const char *a_pName) const;
    TBOOL GetValue(TVector4 &a_rValue, const char *a_pName) const;
    // Copies the vector of a four-float property (AParticleEffectTrigger's
    // "AABBDimensions") into a_rValue; returns whether it was found.
    // Finds a property by name; entries are 0x14 bytes each.
    class AEntityParam *FindParam(const char *a_pName) const;
    TBOOL GetString(TPString8 &a_rString, const char *a_pName) const;
    // Looks up a pooled-string property by name (AEntityParams::GetString).
    TBOOL GetValue(TPString8 &a_rValue, const TCHAR *a_pName) const;
    TBOOL GetFlag(TINT &a_rValue, const char *a_pName) const;
    // Returns the list behind a type-8 property.
    AEntityParamList *GetList() const;
    // These three read an int, a TBOOL and a byte out of a property entry.
    TBOOL GetBool(TBOOL &a_rValue, const char *a_pName) const;

    // Inline tests (ANTEntityManager's level loader builds each TBOOL with
    // a branch before testing it).
    TBOOL HasProperties() const { return m_iCount > 0; }
    TBOOL HasMatrix() const { return m_pMatrix != TNULL; }
    TBOOL HasVector() const { return m_pVector != TNULL; }

    // The type-8 entries returned by GetList are property lists with a
    // class name at 0, a matrix at 0xC and a vector at 0x10.
    const char *m_szClassName; // 0x0
    TINT m_iCount;              // 0x4
    void *m_pEntries;             // 0x8
    TMatrix44 *m_pMatrix;      // 0xC
    TVector4 *m_pVector;       // 0x10
};

// One entry returned by AEntityParams::FindParam. Type 7 holds an array of
// string pointers at 0x10, counted at 0xC; the other types hold one string.
class AEntityParam {
public:
    TUINT8 m_aUnk00[0x8];
    TINT m_iType;
    TINT m_iCount;
    const char **m_pNames;
};

// GetCollisionMask maps one collision group name to its bit mask; it is called
// with a plain C string. g_uiSolidCollisionFlags in .sdata2 holds the default mask, 7.
extern const TINT g_uiSolidCollisionFlags;
TINT GetCollisionMask(const char *a_szName);

#endif
