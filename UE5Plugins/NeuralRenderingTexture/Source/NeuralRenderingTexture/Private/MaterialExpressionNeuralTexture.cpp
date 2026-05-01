#include "MaterialExpressionNeuralTexture.h"
#include "MaterialCompiler.h"

UMaterialExpressionNeuralTexture::UMaterialExpressionNeuralTexture(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Texture = nullptr;
	Scale = 4.0f;
}

#if WITH_EDITOR
int32 UMaterialExpressionNeuralTexture::Compile(class FMaterialCompiler* Compiler, int32 OutputIndex)
{
	if (!Texture)
	{
		return Compiler->Error(TEXT("Texture not set"));
	}

	return Compiler->TextureSample(Texture);
}

void UMaterialExpressionNeuralTexture::GetCaption(TArray<FString>& OutCaptions) const
{
	OutCaptions.Add(TEXT("Neural Texture"));
}
#endif
