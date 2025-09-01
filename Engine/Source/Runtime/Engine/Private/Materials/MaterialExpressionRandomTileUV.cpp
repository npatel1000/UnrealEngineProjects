#include "MaterialExpressionRandomTileUV.h"
#include "MaterialCompiler.h"

UMaterialExpressionRandomTileUV::UMaterialExpressionRandomTileUV(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	EdgeColorsX = 2;
	EdgeColorsY = 2;
}

void UMaterialExpressionRandomTileUV::GetCaption(TArray<FString>& OutCaptions) const
{
	OutCaptions.Add(FString::Printf(TEXT("Random Tile UV\n[%d, %d]"), EdgeColorsX, EdgeColorsY));
}

int32 UMaterialExpressionRandomTileUV::Compile(FMaterialCompiler* Compiler, int32 OutputIndex)
{
	int32 UVIndex = UV.Expression ? UV.Compile(Compiler) : Compiler->TextureCoordinate(0);
	int32 SeedIndex = Seed.Expression ? Seed.Compile(Compiler) : Compiler->Constant(0);
	return Compiler->CustomOutput(UVIndex, SeedIndex, EdgeColorsX, EdgeColorsY, TEXT("RandomTileUV"));
}
