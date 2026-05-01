#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NeuralRenderingUtils.generated.h"

UCLASS()
class NEURALRENDERINGCORE_API UNNeuralRenderingUtils : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Neural Rendering")
	static FString GetPluginContentDir(FString PluginName);

	UFUNCTION(BlueprintCallable, Category = "Neural Rendering")
	static bool CheckVulkanSupport();

	UFUNCTION(BlueprintCallable, Category = "Neural Rendering")
	static TArray<uint8> ReadBinaryFile(const FString& FilePath);

	UFUNCTION(BlueprintCallable, Category = "Neural Rendering")
	static void WriteBinaryFile(const FString& FilePath, const TArray<uint8>& Data);
};
