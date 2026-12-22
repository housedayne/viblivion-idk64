// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shadowlightshader_update_1x.cpp).
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HairShaderProperty.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSBound.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

extern void SetLightColorSlot(UInt16 ausSlot, NiColorA akValue);
extern void UpdateEntriesForPass(UInt16 ausPass);
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexture* ShadowLightShader::GetEnvMap(BSShaderProperty* apProp)
{
    UInt16 usSceneIndex = ((BSShaderPPLightingProperty*)apProp)->ulFlags >> 28;
    UInt8* pScene = (UInt8*)BSShaderManager::GetShadowSceneNode(usSceneIndex);
    if (pScene)
    {
        if (BSShaderManager::bDynamicWindowReflections)
            return ((ShadowSceneNode*)pScene)->pWindowReflectionEnvMap->GetTexture();
        return (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
    }
    return (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
}
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
// Binds the textures of one pass and adds it to the render list. Names unknown.
// Light position copied into the first light slot before the pass. Names unknown.
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
extern UInt32 GetGeometryShaderType(NiGeometry* apGeometry, bool abFaceGenModel, bool abSkipPreCache);
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// Sends the scaled colour of a lighting property to shader slot 0.
// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00848C40 XB1.2.1 0x82758388 PC1.2 0x00858070 PC1.1 0x008F3000 PC1.0 0x008F2DE0 XB1.0 ?.
void ShadowLightShader::AddEmitToAmbient(const NiMaterialProperty* apMat)
{
    NiColor kemit = apMat->GetEmittance();
    if (!(kemit == NiColor::BLACK))
    {
        if (BSShaderManager::bHDR)
        {
            kemit *= g_bHDRPassSelect ? HDRShader::fEmissiveHDRMultInterior : HDRShader::fEmissiveHDRMult;
        }
        NiColorA kambient = *(const NiColorA*)&BSShaderLightingProperty::pShaderLightConstants[0].r;
        kambient.r = kambient.r + kemit.r;
        kambient.g = kambient.g + kemit.g;
        kambient.b = kambient.b + kemit.b;
        if (!BSShaderManager::bHDR)
        {
            kambient.r = kambient.r < 1.0f ? kambient.r : 1.0f;
            kambient.g = kambient.g < 1.0f ? kambient.g : 1.0f;
            kambient.b = kambient.b < 1.0f ? kambient.b : 1.0f;
        }
        SetLightColorSlot(0, kambient);
    }
}

// Sends the HDR-scaled colour of a lighting property to shader slot 0x19.
// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00848DA0 XB1.2.1 0x827584E0 PC1.2 0x008581D0 PC1.1 0x008F3160 PC1.0 0x008F2F40 XB1.0 ?.
CPP_INLINE void ShadowLightShader::SetEmitConstant(const NiMaterialProperty* apMat)
{
    NiColor kemit = apMat->GetEmittance();
    if (BSShaderManager::bHDR)
        kemit *= g_bHDRPassSelect ? HDRShader::fEmissiveHDRMultInterior : HDRShader::fEmissiveHDRMult;
    NiColorA kemitconst;
    kemitconst.r = kemit.r;
    kemitconst.g = kemit.g;
    kemitconst.b = kemit.b;
    kemitconst.a = 1.0f;
    SetLightColorSlot(0x19, kemitconst);
}

// Sets the fog distance and fog colour shader slots.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848E50 XB1.2.1 0x827585A0 PC1.2 0x00858280 PC1.1 0x008F3200 PC1.0 0x008F2FE0 XB1.0 ?.
void ShadowLightShader::SetFogParameters(const BSFogProperty* apFog)
{
    if (apFog)
    {
        float fRange0 = apFog->Start;
        float fRange1 = apFog->End;
        if (fRange1 == 0.0f && fRange0 == 0.0f)
        {
            BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(500000.0f, 0.0f, 0.0f, 0.0f);
            BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA::BLACK;
        }
        else
        {
            NiColor kColor = apFog->GetFogColor();
            BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(fRange1, fRange1 - fRange0, 0.0f, 0.0f);
            BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA(kColor.r, kColor.g, kColor.b, 0.0f);
        }
    }
}

// Sets the stage clamp mode from the property.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00848FA0 XB1.2.1 0x82758320 PC1.2 0x008583D0 PC1.1 0x008F3360 PC1.0 0x008F3140 XB1.0 ?.
void ShadowLightShader::SetTextureMode(NiD3DTextureStage* apStage, BSShaderProperty* apProp)
{
    if (apStage && apProp && BSShaderAccumulator::bRenderingAlpha)
        apStage->SetClampMode(((BSShaderPPLightingProperty*)apProp)->GetClampNI());
}

// Returns the normal texture of a property or a default target.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00848FD0 XB1.2.1 0x82758808 PC1.2 0x00858400 PC1.1 0x008F3390 PC1.0 0x008F3170 XB1.0 ?.
NiTexture* ShadowLightShader::GetNormalMap(BSShaderProperty* apProp, UInt32 aiIndex)
{
    BSShaderPPLightingProperty* pProperty = (BSShaderPPLightingProperty*)apProp;
    if (pProperty->GetNormalTexture(aiIndex))
        return (NiTexture*)pProperty->GetNormalTexture(aiIndex);
    return (pProperty->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture;
}

// Updates the enable flags of the shared shader entries for a pass type.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00849020 XB1.2.1 ? PC1.2 0x00858450 PC1.1 0x008F33E0 PC1.0 0x008F31C0 XB1.0 ?.
void UpdateEntriesForPass(UInt16 ausPass)
{
    UInt16 usPass = ausPass;
    for (UInt32 i = 0; i < 27; ++i)
    {
        NiD3DShaderConstantMapEntry* pEntry = (NiD3DShaderConstantMapEntry*)(NiRefObject*)ShadowLightShader::pVertexConstantMapEntry[i];
        if (pEntry)
            pEntry->m_bActive = (g_auiPassKey[usPass] & (1 << (i + 1))) != 0;
    }
    for (SInt32 i = 0; i < 17; ++i)
    {
        NiD3DShaderConstantMapEntry* pEntry = (NiD3DShaderConstantMapEntry*)(NiRefObject*)ShadowLightShader::pPixelConstantMapEntry[i];
        if (pEntry)
            pEntry->m_bActive = (g_auiPassValue[usPass] & (1 << (i + 1))) != 0;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008490F0 XB1.2.1 0x827588F8 PC1.2 0x00858520 PC1.1 0x008F34B0 PC1.0 0x008F3290 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_OCCLUSION(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_OCCLUSION];
    if (apSkin)
        ppass->SetVertexShader(ShadowLightShader::pVertexShader[31]);
    else
        ppass->SetVertexShader(ShadowLightShader::pVertexShader[0]);
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849220 XB1.2.1 0x82758DC0 PC1.2 0x00858650 PC1.1 0x008F3600 PC1.0 0x008F33E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008492B0 XB1.2.1 0x827591B8 PC1.2 0x008586E0 PC1.1 0x008F3690 PC1.0 0x008F3470 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_G];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849440 XB1.2.1 ? PC1.2 0x00858870 PC1.1 0x008F3810 PC1.0 0x008F35F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_At(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_At];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849550 XB1.2.1 ? PC1.2 0x00858980 PC1.1 0x008F3910 PC1.0 0x008F36F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_GAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_GAt];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008496E0 XB1.2.1 ? PC1.2 0x00858B10 PC1.1 0x008F3A90 PC1.0 0x008F3870 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_S];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849770 XB1.2.1 ? PC1.2 0x00858BA0 PC1.1 0x008F3B20 PC1.0 0x008F3900 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_SG];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849900 XB1.2.1 ? PC1.2 0x00858D30 PC1.1 0x008F3CA0 PC1.0 0x008F3A80 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_SAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_SAt];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849A10 XB1.2.1 ? PC1.2 0x00858E40 PC1.1 0x008F3DA0 PC1.0 0x008F3B80 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBIENT_SGAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBIENT_SGAt];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849BA0 XB1.2.1 ? PC1.2 0x00858FD0 PC1.1 0x008F3F20 PC1.0 0x008F3D00 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849D60 XB1.2.1 ? PC1.2 0x00859190 PC1.1 0x008F40C0 PC1.0 0x008F3EA0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_Vc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_Vc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00849F20 XB1.2.1 ? PC1.2 0x00859350 PC1.1 0x008F4260 PC1.0 0x008F4040 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_F(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_F];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084A100 XB1.2.1 ? PC1.2 0x00859530 PC1.1 0x008F4410 PC1.0 0x008F41F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084A2E0 XB1.2.1 ? PC1.2 0x00859710 PC1.1 0x008F45C0 PC1.0 0x008F43A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_G];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)(((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        ? ((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        : ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture));
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084A510 XB1.2.1 ? PC1.2 0x00859940 PC1.1 0x008F47C0 PC1.0 0x008F45A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_GVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_GVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)(((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        ? ((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        : ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture));
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084A740 XB1.2.1 ? PC1.2 0x00859B70 PC1.1 0x008F49C0 PC1.0 0x008F47A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FG];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084A980 XB1.2.1 ? PC1.2 0x00859DB0 PC1.1 0x008F4BD0 PC1.0 0x008F49B0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FGVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FGVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084ABC0 XB1.2.1 ? PC1.2 0x00859FF0 PC1.1 0x008F4DE0 PC1.0 0x008F4BC0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_Fg];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084AE80 XB1.2.1 ? PC1.2 0x0085A2B0 PC1.1 0x008F5080 PC1.0 0x008F4E60 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_A];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084B040 XB1.2.1 ? PC1.2 0x0085A470 PC1.1 0x008F5220 PC1.0 0x008F5000 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_AVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_AVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084B200 XB1.2.1 ? PC1.2 0x0085A630 PC1.1 0x008F53C0 PC1.0 0x008F51A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084B3E0 XB1.2.1 ? PC1.2 0x0085A810 PC1.1 0x008F5570 PC1.0 0x008F5350 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FAVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084B5C0 XB1.2.1 ? PC1.2 0x0085A9F0 PC1.1 0x008F5720 PC1.0 0x008F5500 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_GA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_GA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)(((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        ? ((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        : ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture));
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084B7F0 XB1.2.1 ? PC1.2 0x0085AC20 PC1.1 0x008F5920 PC1.0 0x008F5700 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FgA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084BAB0 XB1.2.1 ? PC1.2 0x0085AEE0 PC1.1 0x008F5BC0 PC1.0 0x008F59A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FgA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084BD80 XB1.2.1 ? PC1.2 0x0085B1B0 PC1.1 0x008F5E70 PC1.0 0x008F5C50 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FGA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FGA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084BFC0 XB1.2.1 ? PC1.2 0x0085B3F0 PC1.1 0x008F6080 PC1.0 0x008F5E60 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FGAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FGAVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084C200 XB1.2.1 ? PC1.2 0x0085B630 PC1.1 0x008F6290 PC1.0 0x008F6070 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_S];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084C3C0 XB1.2.1 ? PC1.2 0x0085B7F0 PC1.1 0x008F6430 PC1.0 0x008F6210 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084C580 XB1.2.1 ? PC1.2 0x0085B9B0 PC1.1 0x008F65D0 PC1.0 0x008F63B0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SF(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SF];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084C760 XB1.2.1 ? PC1.2 0x0085BB90 PC1.1 0x008F6780 PC1.0 0x008F6560 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084C940 XB1.2.1 ? PC1.2 0x0085BD70 PC1.1 0x008F6930 PC1.0 0x008F6710 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SG];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)(((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        ? ((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        : ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture));
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084CB70 XB1.2.1 ? PC1.2 0x0085BFA0 PC1.1 0x008F6B30 PC1.0 0x008F6910 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFG];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084CDB0 XB1.2.1 ? PC1.2 0x0085C1E0 PC1.1 0x008F6D40 PC1.0 0x008F6B20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFGVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFGVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084CFF0 XB1.2.1 ? PC1.2 0x0085C420 PC1.1 0x008F6F50 PC1.0 0x008F6D30 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFg];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084D2B0 XB1.2.1 ? PC1.2 0x0085C6E0 PC1.1 0x008F71F0 PC1.0 0x008F6FD0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFFg];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084D580 XB1.2.1 ? PC1.2 0x0085C9B0 PC1.1 0x008F74A0 PC1.0 0x008F7280 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084D740 XB1.2.1 ? PC1.2 0x0085CB70 PC1.1 0x008F7640 PC1.0 0x008F7420 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SAVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084D900 XB1.2.1 ? PC1.2 0x0085CD30 PC1.1 0x008F77E0 PC1.0 0x008F75C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084DAE0 XB1.2.1 ? PC1.2 0x0085CF10 PC1.1 0x008F7990 PC1.0 0x008F7770 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFAVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084DCC0 XB1.2.1 ? PC1.2 0x0085D0F0 PC1.1 0x008F7B40 PC1.0 0x008F7920 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SGA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SGA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)(((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        ? ((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        : ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture));
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084DEF0 XB1.2.1 ? PC1.2 0x0085D320 PC1.1 0x008F7D40 PC1.0 0x008F7B20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SGAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SGAVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)(((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        ? ((BSShaderPPLightingProperty*)apBSSProp)->GetNormalTexture(0)
        : ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture));
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084E120 XB1.2.1 ? PC1.2 0x0085D550 PC1.1 0x008F7F40 PC1.0 0x008F7D20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFgA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084E3E0 XB1.2.1 ? PC1.2 0x0085D810 PC1.1 0x008F81E0 PC1.0 0x008F7FC0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFGA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFGA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084E620 XB1.2.1 ? PC1.2 0x0085DA50 PC1.1 0x008F83F0 PC1.0 0x008F81D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFGAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFGAVc];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084E860 XB1.2.1 ? PC1.2 0x0085DC90 PC1.1 0x008F8600 PC1.0 0x008F83E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFDIRANDPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    BSShaderLightingProperty::pShaderLightConstants[9] = BSShaderLightingProperty::pShaderLightConstants[10];
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFDIRANDPT];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084E9E0 XB1.2.1 ? PC1.2 0x0085DE10 PC1.1 0x008F8760 PC1.0 0x008F8540 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFDIRANDPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    BSShaderLightingProperty::pShaderLightConstants[9] = BSShaderLightingProperty::pShaderLightConstants[10];
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AMBDIFFDIRANDPT_S];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084EB60 XB1.2.1 ? PC1.2 0x0085DF90 PC1.1 0x008F88C0 PC1.0 0x008F86A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_DIFFUSEDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEDIR];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084EC90 XB1.2.1 ? PC1.2 0x0085E0C0 PC1.1 0x008F89F0 PC1.0 0x008F87D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_DIFFUSEPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084EDC0 XB1.2.1 ? PC1.2 0x0085E1F0 PC1.1 0x008F8B20 PC1.0 0x008F8900 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_DIFFUSEDIR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEDIR_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084EEF0 XB1.2.1 ? PC1.2 0x0085E320 PC1.1 0x008F8C50 PC1.0 0x008F8A30 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_DIFFUSEPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084F020 XB1.2.1 0x82758A00 PC1.2 0x0085E450 PC1.1 0x008F8D80 PC1.0 0x008F8B60 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXTURE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXTURE];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084F120 XB1.2.1 0x82758AD0 PC1.2 0x0085E550 PC1.1 0x008F8E70 PC1.0 0x008F8C50 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXTURE_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXTURE_Fg];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084F340 XB1.2.1 ? PC1.2 0x0085E770 PC1.1 0x008F9070 PC1.0 0x008F8E50 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXTURE_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXTURE_H];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084F4F0 XB1.2.1 0x82758A00 PC1.2 0x0085E920 PC1.1 0x008F9210 PC1.0 0x008F8FF0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXTURE_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXTURE_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084F5F0 XB1.2.1 0x82758E90 PC1.2 0x0085EA20 PC1.1 0x008F9300 PC1.0 0x008F90E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXTURE_Vc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXTURE_Vc];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084F6F0 XB1.2.1 0x82758F60 PC1.2 0x0085EB20 PC1.1 0x008F93F0 PC1.0 0x008F91D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXTURE_SVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXTURE_SVc];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084F7F0 XB1.2.1 ? PC1.2 0x0085EC20 PC1.1 0x008F94E0 PC1.0 0x008F92C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXTURE_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXTURE_SFg];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 1);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084FA10 XB1.2.1 0x82759030 PC1.2 0x0085EE40 PC1.1 0x008F96E0 PC1.0 0x008F94C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SPECULARDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SPECULARDIR];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084FB40 XB1.2.1 ? PC1.2 0x0085EF70 PC1.1 0x008F9810 PC1.0 0x008F95F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SPECULARPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SPECULARPT];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084FC70 XB1.2.1 ? PC1.2 0x0085F0A0 PC1.1 0x008F9940 PC1.0 0x008F9720 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SPECULARDIR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SPECULARDIR_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084FDA0 XB1.2.1 ? PC1.2 0x0085F1D0 PC1.1 0x008F9A70 PC1.0 0x008F9850 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SPECULARPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SPECULARPT_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0084FED0 XB1.2.1 ? PC1.2 0x0085F300 PC1.1 0x008F9BA0 PC1.0 0x008F9980 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_ENVMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ENVMAP];
    NiTexture* pShadow = GetEnvMap(apBSSProp);
    BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = pShadow;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008500A0 XB1.2.1 ? PC1.2 0x0085F4D0 PC1.1 0x008F9D60 PC1.0 0x008F9B40 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_ENVMAP_Vc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ENVMAP_Vc];
    NiTexture* pShadow = GetEnvMap(apBSSProp);
    BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = pShadow;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850270 XB1.2.1 ? PC1.2 0x0085F6A0 PC1.1 0x008F9F20 PC1.0 0x008F9D00 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_ENVMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ENVMAP_S];
    NiTexture* pShadow = GetEnvMap(apBSSProp);
    BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = pShadow;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850440 XB1.2.1 ? PC1.2 0x0085F870 PC1.1 0x008FA0E0 PC1.0 0x008F9EC0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_ENVMAP_SVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ENVMAP_SVc];
    NiTexture* pShadow = GetEnvMap(apBSSProp);
    BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, 0);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = pShadow;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850610 XB1.2.1 0x827592E8 PC1.2 0x0085FA40 PC1.1 0x008FA2A0 PC1.0 0x008FA080 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_FOG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_FOG];
    SetFogParameters((BSFogProperty*)pFog);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008506B0 XB1.2.1 ? PC1.2 0x0085FAE0 PC1.1 0x008FA330 PC1.0 0x008FA110 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_FOG_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_FOG_A];
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008507A0 XB1.2.1 0x82759388 PC1.2 0x0085FBD0 PC1.1 0x008FA410 PC1.0 0x008FA1F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_FOG_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_FOG_S];
    SetFogParameters((BSFogProperty*)pFog);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850840 XB1.2.1 ? PC1.2 0x0085FC70 PC1.1 0x008FA4A0 PC1.0 0x008FA280 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_FOG_SA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_FOG_SA];
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850930 XB1.2.1 ? PC1.2 0x0085FD60 PC1.1 0x008FA580 PC1.0 0x008FA360 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SELFILLUMALPHA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850A40 XB1.2.1 ? PC1.2 0x0085FE70 PC1.1 0x008FA680 PC1.0 0x008FA460 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SELFILLUMALPHA_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHA_S];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850B50 XB1.2.1 ? PC1.2 0x0085FF80 PC1.1 0x008FA780 PC1.0 0x008FA560 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SELFILLUMALPHABLOCK(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHABLOCK];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850BE0 XB1.2.1 ? PC1.2 0x00860010 PC1.1 0x008FA800 PC1.0 0x008FA5E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_SELFILLUMALPHABLOCK_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHABLOCK_S];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

