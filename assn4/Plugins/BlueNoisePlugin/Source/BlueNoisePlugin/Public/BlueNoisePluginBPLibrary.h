// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "BlueNoisePluginBPLibrary.generated.h"

/* 
*	Function library class.
*	Each function in it is expected to be static and represents blueprint node that can be called in any blueprint.
*
*	When declaring function you can define metadata for the node. Key function specifiers will be BlueprintPure and BlueprintCallable.
*	BlueprintPure - means the function does not affect the owning object in any way and thus creates a node without Exec pins.
*	BlueprintCallable - makes a function which can be executed in Blueprints - Thus it has Exec pins.
*	DisplayName - full name of the node, shown when you mouse over the node and in the blueprint drop down menu.
*				Its lets you name the node using characters not allowed in C++ function names.
*	CompactNodeTitle - the word(s) that appear on the node.
*	Keywords -	the list of keywords that helps you to find node when you search for it using Blueprint drop-down menu. 
*				Good example is "Print String" node which you can find also by using keyword "log".
*	Category -	the category your node will be under in the Blueprint drop-down menu.
*
*	For more info on custom blueprint nodes visit documentation:
*	https://wiki.unrealengine.com/Custom_Blueprint_Node_Creation
*/
USTRUCT(BlueprintType) //store blue noise points and configuration
struct FBlueNoiseData {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Blue Noise")
	TArray<FVector2D> Points;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Blue Noise")
	FRandomStream RandomStream;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Blue Noise")
	FVector2D MinBounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Blue Noise")
	FVector2D MaxBounds;

	FBlueNoiseData()
		: MinBounds(FVector2D(-1000.0f, -1000.0f)),
		MaxBounds(FVector2D(1000.0f, 1000.0f))
	{}
};

UCLASS()
class BLUENOISEPLUGIN_API UBlueNoisePluginBPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Blue Noise") //blueprint node for creating blue noise data
	static FBlueNoiseData CreateBlueNoiseData(int32 Seed, FVector2D MinBounds, FVector2D MaxBounds, int32 NumPoints);

	UFUNCTION(BlueprintCallable, Category = "Blue Noise") //blueprint node for generating a single blue noise point
	static FVector2D GenerateBlueNoisePoint(const FBlueNoiseData& BlueNoiseData);
};