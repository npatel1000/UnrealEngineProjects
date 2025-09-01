#pragma once

#include "CoreMinimal.h"
#include "Materials/MaterialExpression.h"
#include "MaterialExpressionRandomTileUV.generated.h"

UCLASS()
class ENGINE_API UMaterialExpressionRandomTileUV : public UMaterialExpression
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY()
	FExpressionInput UV;

	UPROPERTY()
	FExpressionInput Seed;

	UPROPERTY(EditAnywhere, Category = TileUV)
	int32 EdgeColorsX;

	UPROPERTY(EditAnywhere, Category = TileUV)
	int32 EdgeColorsY;

	virtual void GetCaption(TArray<FString>& OutCaptions) const override;
	virtual int32 Compile(FMaterialCompiler* Compiler, int32 OutputIndex) override;
};