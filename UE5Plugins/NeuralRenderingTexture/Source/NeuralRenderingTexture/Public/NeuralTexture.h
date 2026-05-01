#pragma once

#include "CoreMinimal.h"
#include "Engine/Texture.h"
#include "NeuralTexture.generated.h"

UCLASS()
class NEURALRENDERINGTEXTURE_API UNeuralTexture : public UTexture
{
	GENERATED_BODY()

public:
	UNeuralTexture();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Neural Texture")
	class UTexture2D* InputTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Neural Texture")
	int32 OutputScale = 4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Neural Texture")
	FString ModelPath;

	UFUNCTION(BlueprintCallable, Category = "Neural Texture")
	void LoadModel(const FString& InModelPath);

	UFUNCTION(BlueprintCallable, Category = "Neural Texture")
	void GenerateTexture();

protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
};
