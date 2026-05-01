#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NeuralTextureProcessor.generated.h"

UCLASS()
class NEURALRENDERINGTEXTURE_API UNeuralTextureProcessor : public UObject
{
	GENERATED_BODY()

public:
	UNeuralTextureProcessor();

	UFUNCTION(BlueprintCallable, Category = "Neural Texture")
	void Initialize(const FString& ModelPath);

	UFUNCTION(BlueprintCallable, Category = "Neural Texture")
	class UTexture2D* ProcessTexture(class UTexture2D* InputTexture, int32 ScaleFactor);

	UFUNCTION(BlueprintCallable, Category = "Neural Texture")
	void ProcessTextureAsync(class UTexture2D* InputTexture, int32 ScaleFactor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Neural Texture")
	FString ModelPath;

private:
	bool bInitialized;
};
