#pragma once

#include "CoreMinimal.h"
#include "Materials/MaterialExpressionCustom.h"
#include "MaterialExpressionNeuralTexture.generated.h"

UCLASS()
class NEURALRENDERINGTEXTURE_API UMaterialExpressionNeuralTexture : public UMaterialExpressionCustom
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Neural Texture")
	class UTexture2D* Texture;

	UPROPERTY(EditAnywhere, Category = "Neural Texture")
	float Scale = 4.0f;

#if WITH_EDITOR
	virtual int32 Compile(class FMaterialCompiler* Compiler, int32 OutputIndex) override;
	virtual void GetCaption(TArray<FString>& OutCaptions) const override;
#endif
};
