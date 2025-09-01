// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MazeActor.generated.h"

UCLASS()
class ASSN2_API AMazeActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMazeActor();

	virtual void OnConstruction(const FTransform& Transform) override; //called when actor is constructed or updated in editor

protected:
	UPROPERTY() //root component
	USceneComponent* RootSceneComponent;

	UPROPERTY() //mesh component for walls
	UInstancedStaticMeshComponent* InstancedMeshComponent;

	UPROPERTY() //mesh component for floor
	UStaticMeshComponent* FloorMeshComponent;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* Material;

	UPROPERTY(EditAnywhere) //seed for random maze generation
	int32 MazeSeed;

	void GenerateMaze(); //generate maze
	void AddSurroundingWalls(); //add surrounding walls

	void PlaceHorizontalWall(int32 x, int32 y); //place walls
	void PlaceVerticalWall(int32 x, int32 y);
};