#ifdef VIBLIVION
void LandParallaxPrepare(NiD3DPass* apPass, NiTexture* apDiffuse);   // ParallaxShader.cpp: terrain parallax
#endif

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850C70 XB1.2.1 0x82759428 PC1.2 0x008600A0 PC1.1 0x008FA880 PC1.0 0x008FA660 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_LANDAD(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LANDAD];
    SInt32 iIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(iIdx);
    SetTextureMode(pstage, apBSSProp);
#ifdef VIBLIVION
    LandParallaxPrepare(ppass, pstage->m_pkTexture);
#endif
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, iIdx);
    SetTextureMode(pstage, apBSSProp);
    {
        SInt32 iBase = 1 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        SInt32 iBase = 5 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00850F60 XB1.2.1 0x82759668 PC1.2 0x00860390 PC1.1 0x008FAB50 PC1.0 0x008FA930 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_LANDAD_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LANDAD_A];
    SInt32 iIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(iIdx);
    SetTextureMode(pstage, apBSSProp);
#ifdef VIBLIVION
    LandParallaxPrepare(ppass, pstage->m_pkTexture);
#endif
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, iIdx);
    SetTextureMode(pstage, apBSSProp);
    {
        SInt32 iBase = 1 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        SInt32 iBase = 5 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00851250 XB1.2.1 0x827598A8 PC1.2 0x00860680 PC1.1 0x008FAE20 PC1.0 0x008FAC00 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_LAND_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LAND_G];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    SInt32 iIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(iIdx);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(iIdx);
    SetTextureMode(pstage, apBSSProp);
    {
        SInt32 iBase = 1 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        SInt32 iBase = 5 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00851520 XB1.2.1 0x82759AF8 PC1.2 0x00860950 PC1.1 0x008FB0E0 PC1.0 0x008FAEC0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_LAND_GA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LAND_GA];
    NiMaterialProperty* pColor = apState->GetMaterial();
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    SInt32 iIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(iIdx);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(iIdx);
    SetTextureMode(pstage, apBSSProp);
    {
        SInt32 iBase = 1 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        SInt32 iBase = 5 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008517F0 XB1.2.1 ? PC1.2 0x00860C20 PC1.1 0x008FB3A0 PC1.0 0x008FB180 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_LANDDIFF(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LANDDIFF];
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    BSShaderPPLightingProperty* pLighting = (BSShaderPPLightingProperty*)apBSSProp;
    NiTexture* pNormal;
    if (pLighting->GetNormalTexture(uiIdx))
        pNormal = (NiTexture*)pLighting->GetNormalTexture(uiIdx);
    else if ((pLighting->ulFlags & 0x80) > 0)
        pNormal = g_spShaderGreyTexture;
    else
        pNormal = g_spShaderFlatNormalTexture;
    pstage->m_pkTexture = (NiTexture*)pNormal;
    SetTextureMode(pstage, apBSSProp);
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008519B0 XB1.2.1 ? PC1.2 0x00860DE0 PC1.1 0x008FB550 PC1.0 0x008FB330 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_LANDDIFF_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LANDDIFF_A];
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)GetNormalMap(apBSSProp, uiIdx);
    SetTextureMode(pstage, apBSSProp);
    {
        UInt32 uiBase = 1 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        UInt32 uiBase = 5 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Adds a hair texture-effect pass to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00851CA0 XB1.2.1 0x82759D48 PC1.2 0x008610D0 PC1.1 0x008FB820 PC1.0 0x008FB600 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXEFFECT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    BSShaderPPLightingProperty::TextureEffectData* pdata = ((BSShaderPPLightingProperty*)apBSSProp)->spTexEffectData;
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXEFFECT];
    if (pdata)
    {
        NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
        ((NiD3DTextureStage*)pstage)->SetTexture((NiTexture*)(ShadowLightShader::GetNormalMap(apBSSProp, 0)));
        ShadowLightShader::SetTextureMode(pstage, apBSSProp);
        pstage = ppass->m_kStages.GetAt(1);
        if (pdata->spTexture)
            pstage->SetTexture(pdata->spTexture);
        else
            pstage->SetTexture(g_spShaderWhiteTexture);
        pstage->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
        ShadowLightShader::SetTextureMode(pstage, apBSSProp);
        ppass->SetRenderState(D3DRS_SRCBLEND, pdata->eSrcBlendMode, false);
        ppass->SetRenderState(D3DRS_DESTBLEND, pdata->eDestBlendMode, false);
        ppass->SetRenderState(D3DRS_BLENDOP, pdata->eBlendOperation, true);
        ppass->SetRenderState(D3DRS_ZFUNC, pdata->eZTestFunction, false);
        UpdateTexEffectConstants(apGeometry, apBSSProp);
        {
            NiPointer<NiD3DPass> spPass = ppass;
            m_kPasses.SetAt(m_uiPassCount, spPass);
        }
        ++m_uiPassCount;
    }
}

