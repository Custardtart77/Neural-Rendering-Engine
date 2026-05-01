#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PostProcessVolume.h"
#include "NeuralDenoiserVolume.generated.h"

UCLASS()
class NEURALRENDERINGDENOISER_API ANeuralDenoiserVolume : public APostProcessVolume
{
	GENERATED_BODY()

public:
	ANeuralDenoiserVolume();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Neural Denoiser")
	bool bEnableDenoiser = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Neural Denoiser")
	FString ModelPath;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Neural Denoiser")
	float TemporalBlend = 0.1f;
};
