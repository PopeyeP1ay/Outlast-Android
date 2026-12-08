package local.outlast.dev;
import java.io.*;
import java.nio.charset.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

final class LauncherConfig {
    static final String[] QUALITY={"Very Low","Low","Medium","High","Very High","Custom (keep current)"};
    static final String[][] PRESETS={{"E|DecalCullDistanceScale=0.500000","S|DynamicShadows=true","E|CompositeDynamicLights=True","E|SHSecondaryLighting=False","E|MotionBlur=False","E|MotionBlurPause=False","E|AmbientOcclusion=False","E|Distortion=False","E|FilteredDistortion=False","E|DropParticleDistortion=True","E|LensFlares=True","E|AllowRadialBlur=False","E|DetailMode=0","S|ShadowFilterQualityBias=-1","S|MinShadowResolution=32","S|MaxShadowResolution=256","S|MaxWholeSceneDominantShadowResolution=256","S|ShadowFadeResolution=50","S|ShadowFadeExponent=2.200000","S|ShadowTexelsPerPixel=1.0","S|bEnableForegroundShadowsOnWorld=False","S|bAllowWholeSceneDominantShadows=False","E|Bloom=True","T|MaxAnisotropy=1","E|UnbatchedDecals=False","E|bAllowDownsampledTranslucency=True","E|AllowSkin=False","E|bAllowPostprocessFXAA=False","T|TEXTUREGROUP_World=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldNormalMap=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldSpecular=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Character=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterNormalMap=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterSpecular=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Weapon=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponNormalMap=(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponSpecular=(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Vehicle=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleNormalMap=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleSpecular=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_Effects=(MinLODSize=128,MaxLODSize=256,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_EffectsNotFiltered=(MinLODSize=128,MaxLODSize=256,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Cinematic=(MinLODSize=1024,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Skybox=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Lightmap=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Shadowmap=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_MobileFlattened=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_Face=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_LightMap=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Terrain_Heightmap=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)"},
{"E|DecalCullDistanceScale=0.500000","S|DynamicShadows=True","E|CompositeDynamicLights=True","E|SHSecondaryLighting=True","E|MotionBlur=True","E|MotionBlurPause=True","E|AmbientOcclusion=False","E|Distortion=False","E|FilteredDistortion=False","E|DropParticleDistortion=True","E|LensFlares=True","E|AllowRadialBlur=True","E|DetailMode=0","S|ShadowFilterQualityBias=0","S|MinShadowResolution=64","S|MaxShadowResolution=512","S|MaxWholeSceneDominantShadowResolution=512","S|ShadowFadeResolution=80","S|ShadowFadeExponent=2.200000","S|ShadowTexelsPerPixel=1.273240","S|bEnableForegroundShadowsOnWorld=False","S|bAllowWholeSceneDominantShadows=False","E|Bloom=True","T|MaxAnisotropy=2","E|UnbatchedDecals=True","E|bAllowDownsampledTranslucency=True","E|AllowSkin=False","E|bAllowPostprocessFXAA=False","T|TEXTUREGROUP_World=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldNormalMap=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldSpecular=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Character=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterNormalMap=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterSpecular=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Weapon=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponNormalMap=(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponSpecular=(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Vehicle=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleNormalMap=(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleSpecular=(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_Effects=(MinLODSize=128,MaxLODSize=256,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_EffectsNotFiltered=(MinLODSize=128,MaxLODSize=256,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Cinematic=(MinLODSize=1024,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Skybox=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Lightmap=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Shadowmap=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Linear,MipFilter=Point,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_MobileFlattened=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_Face=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_LightMap=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Terrain_Heightmap=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)"},
{"E|DecalCullDistanceScale=1.000000","S|DynamicShadows=True","E|CompositeDynamicLights=False","E|SHSecondaryLighting=True","E|MotionBlur=True","E|MotionBlurPause=True","E|AmbientOcclusion=True","E|Distortion=True","E|FilteredDistortion=False","E|DropParticleDistortion=False","E|LensFlares=True","E|AllowRadialBlur=True","E|DetailMode=1","S|ShadowFilterQualityBias=0","S|MinShadowResolution=64","S|MaxShadowResolution=768","S|MaxWholeSceneDominantShadowResolution=1024","S|ShadowFadeResolution=80","S|ShadowFadeExponent=2.200000","S|ShadowTexelsPerPixel=1.273240","S|bEnableForegroundShadowsOnWorld=False","S|bAllowWholeSceneDominantShadows=False","E|Bloom=True","T|MaxAnisotropy=8","E|UnbatchedDecals=True","E|bAllowDownsampledTranslucency=False","E|AllowSkin=False","E|bAllowPostprocessFXAA=False","T|TEXTUREGROUP_World=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldNormalMap=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldSpecular=(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Character=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterNormalMap=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterSpecular=(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Weapon=(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponNormalMap=(MinLODSize=128,MaxLODSize=1024,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponSpecular=(MinLODSize=128,MaxLODSize=1024,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Vehicle=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleNormalMap=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleSpecular=(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_Effects=(MinLODSize=128,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_EffectsNotFiltered=(MinLODSize=128,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Cinematic=(MinLODSize=2048,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Skybox=(MinLODSize=512,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Lightmap=(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Shadowmap=(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Linear,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_MobileFlattened=(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_Face=(MinLODSize=1,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_LightMap=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Terrain_Heightmap=(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)"},
{"E|DecalCullDistanceScale=1.000000","S|DynamicShadows=True","E|CompositeDynamicLights=False","E|SHSecondaryLighting=True","E|MotionBlur=True","E|MotionBlurPause=True","E|AmbientOcclusion=True","E|Distortion=True","E|FilteredDistortion=True","E|DropParticleDistortion=False","E|LensFlares=True","E|AllowRadialBlur=True","E|DetailMode=2","S|ShadowFilterQualityBias=0","S|MinShadowResolution=64","S|MaxShadowResolution=1024","S|MaxWholeSceneDominantShadowResolution=2048","S|ShadowFadeResolution=128","S|ShadowFadeExponent=0.250000","S|ShadowTexelsPerPixel=2.000000","S|bEnableForegroundShadowsOnWorld=True","S|bAllowWholeSceneDominantShadows=True","E|Bloom=True","T|MaxAnisotropy=16","E|UnbatchedDecals=True","E|bAllowDownsampledTranslucency=False","E|AllowSkin=True","E|bAllowPostprocessFXAA=True","T|TEXTUREGROUP_World=(MinLODSize=64,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldNormalMap=(MinLODSize=64,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldSpecular=(MinLODSize=64,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Character=(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterNormalMap=(MinLODSize=512,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterSpecular=(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Weapon=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponNormalMap=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponSpecular=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Vehicle=(MinLODSize=256,MaxLODSize=2048,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleNormalMap=(MinLODSize=256,MaxLODSize=2048,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleSpecular=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_Effects=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Linear,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_EffectsNotFiltered=(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Cinematic=(MinLODSize=4096,MaxLODSize=4096,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Skybox=(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Lightmap=(MinLODSize=256,MaxLODSize=4096,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Shadowmap=(MinLODSize=256,MaxLODSize=4096,LODBias=1,MinMagFilter=Aniso,MipFilter=Linear,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_MobileFlattened=(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_Face=(MinLODSize=1,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_LightMap=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Terrain_Heightmap=(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
{"E|DecalCullDistanceScale=1.000000","S|DynamicShadows=True","E|CompositeDynamicLights=False","E|SHSecondaryLighting=True","E|MotionBlur=True","E|MotionBlurPause=True","E|AmbientOcclusion=True","E|Distortion=True","E|FilteredDistortion=True","E|DropParticleDistortion=False","E|LensFlares=True","E|AllowRadialBlur=True","E|DetailMode=2","S|ShadowFilterQualityBias=1","S|MinShadowResolution=64","S|MaxShadowResolution=2048","S|MaxWholeSceneDominantShadowResolution=2048","S|ShadowFadeResolution=128","S|ShadowFadeExponent=0.250000","S|ShadowTexelsPerPixel=4.000000","S|bEnableForegroundShadowsOnWorld=True","S|bAllowWholeSceneDominantShadows=True","E|Bloom=True","T|MaxAnisotropy=16","E|UnbatchedDecals=True","E|bAllowDownsampledTranslucency=False","E|AllowSkin=True","E|bAllowPostprocessFXAA=True","T|TEXTUREGROUP_World=(MinLODSize=64,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldNormalMap=(MinLODSize=64,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WorldSpecular=(MinLODSize=64,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Character=(MinLODSize=128,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterNormalMap=(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_CharacterSpecular=(MinLODSize=128,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Weapon=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponNormalMap=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_WeaponSpecular=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Vehicle=(MinLODSize=256,MaxLODSize=2048,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleNormalMap=(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_VehicleSpecular=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_Effects=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","E|TEXTUREGROUP_EffectsNotFiltered=(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Cinematic=(MinLODSize=4096,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Skybox=(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Lightmap=(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Shadowmap=(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Linear,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_MobileFlattened=(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_Face=(MinLODSize=1,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_ProcBuilding_LightMap=(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","T|TEXTUREGROUP_Terrain_Heightmap=(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"}};
    static final String GENERATED="OLGame/Config/OLSystemSettings.ini";
    static final String USER="OutlastUser/Player/Documents/My Games/Outlast/OLGame/Config/OLSystemSettings.ini";
    static File effective(File root) {
        File user=new File(root, USER);
        return user.isFile()?user:new File(root, GENERATED);
    }
    static final Pattern SECTION=Pattern.compile("^\\s*\\[([^\\]]+)\\].*$");
    static final Pattern KEY=Pattern.compile("^([A-Za-z0-9_]+)\\s*=.*$");
    static boolean desktop(String s){return s.equalsIgnoreCase("SystemSettings")||s.matches("(?i)SystemSettingsBucket[1-5]");}
    static Map<String,String> selected(int t,int s,int e,String scale){
        Map<String,String> m=new LinkedHashMap<>();
        if(t<PRESETS.length)for(String x:PRESETS[t])if(x.startsWith("T|"))add(m,x);
        if(s<PRESETS.length)for(String x:PRESETS[s])if(x.startsWith("S|"))add(m,x);
        if(e<PRESETS.length)for(String x:PRESETS[e])if(x.startsWith("E|"))add(m,x);
        return m;
    }
    static void add(Map<String,String> m,String x){String line=x.substring(2);m.put(line.substring(0,line.indexOf('=')).toLowerCase(Locale.ROOT),line);}
    static void appendMissing(StringBuilder out,Map<String,String> m,Set<String> seen,String nl){
        if(out.length()>0 && out.charAt(out.length()-1)!='\n'&&out.charAt(out.length()-1)!='\r')out.append(nl);
        for(Map.Entry<String,String> e:m.entrySet())if(!seen.contains(e.getKey()))out.append(e.getValue()).append(nl);
    }
    static byte[] patch(byte[] raw,Map<String,String> settings)throws IOException{
        int bom=0;Charset cs=StandardCharsets.UTF_8;
        if(raw.length>=2&&(raw[0]&255)==255&&(raw[1]&255)==254){bom=2;cs=StandardCharsets.UTF_16LE;}
        else if(raw.length>=2&&(raw[0]&255)==254&&(raw[1]&255)==255){bom=2;cs=StandardCharsets.UTF_16BE;}
        else if(raw.length>=3&&(raw[0]&255)==239&&(raw[1]&255)==187&&(raw[2]&255)==191)bom=3;
        String text;
        try{text=cs.newDecoder().onMalformedInput(CodingErrorAction.REPORT).onUnmappableCharacter(CodingErrorAction.REPORT).decode(java.nio.ByteBuffer.wrap(raw,bom,raw.length-bom)).toString();}catch(CharacterCodingException ex){if(bom!=0)throw new IOException("Unsupported INI encoding",ex);cs=Charset.forName("windows-1252");text=new String(raw,cs);}
        String nl=text.contains("\r\n")?"\r\n":"\n";
        StringBuilder out=new StringBuilder();boolean active=false,base=false;Set<String> seen=new HashSet<>();
        String[] lines=text.split("\\r\\n|\\n|\\r",-1);
        for(int i=0;i<lines.length;i++){
            String line=lines[i];if(i==lines.length-1&&line.isEmpty())continue;
            Matcher section=SECTION.matcher(line);
            if(section.matches()){
                if(active)appendMissing(out,settings,seen,nl);
                active=desktop(section.group(1));base|=section.group(1).equalsIgnoreCase("SystemSettings");seen.clear();
            }
            Matcher key=KEY.matcher(line.trim());
            if(active&&key.matches()){
                String k=key.group(1).toLowerCase(Locale.ROOT);
                if(settings.containsKey(k)){if(seen.add(k))out.append(settings.get(k)).append(nl);continue;}
            }
            out.append(line).append(nl);
        }
        if(active)appendMissing(out,settings,seen,nl);
        if(!base)throw new IOException("No SystemSettings section");
        byte[] data=out.toString().getBytes(cs);byte[] result=new byte[bom+data.length];System.arraycopy(raw,0,result,0,bom);System.arraycopy(data,0,result,bom,data.length);return result;
    }
    static void write(File file,byte[] data)throws IOException{
        File tmp=File.createTempFile("launcher346-",".tmp",file.getParentFile());
        try{try(FileOutputStream stream=new FileOutputStream(tmp)){stream.write(data);stream.getFD().sync();}
            Files.move(tmp.toPath(),file.toPath(),StandardCopyOption.ATOMIC_MOVE,StandardCopyOption.REPLACE_EXISTING);
            if(!Arrays.equals(data,Files.readAllBytes(file.toPath())))throw new IOException("INI readback failed: "+file.getName());
        }finally{tmp.delete();}
    }
    static final int[][] MODES={{800,600},{1068,600},{1280,720},{1336,600},{1604,720},{960,540},{854,480},{640,360},{600,300},{400,300},{320,180},{300,200},{640,480}};
    static final String[] MODE_NAMES={"800 x 600","1068 x 600","1280 x 720","1336 x 600","1604 x 720","960 x 540","854 x 480","640 x 360","600 x 300","400 x 300","320 x 180","300 x 200","640 x 480"};
    static final String[][] ADVANCED={
        {"AllowImageReflections","AllowImageReflections","False","True"},
        {"AllowImageReflectionShadowing","AllowImageReflectionShadowing","False","True"},
        {"AllowOpenGL","AllowOpenGL","False","True"},
        {"AllowPerFrameSleep","AllowPerFrameSleep","False","True"},
        {"AllowPerFrameYield","AllowPerFrameYield","False","True"},
        {"AllowSecondaryDisplays","AllowSecondaryDisplays","False","True"},
        {"AllowSkin","AllowSkin","False","True"},
        {"AllowSubsurfaceScattering","AllowSubsurfaceScattering","False","True"},
        {"AmbientOcclusion","Ambient occlusion","False","True"},
        {"MaxAnisotropy","Anisotropic filtering","4","1","2","8","16"},
        {"ApexClothingAllowApexWorkBetweenSubsteps","ApexClothingAllowApexWorkBetweenSubsteps","False","True"},
        {"ApexClothingAllowAsyncCooking","ApexClothingAllowAsyncCooking","False","True"},
        {"ApexDestructionSortByBenefit","ApexDestructionSortByBenefit","False","True"},
        {"ApexGRBEnable","ApexGRBEnable","False","True"},
        {"bAllowDownsampledTranslucency","bAllowDownsampledTranslucency","False","True"},
        {"bAllowFracturedDamage","bAllowFracturedDamage","False","True"},
        {"bAllowHardwareShadowFiltering","bAllowHardwareShadowFiltering","False","True"},
        {"bAllowSeparateTranslucency","bAllowSeparateTranslucency","False","True"},
        {"bAllowWholeSceneDominantShadows","bAllowWholeSceneDominantShadows","False","True"},
        {"bApexClothingAsyncFetchResults","bApexClothingAsyncFetchResults","False","True"},
        {"bDisableSkeletalInstanceWeights","bDisableSkeletalInstanceWeights","False","True"},
        {"bEnableBranchingPCFShadows","bEnableBranchingPCFShadows","False","True"},
        {"bEnableForegroundSelfShadowing","bEnableForegroundSelfShadowing","False","True"},
        {"bEnableForegroundShadowsOnWorld","bEnableForegroundShadowsOnWorld","False","True"},
        {"bEnableParallelAPEXClothingFetch","bEnableParallelAPEXClothingFetch","False","True"},
        {"bForceCPUAccessToGPUSkinVerts","bForceCPUAccessToGPUSkinVerts","False","True"},
        {"Bloom","Bloom","False","True"},
        {"bMobileUsingHighResolutionTiming","bMobileUsingHighResolutionTiming","False","True"},
        {"bUseConservativeShadowBounds","bUseConservativeShadowBounds","False","True"},
        {"CompositeDynamicLights","CompositeDynamicLights","False","True"},
        {"bAllowD3D9MSAA","D3D9 MSAA (engine option)","False","True"},
        {"DecalCullDistanceScale","DecalCullDistanceScale","1.0","0.500000","1.000000","0.250000"},
        {"DepthOfField","Depth of field","False","True"},
        {"DirectionalLightmaps","Directional lightmaps","False","True"},
        {"Distortion","Distortion","False","True"},
        {"DropParticleDistortion","DropParticleDistortion","False","True"},
        {"DynamicLights","Dynamic lights","False","True"},
        {"DynamicShadows","Dynamic shadows","False","True"},
        {"DynamicDecals","DynamicDecals","False","True"},
        {"FilteredDistortion","Filtered distortion","False","True"},
        {"FloatingPointRenderTargets","Floating point render targets","False","True"},
        {"FogVolumes","FogVolumes","False","True"},
        {"bAllowPostprocessFXAA","FXAA","False","True"},
        {"bAllowHighQualityMaterials","High quality materials","False","True"},
        {"HighPrecisionGBuffers","HighPrecisionGBuffers","False","True"},
        {"ScreenPercentage","Internal render scale (%)","100.000000","25.000000","50.000000","67.000000","75.000000","85.000000"},
        {"LensFlares","Lens flares","False","True"},
        {"LightEnvironmentShadows","Light environment shadows","False","True"},
        {"bAllowLightShafts","Light shafts","False","True"},
        {"MaxShadowResolution","Maximum shadow resolution","1120","256","512","768","1024","2048","128"},
        {"MaxWholeSceneDominantShadowResolution","MaxWholeSceneDominantShadowResolution","1344","256","512","1024","2048","128"},
        {"MinShadowResolution","Minimum shadow resolution","64","32","16","128","256"},
        {"bAllowPostprocessMLAA","MLAA","False","True"},
        {"MobileAllowDepthPrePass","MobileAllowDepthPrePass","False","True"},
        {"MobileAllowGammaCorrectionWorldOverride","MobileAllowGammaCorrectionWorldOverride","False","True"},
        {"MobileBumpOffset","MobileBumpOffset","False","True"},
        {"MobileCachePreprocessedShaders","MobileCachePreprocessedShaders","False","True"},
        {"MobileClearDepthBetweenDPG","MobileClearDepthBetweenDPG","False","True"},
        {"MobileColorBlending","MobileColorBlending","False","True"},
        {"MobileColorGrading","MobileColorGrading","False","True"},
        {"MobileEnableMSAA","MobileEnableMSAA","False","True"},
        {"MobileEnvMapping","MobileEnvMapping","False","True"},
        {"MobileFlashRedForUncachedShaders","MobileFlashRedForUncachedShaders","False","True"},
        {"MobileFog","MobileFog","False","True"},
        {"MobileGfxGammaCorrection","MobileGfxGammaCorrection","False","True"},
        {"MobileGlobalGammaCorrection","MobileGlobalGammaCorrection","False","True"},
        {"MobileHeightFog","MobileHeightFog","False","True"},
        {"MobileLoadCPreprocessedShaders","MobileLoadCPreprocessedShaders","False","True"},
        {"MobileMinimizeFogShaders","MobileMinimizeFogShaders","False","True"},
        {"MobileModShadows","MobileModShadows","False","True"},
        {"MobileNormalMapping","MobileNormalMapping","False","True"},
        {"MobileOcclusionQueries","MobileOcclusionQueries","False","True"},
        {"MobileProfilePreprocessedShaders","MobileProfilePreprocessedShaders","False","True"},
        {"MobileRimLighting","MobileRimLighting","False","True"},
        {"MobileSceneDepthResolveForShadows","MobileSceneDepthResolveForShadows","False","True"},
        {"MobileSharePixelShaders","MobileSharePixelShaders","False","True"},
        {"MobileShareShaderPrograms","MobileShareShaderPrograms","False","True"},
        {"MobileShareVertexShaders","MobileShareVertexShaders","False","True"},
        {"MobileSpecular","MobileSpecular","False","True"},
        {"MobileTiltShift","MobileTiltShift","False","True"},
        {"MobileUseCPreprocessorOnShaders","MobileUseCPreprocessorOnShaders","False","True"},
        {"MobileUsePreprocessedShaders","MobileUsePreprocessedShaders","False","True"},
        {"MobileUseShaderGroupForStartupObjects","MobileUseShaderGroupForStartupObjects","False","True"},
        {"MobileVertexMovement","MobileVertexMovement","False","True"},
        {"MobileWarmUpPreprocessedShaders","MobileWarmUpPreprocessedShaders","False","True"},
        {"MotionBlur","Motion blur","False","True"},
        {"MotionBlurPause","MotionBlurPause","False","True"},
        {"DetailMode","Object detail","2","0","1"},
        {"OneFrameThreadLag","OneFrameThreadLag","False","True"},
        {"OnlyStreamInTextures","OnlyStreamInTextures","False","True"},
        {"AllowRadialBlur","Radial blur","False","True"},
        {"ShadowFadeExponent","ShadowFadeExponent",".25","2.200000","0.250000"},
        {"ShadowFadeResolution","ShadowFadeResolution","128","50","80"},
        {"ShadowFilterQualityBias","ShadowFilterQualityBias","0","-1","1"},
        {"ShadowTexelsPerPixel","ShadowTexelsPerPixel","1.27324","1.0","1.273240","2.000000","4.000000"},
        {"SHSecondaryLighting","SHSecondaryLighting","False","True"},
        {"SpeedTreeFronds","SpeedTreeFronds","False","True"},
        {"SpeedTreeLeaves","SpeedTreeLeaves","False","True"},
        {"StaticDecals","StaticDecals","False","True"},
        {"bAllowTemporalAA","Temporal AA","False","True"},
        {"UnbatchedDecals","UnbatchedDecals","False","True"},
        {"UpscaleScreenPercentage","Upscale internal render scale","False","True"},
        {"UseVsync","VSync","False","True"},
        {"TEXTUREGROUP_Character","TEXTUREGROUP_Character","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_CharacterNormalMap","TEXTUREGROUP_CharacterNormalMap","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=512,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_CharacterSpecular","TEXTUREGROUP_CharacterSpecular","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Cinematic","TEXTUREGROUP_Cinematic","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=1024,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1024,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=2048,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=4096,MaxLODSize=4096,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=4096,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Effects","TEXTUREGROUP_Effects","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=linear,MipFilter=point)","(MinLODSize=128,MaxLODSize=256,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Linear,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_EffectsNotFiltered","TEXTUREGROUP_EffectsNotFiltered","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=128,MaxLODSize=256,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=256,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Lightmap","TEXTUREGROUP_Lightmap","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_MobileFlattened","TEXTUREGROUP_MobileFlattened","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_ProcBuilding_Face","TEXTUREGROUP_ProcBuilding_Face","(MinLODSize=1,MaxLODSize=1024,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_ProcBuilding_LightMap","TEXTUREGROUP_ProcBuilding_LightMap","(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Shadowmap","TEXTUREGROUP_Shadowmap","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point,NumStreamedMips=3)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Linear,MipFilter=Point,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Linear,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=1,MinMagFilter=Aniso,MipFilter=Linear,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Linear,NumStreamedMips=3,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Skybox","TEXTUREGROUP_Skybox","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=512,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Terrain_Heightmap","TEXTUREGROUP_Terrain_Heightmap","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=1,MaxLODSize=256,LODBias=0,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Vehicle","TEXTUREGROUP_Vehicle","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=2048,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_VehicleNormalMap","TEXTUREGROUP_VehicleNormalMap","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=2048,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_VehicleSpecular","TEXTUREGROUP_VehicleSpecular","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_Weapon","TEXTUREGROUP_Weapon","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_WeaponNormalMap","TEXTUREGROUP_WeaponNormalMap","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=1024,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_WeaponSpecular","TEXTUREGROUP_WeaponSpecular","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=512,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=128,MaxLODSize=1024,LODBias=3,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_World","TEXTUREGROUP_World","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=64,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=64,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_WorldNormalMap","TEXTUREGROUP_WorldNormalMap","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=1,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=64,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=64,MaxLODSize=4096,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"},
        {"TEXTUREGROUP_WorldSpecular","TEXTUREGROUP_WorldSpecular","(MinLODSize=1,MaxLODSize=4096,LODBias=0,MinMagFilter=aniso,MipFilter=point)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Linear,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=512,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=256,MaxLODSize=1024,LODBias=2,MinMagFilter=Aniso,MipFilter=Point,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=64,MaxLODSize=1024,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)","(MinLODSize=64,MaxLODSize=2048,LODBias=0,MinMagFilter=Aniso,MipFilter=linear,MipGenSettings=TMGS_SimpleAverage)"}
    };
    static int validMode(int i){return i>=0&&i<MODES.length?i:0;}
    static int actualMode(Map<String,String> values){
        try{int w=Integer.parseInt(values.get("resx")),h=Integer.parseInt(values.get("resy"));for(int i=0;i<MODES.length;i++)if(MODES[i][0]==w&&MODES[i][1]==h)return i;}catch(Exception ignored){}
        return 0;
    }
    static int validQuality(int i){return i>=0&&i<QUALITY.length?i:PRESETS.length;}
    static Map<String,String> snapshot(File gameRoot,int tex,int shadows,int effects,int mode)throws IOException{
        File root=new File(gameRoot,"GameFiles");
        Map<String,String> values=selected(validQuality(tex),validQuality(shadows),validQuality(effects),"100.000000");
        Map<String,String> current=actual(gameRoot);
        // Persist the *actual* existing keys of custom groups, not their label.
        int custom=PRESETS.length;
        for(String[] preset:PRESETS)for(String item:preset){
            char group=item.charAt(0);
            if((group=='T'&&tex==custom)||(group=='S'&&shadows==custom)||(group=='E'&&effects==custom)){
                String k=item.substring(2,item.indexOf('='));String key=k.toLowerCase(Locale.ROOT);
                if(current.containsKey(key)&&!values.containsKey(key))values.put(key,k+"="+current.get(key));
            }
        }
        int[] dim=MODES[validMode(mode)];
        values.put("resx","ResX="+dim[0]);values.put("resy","ResY="+dim[1]);
        return values;
    }
    static String pack(Map<String,String> v){StringBuilder out=new StringBuilder();for(String line:v.values())out.append(line).append('\n');return out.toString();}
    static Map<String,String> unpack(String value)throws IOException{
        Map<String,String> out=new LinkedHashMap<>();
        for(String line:value.split("\\n")){
            if(line.isEmpty())continue;
            Matcher m=KEY.matcher(line);if(!m.matches())throw new IOException("Invalid saved configuration key");
            out.put(m.group(1).toLowerCase(Locale.ROOT),line);
        }
        if(!out.containsKey("resx")||!out.containsKey("resy"))throw new IOException("Saved resolution absent");
        return out;
    }
    static void verify(byte[] data, Map<String,String> expected)throws IOException{
        boolean active=false,base=false;Set<String> seen=new HashSet<>();
        for(String line:decode(data).split("\\r\\n|\\n|\\r")){
            Matcher section=SECTION.matcher(line);
            if(section.matches()){
                if(active&&!seen.containsAll(expected.keySet()))throw new IOException("Settings incomplete in SystemSettings");
                active=desktop(section.group(1));base|=section.group(1).equalsIgnoreCase("SystemSettings");seen.clear();continue;
            }
            if(active){Matcher k=KEY.matcher(line.trim());if(k.matches()){
                String key=k.group(1).toLowerCase(Locale.ROOT);
                if(expected.containsKey(key)){
                    if(!expected.get(key).equals(line.trim())||!seen.add(key))throw new IOException("Settings readback mismatch: "+key);
                }
            }}
        }
        if(!base||(active&&!seen.containsAll(expected.keySet())))throw new IOException("Missing SystemSettings/readback values");
    }
    static String[] advancedChoices(String[] row){
        String[] options=new String[row.length-1];options[0]="Use preset / keep";
        for(int i=2;i<row.length;i++)options[i-1]=row[i];return options;
    }
    static void applyAdvanced(Map<String,String> profile,String[] row,int selected)throws IOException{
        if(selected==0)return;
        if(selected<0||selected>=row.length-1)throw new IOException("Invalid advanced setting: "+row[0]);
        String key=row[0];if(!key.matches("[A-Za-z0-9_]+"))throw new IOException("Invalid original setting key");
        profile.put(key.toLowerCase(Locale.ROOT),key+"="+row[selected+1]);
    }
    static void applyProfile(File gameRoot,Map<String,String> values)throws IOException{
        File root=new File(gameRoot,"GameFiles");
        File generated=new File(root,GENERATED),user=new File(root,USER);
        File[] files={new File(root,"Engine/Config/BaseSystemSettings.ini"),new File(root,"OLGame/Config/DefaultSystemSettings.ini"),generated,user};
        Map<File,byte[]> originals=new LinkedHashMap<>(),updated=new LinkedHashMap<>();
        File backup=new File(gameRoot,".launcher023-backup");Files.createDirectories(backup.toPath());
        for(int i=0;i<files.length;i++){
            File file=files[i];boolean existed=file.isFile();
            if(!existed&&i!=3)throw new IOException("Missing config: "+file);
            byte[] raw=Files.readAllBytes((existed?file:generated).toPath());
            byte[] next=patch(raw,values);verify(next,values);
            originals.put(file,existed?raw:null);updated.put(file,next);
            File copy=new File(backup,i+"-original.ini");if(existed&&!copy.exists())write(copy,raw);
        }
        List<File> done=new ArrayList<>();
        try{
            for(File f:files){Files.createDirectories(f.getParentFile().toPath());if(!Arrays.equals(originals.get(f),updated.get(f))){done.add(f);write(f,updated.get(f));}verify(Files.readAllBytes(f.toPath()),values);}
        }catch(IOException ex){
            for(File f:done)try{byte[] raw=originals.get(f);if(raw==null)Files.deleteIfExists(f.toPath());else write(f,raw);}catch(IOException rollback){ex.addSuppressed(rollback);}
            throw ex;
        }
    }

    static String decode(byte[] raw) throws IOException {
        int bom=0;Charset cs=StandardCharsets.UTF_8;
        if(raw.length>=2&&(raw[0]&255)==255&&(raw[1]&255)==254){bom=2;cs=StandardCharsets.UTF_16LE;}
        else if(raw.length>=2&&(raw[0]&255)==254&&(raw[1]&255)==255){bom=2;cs=StandardCharsets.UTF_16BE;}
        else if(raw.length>=3&&(raw[0]&255)==239&&(raw[1]&255)==187&&(raw[2]&255)==191)bom=3;
        if(bom==0)try{return cs.newDecoder().onMalformedInput(CodingErrorAction.REPORT).onUnmappableCharacter(CodingErrorAction.REPORT).decode(java.nio.ByteBuffer.wrap(raw)).toString();}catch(CharacterCodingException ex){return new String(raw,Charset.forName("windows-1252"));}return new String(raw,bom,raw.length-bom,cs);
    }
    static Map<String,String> readValues(File file)throws IOException {
        Map<String,String> values=new LinkedHashMap<>();
        boolean active=false;
        for(String line:decode(Files.readAllBytes(file.toPath())).split("\\r\\n|\\n|\\r")){
            Matcher section=SECTION.matcher(line);
            if(section.matches()){
                active=section.group(1).equalsIgnoreCase("SystemSettings");
            }else if(active && KEY.matcher(line.trim()).matches()){
                int eq=line.indexOf('=');
                values.put(line.substring(0,eq).trim().toLowerCase(Locale.ROOT),line.substring(eq+1).trim());
            }
        }
        return values;
    }
    static Map<String,String> actual(File gameRoot)throws IOException {
        return readValues(effective(new File(gameRoot,"GameFiles")));
    }
    static int actualQuality(Map<String,String> vals,String group){
        int custom=PRESETS.length;
        for(int i=0;i<custom;i++){
            Map<String,String> expected=selected(group.equals("T")?i:custom,group.equals("S")?i:custom,
                    group.equals("E")?i:custom,"100.000000");
            boolean match=true;
            Map<String,String> fixed=selected(custom,custom,custom,"100.000000");
            for(Map.Entry<String,String> setting:expected.entrySet()){
                if(fixed.containsKey(setting.getKey()))continue;
                String line=setting.getValue();
                if(!line.substring(line.indexOf('=')+1).equalsIgnoreCase(vals.get(setting.getKey()))){
                    match=false;break;
                }
            }
            if(match)return i;
        }
        return custom;
    }
    static String summary(File gameRoot)throws IOException {
        File root=new File(gameRoot,"GameFiles");
        Map<String,String> v=actual(gameRoot);
        return (effective(root).equals(new File(root,USER))?"Player settings":"Installed game settings")+
            "\nINI resolution "+v.get("resx")+" × "+v.get("resy")+"  |  Shadows "+v.get("dynamicshadows")+"  |  AO "+v.get("ambientocclusion")+
            "  |  Detail "+v.get("detailmode")+"  |  Anisotropy "+v.get("maxanisotropy");
    }
}