// Adds a hair texture-effect pass to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00851E70 XB1.2.1 0x82759EF8 PC1.2 0x008612A0 PC1.1 0x008FBA30 PC1.0 0x008FB810 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_TEXEFFECT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    BSShaderPPLightingProperty::TextureEffectData* pdata = ((BSShaderPPLightingProperty*)apBSSProp)->spTexEffectData;
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_TEXEFFECT_S];
    if (pdata)
    {
        NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
        ((NiD3DTextureStage*)pstage)->SetTexture((NiTexture*)(ShadowLightShader::GetNormalMap(apBSSProp, 0)));
        ShadowLightShader::SetTextureMode(pstage, apBSSProp);
        pstage = ppass->m_kStages.GetAt(1);
        if (pdata->spTexture)
            pstage->SetTexture(pdata->spTexture);
        else
            pstage->SetTexture(g_spShaderWhiteTexture);
        ShadowLightShader::SetTextureMode(pstage, apBSSProp);
        ppass->SetRenderState(D3DRS_SRCBLEND, pdata->eSrcBlendMode, false);
        ppass->SetRenderState(D3DRS_DESTBLEND, pdata->eDestBlendMode, false);
        ppass->SetRenderState(D3DRS_BLENDOP, pdata->eBlendOperation, true);
        ppass->SetRenderState(D3DRS_ZFUNC, pdata->eZTestFunction, false);
        UpdateTexEffectConstants(apGeometry, apBSSProp);
        {
            NiPointer<NiD3DPass> spPass = ppass;
            m_kPasses.SetAt(m_uiPassCount, spPass);
        }
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00852030 XB1.2.1 0x8275A098 PC1.2 0x00861460 PC1.1 0x008FBC40 PC1.0 0x008FBA20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_BSSM_ZONLY(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ZONLY];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008520C0 XB1.2.1 0x8275A128 PC1.2 0x008614F0 PC1.1 0x008FBCC0 PC1.0 0x008FBAA0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_BSSM_ZONLY_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ZONLY_S];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_GFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SGFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_FGFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_AMBDIFFTEX_SFGFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
}

