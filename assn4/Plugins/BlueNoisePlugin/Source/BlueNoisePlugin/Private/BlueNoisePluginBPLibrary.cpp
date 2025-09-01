// Copyright Epic Games, Inc. All Rights Reserved.

#include "BlueNoisePluginBPLibrary.h"
#include "BlueNoisePlugin.h"

FBlueNoiseData UBlueNoisePluginBPLibrary::CreateBlueNoiseData(int32 Seed, FVector2D MinBounds, FVector2D MaxBounds, int32 NumPoints) {
	FBlueNoiseData Data;
	Data.RandomStream.Initialize(Seed);
	Data.MinBounds = MinBounds;
	Data.MaxBounds = MaxBounds;

	FVector2D FirstPoint = FVector2D(Data.RandomStream.FRandRange(MinBounds.X, MaxBounds.X), //place first point randomly
		Data.RandomStream.FRandRange(MinBounds.Y, MaxBounds.Y));
	Data.Points.Add(FirstPoint);

	for (int32 i = 1; i < NumPoints; ++i) { //implementing mitchell's best candidate algorithm
		float MaxDist = 0.0f;
		FVector2D BestCandidate;

		for (int32 j = 0; j < 5 * i; ++j) {
			FVector2D Candidate = FVector2D(Data.RandomStream.FRandRange(MinBounds.X, MaxBounds.X),
				Data.RandomStream.FRandRange(MinBounds.Y, MaxBounds.Y));
			float MinDistToPoint = FLT_MAX;

			for (const FVector2D& Point : Data.Points) {
				float Dist = FVector2D::DistSquared(Candidate, Point);
				MinDistToPoint = FMath::Min(MinDistToPoint, Dist);
			}

			if (MinDistToPoint > MaxDist) {
				MaxDist = MinDistToPoint;
				BestCandidate = Candidate;
			}
		}

		Data.Points.Add(BestCandidate);
	}

	return Data;
}

FVector2D UBlueNoisePluginBPLibrary::GenerateBlueNoisePoint(const FBlueNoiseData& BlueNoiseData) {
	if (BlueNoiseData.Points.Num() > 0) {
		int32 Index = BlueNoiseData.RandomStream.RandRange(0, BlueNoiseData.Points.Num() - 1);
		return BlueNoiseData.Points[Index];
	}
	return FVector2D::ZeroVector;
}