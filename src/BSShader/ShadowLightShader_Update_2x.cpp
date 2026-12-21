// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shadowlightshader_update_2x.cpp).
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
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include <windows.h>

// Xbox 360 only: four fewer pixel shaders.

extern float g_fShaderSlotDefaultScale;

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

// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0083ABE0 XB1.2.1 0x8274F230 PC1.2 0x0084A010 PC1.1 0x008E58E0 PC1.0 0x008E56C0 XB1.0 ?.
void ShadowLightShader::UpdateTogglesConstant(NiGeometry* apGeometry, BSFogProperty* apFog, NiMaterialProperty* apMat)
{
    NiColorA ptoggle = NiColorA::BLACK;
    if (apGeometry->GetColors())
        ptoggle.r = 1.0f;
    if (apFog)
        ptoggle.g = 1.0f;
    if (apMat)
        ptoggle.b = apMat->GetShineness();
    else
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        ptoggle.b = g_fShaderSlotDefaultScale;
#else
        ptoggle.b = 30.0f; // 1.0/1.1 store the literal (mov [esp+0x10], 0x41F00000), no global read
#endif
    SetLightColorSlot(0x1F, ptoggle);
}

// Adds a texture-effect pass to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848950 XB1.2.1 0x82757FD0 PC1.2 0x00857D80 PC1.1 0x008F2C90 PC1.0 0x008F2A70 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_TEXEFFECT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    BSShaderPPLightingProperty::TextureEffectData* pData = ((BSShaderPPLightingProperty*)apBSSProp)->spTexEffectData;
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_2x_TEXEFFECT];
    if (pData)
    {

        NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
        ((NiD3DTextureStage*)pStage)->SetTexture((NiTexture*)(ShadowLightShader::GetNormalMap(apBSSProp, 0)));
        ShadowLightShader::SetTextureMode(pStage, apBSSProp);
        pStage = pPass->m_kStages.GetAt(1);
        if (pData->spTexture)
            pStage->SetTexture(pData->spTexture);
        else
            pStage->SetTexture(g_spShaderWhiteTexture);
        pStage->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
        ShadowLightShader::SetTextureMode(pStage, apBSSProp);
        pPass->SetRenderState(D3DRS_SRCBLEND, pData->eSrcBlendMode, false);
        pPass->SetRenderState(D3DRS_DESTBLEND, pData->eDestBlendMode, false);
        pPass->SetRenderState(D3DRS_BLENDOP, pData->eBlendOperation, true);
        pPass->SetRenderState(D3DRS_ZFUNC, pData->eZTestFunction, false);
        UpdateTexEffectConstants(apGeometry, apBSSProp);
        {
            NiPointer<NiD3DPass> spPass = pPass;
            m_kPasses.SetAt(m_uiPassCount, spPass);
        }
        ++m_uiPassCount;
    }
}

