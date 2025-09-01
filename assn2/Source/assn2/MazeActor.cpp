// Fill out your copyright notice in the Description page of Project Settings.


#include "MazeActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Math/RandomStream.h"

// Sets default values
AMazeActor::AMazeActor()
{
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent")); //initialize root component
	RootComponent = RootSceneComponent;
	
	InstancedMeshComponent = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("MeshComponent")); //initialize mesh component and attach it to root component
	InstancedMeshComponent->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Plane.Plane")); //load cubes
	if (MeshAsset.Succeeded())
	{
		InstancedMeshComponent->SetStaticMesh(MeshAsset.Object);
	}

	FloorMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorComponent")); //initialize floor
	FloorMeshComponent->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> FloorAsset(TEXT("/Engine/BasicShapes/Plane.Plane")); //create floor
	if (FloorAsset.Succeeded())
	{
		FloorMeshComponent->SetStaticMesh(FloorAsset.Object);
	}

	MazeSeed = 12345; //default seed
}

void AMazeActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (Material) //apply material if set
	{
		InstancedMeshComponent->SetMaterial(0, Material);
		FloorMeshComponent->SetMaterial(0, Material);
	}

	InstancedMeshComponent->ClearInstances(); //clear old instances before adding

	FloorMeshComponent->SetRelativeScale3D(FVector(5.0f, 5.0f, 1.0f)); //place floor
	FloorMeshComponent->SetRelativeLocation(FVector(0, 0, -1.0f));

	GenerateMaze(); //generate maze

	AddSurroundingWalls(); //add surrounding walls
}

void AMazeActor::GenerateMaze()
{
	FRandomStream RandomStream(MazeSeed);

	for (int32 x = -2; x < 3; ++x) //random walls
	{
		for (int32 y = -2; y < 3; ++y)
		{
			if (RandomStream.FRand() > 0.5f) //randomly place horizontal and vertical walls
			{
				PlaceHorizontalWall(x, y);
			}
			else
			{
				PlaceVerticalWall(x, y);
			}
		}
	}
}

void AMazeActor::PlaceHorizontalWall(int32 x, int32 y) //align horizontal walls on X/Z plane
{
	FTransform WallTransform(FRotator(0, 90, 90), FVector(x * 100, y * 100, 50), FVector(1.0f, 1.0f, 1.0f));
	InstancedMeshComponent->AddInstance(WallTransform);
}

void AMazeActor::PlaceVerticalWall(int32 x, int32 y) //align vertical walls on Y/Z plane
{
	FTransform WallTransform(FRotator(90, 0, 0), FVector(x * 100 + 50, y * 100, 50), FVector(1.0f, 1.0f, 1.0f));
	InstancedMeshComponent->AddInstance(WallTransform);
}

void AMazeActor::AddSurroundingWalls()
{
	FVector Scale(1.25f, 5.0f, 1.0f); //add walls around maze

	FTransform TopWallTransform(FRotator(90, 0, 90), FVector(0, 250, 50), Scale);
	InstancedMeshComponent->AddInstance(TopWallTransform);

	FTransform BottomWallTransform(FRotator(90, 0, 90), FVector(0, -250, 50), Scale);
	InstancedMeshComponent->AddInstance(BottomWallTransform);

	Scale = FVector(5.0f, 1.25f, 1.0f);
	FTransform LeftWallTransform(FRotator(0, 90, 90), FVector(-250, 0, 50), Scale);
	InstancedMeshComponent->AddInstance(LeftWallTransform);

	FTransform RightWallTransform(FRotator(0, 90, 90), FVector(250, 0, 50), Scale);
	InstancedMeshComponent->AddInstance(RightWallTransform);
}
