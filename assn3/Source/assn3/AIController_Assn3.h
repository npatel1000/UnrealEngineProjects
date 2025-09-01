// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Components/SphereComponent.h"
#include "AIController_Assn3.generated.h"

/**
 *
 */
UCLASS()
class ASSN3_API AAIController_Assn3 : public AAIController
{
	GENERATED_BODY()

public:
	AAIController_Assn3();

	virtual void Tick(float DeltaTime) override;

	virtual void AttachToPawn(APawn* InPawn) override; //called when controller is attached to pawn

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") //radius for detecting neighbors
		float NeighborhoodRadius = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") //avoidance strength
		float AvoidanceStrength = 1.0f;

	TSet<AActor*> NeighboringActors; //set of neighboring actors

	UFUNCTION()
	void OnNeighborBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, //handle when another actor starts overlaping with neighbor
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnNeighborEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, //handle when another actor stops overlapping with neighbor
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
