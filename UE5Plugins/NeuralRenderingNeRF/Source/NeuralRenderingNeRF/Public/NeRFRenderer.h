#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NeRFRenderer.generated.h"

UCLASS()
class NEURALRENDERINGNERF_API UNeRFRenderer : public UObject
{
	GENERATED_BODY()

public:
	UNeRFRenderer();

	UFUNCTION(BlueprintCallable, Category = "NeRF")
	void LoadModel(const FString& ModelPath);

	UFUNCTION(BlueprintCallable, Category = "NeRF")
	void RenderFrame();

	UFUNCTION(BlueprintCallable, Category = "NeRF")
	void SetCameraPosition(FVector Position);

	UFUNCTION(BlueprintCallable, Category = "NeRF")
	void SetCameraRotation(FRotator Rotation);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeRF")
	int32 NumSamples = 128;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeRF")
	float NearClip = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeRF")
	float FarClip = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeRF")
	bool bEnableAcceleration = true;

private:
	FVector CameraPosition;
	FRotator CameraRotation;
	bool bModelLoaded;
};
