#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "VolumeImporterFactory.generated.h"

UCLASS()
class VOLUMEIMPORTERPLUGIN_API UVolumeImporterFactory : public UFactory
{
	GENERATED_BODY()

public:
	UVolumeImporterFactory();

	virtual UObject* FactoryCreateFile(
		UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags,
		const FString& Filename, const TCHAR* Parms, FFeedbackContext* Warn,
		bool& bOutOperationCanceled) override;
};
