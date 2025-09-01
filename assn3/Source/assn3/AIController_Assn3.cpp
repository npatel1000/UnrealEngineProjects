// Fill out your copyright notice in the Description page of Project Settings.


#include "AIController_Assn3.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"
#include "Components/SphereComponent.h"

AAIController_Assn3::AAIController_Assn3()
{
	PrimaryActorTick.bCanEverTick = true; //enable ticking
}

void AAIController_Assn3::AttachToPawn(APawn* InPawn)
{
	Super::AttachToPawn(InPawn);

	if (InPawn)
	{
		USphereComponent* NeighborhoodSphere = NewObject<USphereComponent>(InPawn); //create new SphereComponent for neighborhood detection
		NeighborhoodSphere->InitSphereRadius(NeighborhoodRadius); //set sphere radius to neighborhood radius
		NeighborhoodSphere->AttachToComponent(InPawn->GetRootComponent(), //attach sphere to root component of pawn
			FAttachmentTransformRules::KeepRelativeTransform);
		NeighborhoodSphere->RegisterComponent(); //register component

		NeighborhoodSphere->OnComponentBeginOverlap.AddDynamic(this, &AAIController_Assn3::OnNeighborBeginOverlap); //incase of overlap
		NeighborhoodSphere->OnComponentEndOverlap.AddDynamic(this, &AAIController_Assn3::OnNeighborEndOverlap);
	}
}

void AAIController_Assn3::OnNeighborBeginOverlap(UPrimitiveComponent* OverlappedComp, //called when another actor enters neighborhood
	AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != GetPawn())
	{
		NeighboringActors.Add(OtherActor); //add actor to set of neighbors
	}
}

void AAIController_Assn3::OnNeighborEndOverlap(UPrimitiveComponent* OverlappedComp, //called when actor leaves neighborhood
	AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor != GetPawn())
	{
		NeighboringActors.Remove(OtherActor); //remove actor from set of neighbors
	}
}

void AAIController_Assn3::Tick(float DeltaTime) //called to update behavior of ai controlled pawn
{
	Super::Tick(DeltaTime);

	if (!GetPawn()) //check validity
	{
		return;
	}

	FVector SteeringForce = FVector::ZeroVector; //initialize force vector

	for (AActor* Neighbor : NeighboringActors) //iterate through all neighboring actors
	{
		if (Neighbor)
		{
			FVector ToNeighbor = Neighbor->GetActorLocation() - GetPawn()->GetActorLocation(); //calculate vector to neighbor
			float Distance = ToNeighbor.Size();

			if (Distance < NeighborhoodRadius && Distance > KINDA_SMALL_NUMBER) //avoid if within neighborhood radius
			{
				SteeringForce -= (ToNeighbor.GetSafeNormal() / Distance) * AvoidanceStrength; //steer away from neighbor based on distance
			}
		}
	}

	GetPawn()->AddMovementInput(SteeringForce, DeltaTime); //apply steering force to pawn
}

