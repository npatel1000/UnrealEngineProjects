#include "VolumeImporterFactory.h"
#include "Engine/VolumeTexture.h"
#include "Misc/FileHelper.h"
#include "Logging/LogMacros.h"

DEFINE_LOG_CATEGORY_STATIC(LogVolumeImporter, Log, All);

UVolumeImporterFactory::UVolumeImporterFactory()
{
	Formats.Add(TEXT("nrrd;NRRD Volume"));
	Formats.Add(TEXT("nhdr;NRRD Volume"));
	SupportedClass = UVolumeTexture::StaticClass();
	bEditorImport = true;
}

UObject* UVolumeImporterFactory::FactoryCreateFile(
	UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags,
	const FString& Filename, const TCHAR* Parms, FFeedbackContext* Warn,
	bool& bOutOperationCanceled)
{
	FString HeaderContent;
	if (!FFileHelper::LoadFileToString(HeaderContent, *Filename))
	{
		UE_LOG(LogVolumeImporter, Error, TEXT("Failed to load file: %s"), *Filename);
		return nullptr;
	}

	TArray<FString> Lines;
	HeaderContent.ParseIntoArrayLines(Lines);

	int32 Dimension = 0;
	FString DataType;
	TArray<int32> Sizes;
	FString DataFile;

	for (const FString& Line : Lines)
	{
		if (Line.StartsWith(TEXT("dimension:")))
		{
			Dimension = FCString::Atoi(*Line.RightChop(10).TrimStart());
			if (Dimension != 3)
			{
				UE_LOG(LogVolumeImporter, Error, TEXT("Unsupported dimension: %d"), Dimension);
				return nullptr;
			}
		}
		else if (Line.StartsWith(TEXT("type:")))
		{
			DataType = Line.RightChop(5).TrimStart();
			if (DataType != TEXT("uint8"))
			{
				UE_LOG(LogVolumeImporter, Error, TEXT("Unsupported data type: %s"), *DataType);
				return nullptr;
			}
		}
		else if (Line.StartsWith(TEXT("sizes:")))
		{
			FString SizeValues = Line.RightChop(6).TrimStart();
			TArray<FString> SizeStrings;
			SizeValues.ParseIntoArray(SizeStrings, TEXT(" "));
			for (const FString& SizeStr : SizeStrings)
			{
				Sizes.Add(FCString::Atoi(*SizeStr));
			}
		}
		else if (Line.StartsWith(TEXT("data file:")))
		{
			DataFile = Line.RightChop(10).TrimStart();
		}
	}

	FString DataFilePath = FPaths::Combine(FPaths::GetPath(Filename), DataFile);
	TArray<uint8> RawData;
	if (!FFileHelper::LoadFileToArray(RawData, *DataFilePath))
	{
		UE_LOG(LogVolumeImporter, Error, TEXT("Failed to load raw data file: %s"), *DataFilePath);
		return nullptr;
	}

	UVolumeTexture* VolumeTexture = NewObject<UVolumeTexture>(InParent, InClass, InName, Flags);
	VolumeTexture->Source.Init(Sizes[0], Sizes[1], Sizes[2], 1, TSF_G8, RawData.GetData());
	VolumeTexture->SRGB = false;
	VolumeTexture->MipGenSettings = TMGS_NoMipmaps;
	VolumeTexture->UpdateResource();

	return VolumeTexture;
}
