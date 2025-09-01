// Copyright Epic Games, Inc. All Rights Reserved.

#include "VolumeImporterPlugin.h"
#include "AssetToolsModule.h"
#include "IAssetTools.h"
#include "VolumeImporterFactory.h"

#define LOCTEXT_NAMESPACE "FVolumeImporterPluginModule"

void FVolumeImporterPluginModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	UE_LOG(LogTemp, Log, TEXT("VolumeImporterPlugin module started."));
}

void FVolumeImporterPluginModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UE_LOG(LogTemp, Log, TEXT("VolumeImporterPlugin module shutting down."));
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FVolumeImporterPluginModule, VolumeImporterPlugin)