// Adds a texture-effect pass to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848AD0 XB1.2.1 0x82758180 PC1.2 0x00857F00 PC1.1 0x008F2E50 PC1.0 0x008F2C30 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_TEXEFFECT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    BSShaderPPLightingProperty::TextureEffectData* pData = ((BSShaderPPLightingProperty*)apBSSProp)->spTexEffectData;
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_2x_TEXEFFECT_S];
    if (pData)
    {

        NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
        ((NiD3DTextureStage*)pStage)->SetTexture((NiTexture*)(ShadowLightShader::GetNormalMap(apBSSProp, 0)));
        ShadowLightShader::SetTextureMode(pStage, apBSSProp);
        pStage = pPass->m_kStages.GetAt(1);
        if (pData->spTexture)
            pStage->SetTexture(pData->spTexture);
        else
            pStage->SetTexture(g_spShaderWhiteTexture);
        ShadowLightShader::SetTextureMode(pStage, apBSSProp);
        pPass->SetRenderState(D3DRS_SRCBLEND, pData->eSrcBlendMode, false);
        pPass->SetRenderState(D3DRS_DESTBLEND, pData->eDestBlendMode, false);
        pPass->SetRenderState(D3DRS_BLENDOP, pData->eBlendOperation, true);
        pPass->SetRenderState(D3DRS_ZFUNC, pData->eZTestFunction, false);
        UpdateTexEffectConstants(apGeometry, apBSSProp);
        {
            NiPointer<NiD3DPass> spPass = pPass;
            m_kPasses.SetAt(m_uiPassCount, spPass);
        }
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083AD30 XB1.2.1 0x8274F2E8 PC1.2 0x0084A160 PC1.1 0x008E5A40 PC1.0 0x008E5820 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

#ifdef VIBLIVION
SettingT<INISettingCollection> bLODSeamFix("bLODSeamFix:Display", true);

// Distant land textures end at their square's edge, but the clamp mode a square asks for is applied only while
// transparent geometry draws. Without it each edge blends with the opposite side of its own texture, which shows as
// lines between the squares. Found by slowpard (LOD Seams Be Gone). abLand: the pass that blends the distant textures
// into near land, whose own property doesn't ask for clamping.
static void ClampLODEdges(NiD3DPass* apPass, BSShaderPPLightingProperty* apProp, bool abLand)
{
    if (!bLODSeamFix.uValue.b)
        return;
    for (UInt32 i = 0; i < 2; i++)   // colour and normal map
    {
        NiD3DTextureStage* pstage = apPass->m_kStages.GetAt(i);
        if (!pstage || !pstage->m_pkTexture)
            continue;
        if (!abLand)
            pstage->SetClampMode(apProp->GetClampNI());
        else
        {
            // the pass is shared, so a texture that isn't distant land gets wrapping back
            NiSourceTexture* psource = NiDynamicCast(NiSourceTexture, (NiTexture*)pstage->m_pkTexture);
            const char* pname = psource ? (const char*)psource->GetPlatformSpecificFilename() : 0;
            bool bLOD = false;
            for (const char* p = pname; p && *p && !bLOD; p++)
                bLOD = !_strnicmp(p, "landscapelod", 12);
            if (bLOD)
                pstage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
            else if (!BSShaderAccumulator::bRenderingAlpha)
                pstage->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
        }
    }
}
#endif

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083AEB0 XB1.2.1 0x8274F408 PC1.2 0x0084A2E0 PC1.1 0x008E5BB0 PC1.0 0x008E5990 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_Mn(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    // GLOBAL PC1.2.1 0x00B4617C XB1.2.1 ? PC1.2 0x00BA1CFC PC1.1 0x00B6C230 PC1.0 0x00B52278 XB1.0 ?. Name src: inferred
    static float g_afTerrainNoiseOffset[4];
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_Mn];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
#ifdef VIBLIVION
    ClampLODEdges(ppass, (BSShaderPPLightingProperty*)apBSSProp, false);
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: terrain noise on stage 6; 1.0/1.1 set the normal map's mode
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spShaderTerrainNoiseTexture;
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
#else
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
#endif
    NiPoint3 geomcenter = ((NiAVObject*)apGeometry)->m_kWorld.m_Translate;
    float fX = 0.0f - geomcenter.x;
    float fY = 0.0f - geomcenter.y;
    *(NiColorA*)g_afTerrainNoiseOffset = NiColorA(fX, fY, 12288.0f, 12288.0f);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083B0F0 XB1.2.1 0x8274F5B0 PC1.2 0x0084A520 PC1.1 0x008E5DB0 PC1.0 0x008E5B90 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_G];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083B2E0 XB1.2.1 0x8274F708 PC1.2 0x0084A710 PC1.1 0x008E5F90 PC1.0 0x008E5D70 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_H];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083B4F0 XB1.2.1 0x8274F2E8 PC1.2 0x0084A920 PC1.1 0x008E6190 PC1.0 0x008E5F70 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_S];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083B670 XB1.2.1 ? PC1.2 0x0084AAA0 PC1.1 0x008E6300 PC1.0 0x008E60E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_SG];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083B860 XB1.2.1 ? PC1.2 0x0084AC90 PC1.1 0x008E64E0 PC1.0 0x008E62C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_SH];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083BA70 XB1.2.1 0x8274FC80 PC1.2 0x0084AEA0 PC1.1 0x008E66E0 PC1.0 0x008E64C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_Sbb(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_Sbb];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083BBF0 XB1.2.1 0x8274FDA0 PC1.2 0x0084B020 PC1.1 0x008E6850 PC1.0 0x008E6630 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_Shp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083BE10 XB1.2.1 0x8274FEF0 PC1.2 0x0084B240 PC1.1 0x008E6A60 PC1.0 0x008E6840 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_MnShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_MnShp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
