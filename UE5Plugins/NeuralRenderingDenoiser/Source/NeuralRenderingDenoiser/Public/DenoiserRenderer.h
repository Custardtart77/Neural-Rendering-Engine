#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "DenoiserRenderer.generated.h"

UCLASS()
class NEURALRENDERINGDENOISER_API UDenoiserRenderer : public UObject
{
	GENERATED_BODY()

public:
	UDenoiserRenderer();

	UFUNCTION(BlueprintCallable, Category = "Denoiser")
	void Initialize(const FString& ModelPath);

	UFUNCTION(BlueprintCallable, Category = "Denoiser")
	void ProcessTexture(class UTextureRenderTarget2D* InputTexture, class UTextureRenderTarget2D* OutputTexture);

	UFUNCTION(BlueprintCallable, Category = "Denoiser")
	void SetTemporalBlend(float BlendFactor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Denoiser")
	bool bUseTemporalReprojection = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Denoiser")
	float TemporalBlendFactor = 0.1f;

private:
	bool bInitialized;
	class UTexture2D* PreviousFrameTexture;
};
