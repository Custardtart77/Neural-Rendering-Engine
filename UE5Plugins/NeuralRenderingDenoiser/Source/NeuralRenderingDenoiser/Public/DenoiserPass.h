#pragma once

#include "CoreMinimal.h"
#include "SceneViewExtension.h"
#include "Renderer/Public/PostProcess/PostProcessPass.h"
#include "DenoiserPass.generated.h"

UCLASS()
class NEURALRENDERINGDENOISER_API UDenoiserPass : public UObject
{
	GENERATED_BODY()

public:
	UDenoiserPass();

	UFUNCTION(BlueprintCallable, Category = "Denoiser")
	void EnableDenoiser(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Denoiser")
	void SetModelPath(const FString& InModelPath);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Denoiser")
	bool bEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Denoiser")
	float TemporalBlendFactor = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Denoiser")
	FString ModelPath;
};
