#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "CustomVolumeTextureFactory.generated.h"

UCLASS()
class VOLUMEIMPORTERPLUGIN_API UCustomVolumeTextureFactory : public UFactory
{
	GENERATED_BODY()

public:
	UCustomVolumeTextureFactory();

	virtual UObject* FactoryCreateFile(
		UClass* InClass,
		UObject* InParent,
		FName InName,
		EObjectFlags Flags,
		const FString& Filename,
		const TCHAR* Parms,
		FFeedbackContext* Warn,
		bool& bOutOperationCanceled) override;
};
