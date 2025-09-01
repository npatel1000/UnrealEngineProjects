#include "CustomVolumeTextureFactory.h"
#include "Misc/ScopedSlowTask.h"
#include "Engine/VolumeTexture.h"
#include "Misc/FileHelper.h"
#include "Logging/LogMacros.h"
#include "Engine/Texture.h"

UCustomVolumeTextureFactory::UCustomVolumeTextureFactory()
{
	SupportedClass = UVolumeTexture::StaticClass();
	bCreateNew = false;
	bEditorImport = true;
	Formats.Add(TEXT("nhdr;NRRD Detached Header"));
}

UObject* UCustomVolumeTextureFactory::FactoryCreateFile(
	UClass* InClass,
	UObject* InParent,
	FName InName,
	EObjectFlags Flags,
	const FString& Filename,
	const TCHAR* Parms,
	FFeedbackContext* Warn,
	bool& bOutOperationCanceled)
{
	FScopedSlowTask SlowTask(100.0f, FText::FromString("Importing Volume Texture..."));
	SlowTask.MakeDialog(true);

	SlowTask.EnterProgressFrame(10.0f, FText::FromString("Reading Header File"));

	FString HeaderFileContent;
	if (!FFileHelper::LoadFileToString(HeaderFileContent, *Filename))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load header file: %s"), *Filename);
		return nullptr;
	}

	TMap<FString, FString> HeaderDataMap;
	TArray<FString> Lines;
	HeaderFileContent.ParseIntoArrayLines(Lines);

	for (const FString& Line : Lines)
	{
		if (Line.StartsWith("#") || Line.TrimStart().IsEmpty())
		{
			continue;
		}

		FString Key, Value;
		if (Line.Split(TEXT(":"), &Key, &Value))
		{
			HeaderDataMap.Add(Key.TrimStartAndEnd(), Value.TrimStartAndEnd());
		}
	}

	FString* FoundType = HeaderDataMap.Find(TEXT("type"));
	FString* FoundSizes = HeaderDataMap.Find(TEXT("sizes"));
	FString* FoundDataFile = HeaderDataMap.Find(TEXT("data file"));

	if (!FoundType || !FoundSizes || !FoundDataFile)
	{
		UE_LOG(LogTemp, Error, TEXT("Header file missing required fields."));
		return nullptr;
	}

	FString Type = *FoundType;
	FString Sizes = *FoundSizes;
	FString DataFile = *FoundDataFile;

	if (!Type.Equals("uint8") && !Type.Equals("uint16"))
	{
		UE_LOG(LogTemp, Error, TEXT("Unsupported type: %s"), *Type);
		return nullptr;
	}

	SlowTask.EnterProgressFrame(30.0f, FText::FromString("Loading Binary Data..."));

	TArray<FString> SizeValues;
	Sizes.ParseIntoArray(SizeValues, TEXT(" "));
	if (SizeValues.Num() != 3)
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid sizes field."));
		return nullptr;
	}

	int32 Width = FCString::Atoi(*SizeValues[0]);
	int32 Height = FCString::Atoi(*SizeValues[1]);
	int32 Depth = FCString::Atoi(*SizeValues[2]);

	if (Width <= 0 || Height <= 0 || Depth <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid volume dimensions."));
		return nullptr;
	}

	FString DataFilePath = FPaths::Combine(FPaths::GetPath(Filename), DataFile);
	TArray<uint8> BinaryData;
	if (!FFileHelper::LoadFileToArray(BinaryData, *DataFilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load binary data file: %s"), *DataFilePath);
		return nullptr;
	}

	SlowTask.EnterProgressFrame(50.0f, FText::FromString("Creating Volume Texture Asset..."));

	UVolumeTexture* VolumeTexture = NewObject<UVolumeTexture>(InParent, InClass, InName, Flags);
	if (!VolumeTexture)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create volume texture asset."));
		return nullptr;
	}

	ETextureSourceFormat Format = Type.Equals("uint8") ? TSF_G8 : TSF_G16;
	VolumeTexture->Source.Init(Width, Height, Depth, 1, Format, BinaryData.GetData());
	VolumeTexture->UpdateResource();

	UE_LOG(LogTemp, Log, TEXT("Successfully imported volume texture: %s"), *InName.ToString());

	SlowTask.EnterProgressFrame(10.0f, FText::FromString("Finalizing..."));

	return VolumeTexture;
}