#ifdef VIBLIVION
    ClampLODEdges(ppass, (BSShaderPPLightingProperty*)apBSSProp, false);
#endif
    pstage = ppass->m_kStages.GetAt(6);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: terrain noise replaces the canopy shadow stages
    pstage->m_pkTexture = (NiTexture*)g_spShaderTerrainNoiseTexture;
#else
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
#endif
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083BFE0 XB1.2.1 0x82750028 PC1.2 0x0084B410 PC1.1 0x008E6C70 PC1.0 0x008E6A50 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_GShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083C270 XB1.2.1 0x827501B0 PC1.2 0x0084B6A0 PC1.1 0x008E6EE0 PC1.0 0x008E6CC0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_HShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083C520 XB1.2.1 ? PC1.2 0x0084B950 PC1.1 0x008E7170 PC1.0 0x008E6F50 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_SShp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083C740 XB1.2.1 ? PC1.2 0x0084BB70 PC1.1 0x008E7380 PC1.0 0x008E7160 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_SGShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083C9D0 XB1.2.1 ? PC1.2 0x0084BE00 PC1.1 0x008E75F0 PC1.0 0x008E73D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT_SHShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083CC80 XB1.2.1 ? PC1.2 0x0084C0B0 PC1.1 0x008E7880 PC1.0 0x008E7660 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083CE00 XB1.2.1 0x8274F9A8 PC1.2 0x0084C230 PC1.1 0x008E79F0 PC1.0 0x008E77D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_G];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083CFF0 XB1.2.1 ? PC1.2 0x0084C420 PC1.1 0x008E7BD0 PC1.0 0x008E79B0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_H];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083D200 XB1.2.1 0x8274F2E8 PC1.2 0x0084C630 PC1.1 0x008E7DD0 PC1.0 0x008E7BB0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_S];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083D380 XB1.2.1 0x8274F5B0 PC1.2 0x0084C7B0 PC1.1 0x008E7F40 PC1.0 0x008E7D20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_SG];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083D570 XB1.2.1 0x82750638 PC1.2 0x0084C9A0 PC1.1 0x008E8120 PC1.0 0x008E7F00 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_SH];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083D780 XB1.2.1 0x8274FDA0 PC1.2 0x0084CBB0 PC1.1 0x008E8320 PC1.0 0x008E8100 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_Shp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083D9A0 XB1.2.1 0x82750908 PC1.2 0x0084CDD0 PC1.1 0x008E8530 PC1.0 0x008E8310 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_GShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083DC30 XB1.2.1 0x82750A60 PC1.2 0x0084D060 PC1.1 0x008E87A0 PC1.0 0x008E8580 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_HShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083DEE0 XB1.2.1 0x8274FDA0 PC1.2 0x0084D310 PC1.1 0x008E8A30 PC1.0 0x008E8810 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_SShp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083E100 XB1.2.1 0x82750D00 PC1.2 0x0084D530 PC1.1 0x008E8C40 PC1.0 0x008E8A20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_SGShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083E390 XB1.2.1 0x82750E58 PC1.2 0x0084D7C0 PC1.1 0x008E8EB0 PC1.0 0x008E8C90 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADT2_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADT2_SHShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083E640 XB1.2.1 0x82750FD8 PC1.2 0x0084DA70 PC1.1 0x008E9140 PC1.0 0x008E8F20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083E7C0 XB1.2.1 0x82751128 PC1.2 0x0084DBF0 PC1.1 0x008E92C0 PC1.0 0x008E90A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_G];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083E9B0 XB1.2.1 0x827512B0 PC1.2 0x0084DDE0 PC1.1 0x008E94A0 PC1.0 0x008E9280 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_H];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083EBC0 XB1.2.1 0x82751460 PC1.2 0x0084DFF0 PC1.1 0x008E96A0 PC1.0 0x008E9480 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_S];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083ED40 XB1.2.1 0x827515B0 PC1.2 0x0084E170 PC1.1 0x008E9820 PC1.0 0x008E9600 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_SG];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083EF30 XB1.2.1 0x82751738 PC1.2 0x0084E360 PC1.1 0x008E9A00 PC1.0 0x008E97E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_SH];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083F140 XB1.2.1 0x82752AE8 PC1.2 0x0084E570 PC1.1 0x008E9C00 PC1.0 0x008E99E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_Shp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083F360 XB1.2.1 0x82751A38 PC1.2 0x0084E790 PC1.1 0x008E9E10 PC1.0 0x008E9BF0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_GShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083F5F0 XB1.2.1 0x82751BC8 PC1.2 0x0084EA20 PC1.1 0x008EA080 PC1.0 0x008E9E60 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_HShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083F8A0 XB1.2.1 0x82752AE8 PC1.2 0x0084ECD0 PC1.1 0x008EA310 PC1.0 0x008EA0F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_SShp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083FAC0 XB1.2.1 0x82751EA8 PC1.2 0x0084EEF0 PC1.1 0x008EA520 PC1.0 0x008EA300 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_SGShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083FD50 XB1.2.1 0x82752028 PC1.2 0x0084F180 PC1.1 0x008EA790 PC1.0 0x008EA570 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS_SHShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840000 XB1.2.1 0x827521E8 PC1.2 0x0084F430 PC1.1 0x008EAA20 PC1.0 0x008EA800 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840180 XB1.2.1 0x82752368 PC1.2 0x0084F5B0 PC1.1 0x008EABA0 PC1.0 0x008EA980 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_G];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840370 XB1.2.1 ? PC1.2 0x0084F7A0 PC1.1 0x008EAD80 PC1.0 0x008EAB60 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_H];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840580 XB1.2.1 0x82752528 PC1.2 0x0084F9B0 PC1.1 0x008EAF80 PC1.0 0x008EAD60 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_S];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840700 XB1.2.1 0x82752678 PC1.2 0x0084FB30 PC1.1 0x008EB100 PC1.0 0x008EAEE0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_SG];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008408F0 XB1.2.1 0x82752808 PC1.2 0x0084FD20 PC1.1 0x008EB2E0 PC1.0 0x008EB0C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_SH];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840B00 XB1.2.1 0x82752AE8 PC1.2 0x0084FF30 PC1.1 0x008EB4E0 PC1.0 0x008EB2C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_Shp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840D20 XB1.2.1 0x82752AE8 PC1.2 0x00850150 PC1.1 0x008EB6F0 PC1.0 0x008EB4D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_GShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00840FB0 XB1.2.1 0x82752C38 PC1.2 0x008503E0 PC1.1 0x008EB960 PC1.0 0x008EB740 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_HShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00841260 XB1.2.1 0x82752DC0 PC1.2 0x00850690 PC1.1 0x008EBBF0 PC1.0 0x008EB9D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_SShp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00841480 XB1.2.1 0x82752F10 PC1.2 0x008508B0 PC1.1 0x008EBE00 PC1.0 0x008EBBE0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_SGShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00841710 XB1.2.1 ? PC1.2 0x00850B40 PC1.1 0x008EC070 PC1.0 0x008EBE50 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ADTS2_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_ADTS2_SHShp];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    BSShaderLightingProperty::pShaderLightConstants[25] = ((BSShaderPPLightingProperty*)apBSSProp)->pHairTintColor;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(1);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008419C0 XB1.2.1 0x82753098 PC1.2 0x00850DF0 PC1.1 0x008EC300 PC1.0 0x008EC0E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00841B40 XB1.2.1 0x827531B8 PC1.2 0x00850F70 PC1.1 0x008EC470 PC1.0 0x008EC250 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2_G];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00841D30 XB1.2.1 0x82753310 PC1.2 0x00851160 PC1.1 0x008EC650 PC1.0 0x008EC430 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2_S];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00841EB0 XB1.2.1 0x82753430 PC1.2 0x008512E0 PC1.1 0x008EC7C0 PC1.0 0x008EC5A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2_SG];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008420A0 XB1.2.1 ? PC1.2 0x008514D0 PC1.1 0x008EC9A0 PC1.0 0x008EC780 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2_Shp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008422C0 XB1.2.1 ? PC1.2 0x008516F0 PC1.1 0x008ECBB0 PC1.0 0x008EC990 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2_GShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00842550 XB1.2.1 ? PC1.2 0x00851980 PC1.1 0x008ECE20 PC1.0 0x008ECC00 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2_SShp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00842770 XB1.2.1 ? PC1.2 0x00851BA0 PC1.1 0x008ED030 PC1.0 0x008ECE10 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD2_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD2_SGShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00842A00 XB1.2.1 0x8274F888 PC1.2 0x00851E30 PC1.1 0x008ED2A0 PC1.0 0x008ED080 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00842B80 XB1.2.1 ? PC1.2 0x00851FB0 PC1.1 0x008ED410 PC1.0 0x008ED1F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3_G];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00842D70 XB1.2.1 ? PC1.2 0x008521A0 PC1.1 0x008ED5F0 PC1.0 0x008ED3D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3_S];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00842EF0 XB1.2.1 ? PC1.2 0x00852320 PC1.1 0x008ED760 PC1.0 0x008ED540 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3_SG];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008430E0 XB1.2.1 ? PC1.2 0x00852510 PC1.1 0x008ED940 PC1.0 0x008ED720 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3_Shp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843300 XB1.2.1 ? PC1.2 0x00852730 PC1.1 0x008EDB50 PC1.0 0x008ED930 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3_GShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843590 XB1.2.1 ? PC1.2 0x008529C0 PC1.1 0x008EDDC0 PC1.0 0x008EDBA0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3_SShp];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008437B0 XB1.2.1 ? PC1.2 0x00852BE0 PC1.1 0x008EDFD0 PC1.0 0x008EDDB0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_AD3_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_AD3_SGShp];
    ShadowLightShader::SetEmitConstant((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetGlowTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843A40 XB1.2.1 0x827545D8 PC1.2 0x00852E70 PC1.1 0x008EE240 PC1.0 0x008EE020 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DIFFUSEPT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT2];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(3);
    pstage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843B30 XB1.2.1 ? PC1.2 0x00852F60 PC1.1 0x008EE330 PC1.0 0x008EE110 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DIFFUSEPT2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT2_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843C10 XB1.2.1 0x82754688 PC1.2 0x00853040 PC1.1 0x008EE410 PC1.0 0x008EE1F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DIFFUSEPT3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT3];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843CF0 XB1.2.1 0x82754728 PC1.2 0x00853120 PC1.1 0x008EE4F0 PC1.0 0x008EE2D0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DIFFUSEPT3_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT3_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843DD0 XB1.2.1 0x827547C8 PC1.2 0x00853200 PC1.1 0x008EE5D0 PC1.0 0x008EE3B0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843ED0 XB1.2.1 0x82754868 PC1.2 0x00853300 PC1.1 0x008EE6C0 PC1.0 0x008EE4A0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_H];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00843FD0 XB1.2.1 0x82754958 PC1.2 0x00853400 PC1.1 0x008EE7B0 PC1.0 0x008EE590 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_S];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008440D0 XB1.2.1 ? PC1.2 0x00853500 PC1.1 0x008EE8A0 PC1.0 0x008EE680 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_SH];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008441D0 XB1.2.1 0x82754A48 PC1.2 0x00853600 PC1.1 0x008EE990 PC1.0 0x008EE770 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_Shp];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844370 XB1.2.1 ? PC1.2 0x008537A0 PC1.1 0x008EEB20 PC1.0 0x008EE900 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_HShp];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844510 XB1.2.1 0x82754B68 PC1.2 0x00853940 PC1.1 0x008EECB0 PC1.0 0x008EEA90 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_SShp];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008446B0 XB1.2.1 ? PC1.2 0x00853AE0 PC1.1 0x008EEE40 PC1.0 0x008EEC20 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARDIR_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_SHShp];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(4);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844850 XB1.2.1 0x82754C88 PC1.2 0x00853C80 PC1.1 0x008EEFD0 PC1.0 0x008EEDB0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844950 XB1.2.1 0x82754D78 PC1.2 0x00853D80 PC1.1 0x008EF0C0 PC1.0 0x008EEEA0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARPT_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT_H];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844A50 XB1.2.1 ? PC1.2 0x00853E80 PC1.1 0x008EF1B0 PC1.0 0x008EEF90 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT_S];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844B50 XB1.2.1 ? PC1.2 0x00853F80 PC1.1 0x008EF2A0 PC1.0 0x008EF080 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SPECULARPT_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT_SH];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844C50 XB1.2.1 0x82754E68 PC1.2 0x00854080 PC1.1 0x008EF390 PC1.0 0x008EF170 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ENVMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP];
    UpdateTogglesConstant(apGeometry, 0, 0);
    UInt16 usSceneIndex = ((BSShaderPPLightingProperty*)apBSSProp)->ulFlags >> 28;
    UInt8* pScene = (UInt8*)BSShaderManager::GetShadowSceneNode(usSceneIndex);
    NiTexture* pShadow;
    if (g_bHDRPassSelect)
    {
        if ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x200000) > 0)
            pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
        else if (pScene)
        {
            if (BSShaderManager::bDynamicWindowReflections)
                pShadow = ((ShadowSceneNode*)pScene)->pWindowReflectionEnvMap->GetTexture();
            else
                pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
        }
        else
            pShadow = 0;
    }
    else
    {
        if (pScene)
        {
            if (BSShaderManager::bDynamicWindowReflections)
                pShadow = ((ShadowSceneNode*)pScene)->pWindowReflectionEnvMap->GetTexture();
            else
                pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
        }
        else
            pShadow = 0;
    }
    if (!pShadow)
        pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
    if (!BSShaderAccumulator::bInterface)
        BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = pShadow;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00844E30 XB1.2.1 0x82755008 PC1.2 0x00854260 PC1.1 0x008EF580 PC1.0 0x008EF360 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ENVMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP_S];
    UpdateTogglesConstant(apGeometry, 0, 0);
    UInt16 usSceneIndex = ((BSShaderPPLightingProperty*)apBSSProp)->ulFlags >> 28;
    UInt8* pScene = (UInt8*)BSShaderManager::GetShadowSceneNode(usSceneIndex);
    NiTexture* pShadow;
    if (g_bHDRPassSelect)
    {
        if ((((BSShaderPPLightingProperty*)apBSSProp)->ulFlags & 0x200000) > 0)
            pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
        else if (pScene)
        {
            if (BSShaderManager::bDynamicWindowReflections)
                pShadow = ((ShadowSceneNode*)pScene)->pWindowReflectionEnvMap->GetTexture();
            else
                pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
        }
        else
            pShadow = 0;
    }
    else
    {
        if (pScene)
        {
            if (BSShaderManager::bDynamicWindowReflections)
                pShadow = ((ShadowSceneNode*)pScene)->pWindowReflectionEnvMap->GetTexture();
            else
                pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
        }
        else
            pShadow = 0;
    }
    if (!pShadow)
        pShadow = (NiTexture*)(NiRefObject*)g_spShaderReflectionMap;
    if (!BSShaderAccumulator::bInterface)
        BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = pShadow;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00845010 XB1.2.1 0x827551A8 PC1.2 0x00854440 PC1.1 0x008EF770 PC1.0 0x008EF550 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ENVMAP_W(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP_W];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiTexture* pShadow = GetEnvMap(apBSSProp);
    if (!BSShaderAccumulator::bInterface)
        BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = pShadow;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008451B0 XB1.2.1 0x82755310 PC1.2 0x008545E0 PC1.1 0x008EF910 PC1.0 0x008EF6F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_ENVMAP_EYE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP_EYE];
    UpdateTogglesConstant(apGeometry, 0, 0);
    const NiPoint3& kCenter = ((NiAVObject*)apGeometry)->GetWorldBound().m_kCenter;
    NiPoint3 kOffset(kCenter.x - NiRenderer::PosAdjust.x, kCenter.y - NiRenderer::PosAdjust.y, kCenter.z - NiRenderer::PosAdjust.z);
    ShadowLightShader::pWorldBoundCenter.r = kOffset.x;
    ShadowLightShader::pWorldBoundCenter.g = kOffset.y;
    ShadowLightShader::pWorldBoundCenter.b = kOffset.z;
    NiTexture* pTexture = (NiTexture*)(NiRefObject*)g_spShaderEyeReflectionMap;
    if (!BSShaderAccumulator::bInterface)
    {
        BSShaderLightingProperty::pShaderLightConstants[0].a *= ((BSShaderPPLightingProperty*)apBSSProp)->fEnvMapLODFade;
        ShadowSceneLight* pLight = ((BSShaderLightingProperty*)apBSSProp)->GetFirstActiveLight();
        if (!pLight || !pLight->bPointLight)
            BSShaderLightingProperty::pShaderLightConstants[1] = BSShaderLightingProperty::pShaderLightConstants[0];
    }
    else
    {
        ShadowSceneLight* pLight = ((BSShaderLightingProperty*)apBSSProp)->GetFirstActiveLight();
        if (!pLight || !pLight->bPointLight)
            BSShaderLightingProperty::pShaderLightConstants[1] = NiColorA(0.5f, 0.5f, 0.5f, 1.0f);
    }
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = pTexture;
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00845CF0 XB1.2.1 0x82755CE0 PC1.2 0x00855120 PC1.1 0x008F0400 PC1.0 0x008F01E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SIMPLESHADOW(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    ShadowSceneLight* plight = BSShaderManager::pCurrentRenderPass->ppSceneLights[0];
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SIMPLESHADOW];
    SetFogParameters((BSFogProperty*)pFog);
    NiAlphaProperty* pAlpha = (NiAlphaProperty*)apState->GetAlpha();
    if (pAlpha->GetAlphaBlending() || pAlpha->GetAlphaTesting())
        ppass->SetPixelShader(ShadowLightShader::pPixelShader[124 + 2 * BSShaderManager::iShadowFilter]);
    else
        ppass->SetPixelShader(ShadowLightShader::pPixelShader[123 + 2 * BSShaderManager::iShadowFilter]);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = plight->spDynamicShadowMap->GetTexture();
    pstage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00845EC0 XB1.2.1 0x82755E28 PC1.2 0x008552F0 PC1.1 0x008F0610 PC1.0 0x008F03F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SIMPLESHADOW_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    ShadowSceneLight* plight = BSShaderManager::pCurrentRenderPass->ppSceneLights[0];
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SIMPLESHADOW_S];
    SetFogParameters((BSFogProperty*)pFog);
    NiAlphaProperty* pAlpha = (NiAlphaProperty*)apState->GetAlpha();
    if (pAlpha->GetAlphaBlending() || pAlpha->GetAlphaTesting())
        ppass->SetPixelShader(ShadowLightShader::pPixelShader[124 + 2 * BSShaderManager::iShadowFilter]);
    else
        ppass->SetPixelShader(ShadowLightShader::pPixelShader[123 + 2 * BSShaderManager::iShadowFilter]);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = plight->spDynamicShadowMap->GetTexture();
    pstage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848190 XB1.2.1 0x82757910 PC1.2 0x008575C0 PC1.1 0x008F2530 PC1.0 0x008F2310 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DEPTHMAP_At(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DEPTHMAP_At];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848300 XB1.2.1 0x82757A50 PC1.2 0x00857730 PC1.1 0x008F2690 PC1.0 0x008F2470 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DEPTHMAP_SAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DEPTHMAP_SAt];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008483E0 XB1.2.1 0x82757AF8 PC1.2 0x00857810 PC1.1 0x008F2770 PC1.0 0x008F2550 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_RENDERNORMALS(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008484C0 XB1.2.1 0x82757B98 PC1.2 0x008578F0 PC1.1 0x008F2850 PC1.0 0x008F2630 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_RENDERNORMALS_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_S];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008485A0 XB1.2.1 0x82757C38 PC1.2 0x008579D0 PC1.1 0x008F2930 PC1.0 0x008F2710 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_RENDERNORMALS_FIRE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_FIRE];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, 0);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008480C0 XB1.2.1 0x82757828 PC1.2 0x008574F0 PC1.1 0x008F23E0 PC1.0 0x008F21C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DEPTHMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DEPTHMAP];
    if (g_fShadowLightFogScale > 0.0)
    {
        ppass->SetPixelShader(ShadowLightShader::pPixelShader[109]);
        ppass->SetVertexShader(ShadowLightShader::pVertexShader[109]);
    }
    else
    {
        ppass->SetPixelShader(ShadowLightShader::pPixelShader[105]);
        ppass->SetVertexShader(ShadowLightShader::pVertexShader[105]);
    }
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848270 XB1.2.1 0x827579B8 PC1.2 0x008576A0 PC1.1 0x008F2610 PC1.0 0x008F23F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_DEPTHMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_DEPTHMAP_S];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848680 XB1.2.1 0x82757CD8 PC1.2 0x00857AB0 PC1.1 0x008F2A10 PC1.0 0x008F27F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_RENDERNORMALS_CLEAR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_CLEAR];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848710 XB1.2.1 0x82757D70 PC1.2 0x00857B40 PC1.1 0x008F2A90 PC1.0 0x008F2870 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_RENDERNORMALS_CLEAR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_CLEAR_S];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008487A0 XB1.2.1 0x82757E08 PC1.2 0x00857BD0 PC1.1 0x008F2B10 PC1.0 0x008F28F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LOCALMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LOCALMAP];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00848830 XB1.2.1 0x82757EA0 PC1.2 0x00857C60 PC1.1 0x008F2B90 PC1.0 0x008F2970 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LOCALMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LOCALMAP_S];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008488C0 XB1.2.1 0x82757F38 PC1.2 0x00857CF0 PC1.1 0x008F2C10 PC1.0 0x008F29F0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LOCALMAP_CLEAR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LOCALMAP_CLEAR];
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00846090 XB1.2.1 0x82755F70 PC1.2 0x008554C0 PC1.1 0x008F0820 PC1.0 0x008F0600 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_SIMPLESHADOW_LAND(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_2x_SIMPLESHADOW_LAND];
    SetFogParameters((BSFogProperty*)pFog);
    ppass->SetPixelShader(ShadowLightShader::pPixelShader[123 + 2 * BSShaderManager::iShadowFilter]);
    ShadowSceneLight* plight = BSShaderManager::pCurrentRenderPass->ppSceneLights[0];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = plight->spDynamicShadowMap->GetTexture();
    pstage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_kPasses.SetAt(m_uiPassCount, ppass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00846250 XB1.2.1 0x82756088 PC1.2 0x00855680 PC1.1 0x008F0A00 PC1.0 0x008F07E0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LANDAD_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LANDAD_Shp];
    SInt32 iIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(iIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, iIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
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
// FUNCTION PC1.2.1 0x00846570 XB1.2.1 0x827562A8 PC1.2 0x008559A0 PC1.1 0x008F0D00 PC1.0 0x008F0AE0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LANDAD_AShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LANDAD_AShp];
    SInt32 iIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(iIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, iIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(3);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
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

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: 1.0/1.1 have no LANDLO_A pass
// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00846890 XB1.2.1 0x827564C8 PC1.2 0x00855CC0 PC1.1 - PC1.0 - XB1.0 -.
void ShadowLightShader::UpdatePipeline2x_LANDLO_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LANDLO_A];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
#ifdef VIBLIVION
    ClampLODEdges(ppass, (BSShaderPPLightingProperty*)apBSSProp, true);
#endif
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)g_spShaderTerrainNoiseTexture;
    NiPoint3 translate = apGeometry->m_kWorld.m_Translate;
    float fTime = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0, 0) : 0.0f;
    float t = (float)min(1.0, max(0.0, (fTime - BSShaderManager::kfGriddArrayLerpStart) / 5000.0));
    NiPoint2 lerpedcenter = BSShaderManager::kGridArrayCenter + t * (BSShaderManager::kOldGridArrayCenter - BSShaderManager::kGridArrayCenter);
    BSShaderPPLightingProperty* pProp = (BSShaderPPLightingProperty*)apBSSProp;
    float fR = pProp->pHairTintColor.r;
    float fG = pProp->pHairTintColor.g;
    BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(fR, fG, lerpedcenter.x - translate.x, lerpedcenter.y - translate.y);
    float fHalf = (float)(g_iLoadedGridSize * 0.5);
    BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA((float)(fHalf * 4096.0), 2048.0f, 0.0f, 0.0f);
    if (abAdd && g_bLODLandPass && BSShaderManager::bDisplayLODLand && pProp->GetDiffuseTexture(uiIdx))
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}
#endif

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00846C50 XB1.2.1 0x82756800 PC1.2 0x00856080 PC1.1 0x008F1000 PC1.0 0x008F0DE0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xDIFF(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LAND2xDIFF];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00847160 XB1.2.1 0x82756C18 PC1.2 0x00856590 PC1.1 0x008F14E0 PC1.0 0x008F12C0 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xDIFF_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* ppass = ShadowLightShader::spPass[BSSM_LAND2xDIFF_A];
    SInt32 iIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(iIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, iIdx);
    ShadowLightShader::SetTextureMode(pstage, apBSSProp);
    {
        SInt32 iBase = 1 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(0, NiColorA(fX, fY, fZ, fW));
    }
    {
        SInt32 iBase = 5 - 1;
        float fW = (iIdx == iBase + 4) ? 1.0f : 0.0f;
        float fZ = (iIdx == iBase + 3) ? 1.0f : 0.0f;
        float fY = (iIdx == iBase + 2) ? 1.0f : 0.0f;
        float fX = (iIdx == iBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(25, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}
