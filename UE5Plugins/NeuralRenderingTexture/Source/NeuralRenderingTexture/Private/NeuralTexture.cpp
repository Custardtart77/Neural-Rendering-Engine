#include "NeuralTexture.h"
#include "NeuralTextureProcessor.h"

UNeuralTexture::UNeuralTexture()
{
	InputTexture = nullptr;
	OutputScale = 4;
}

void UNeuralTexture::LoadModel(const FString& InModelPath)
{
	ModelPath = InModelPath;
	UE_LOG(LogTemp, Log, TEXT("Loading neural texture model from: %s"), *ModelPath);
}

void UNeuralTexture::GenerateTexture()
{
	if (!InputTexture)
	{
		UE_LOG(LogTemp, Warning, TEXT("Input texture not set"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("Generating neural texture with scale factor: %d"), OutputScale);
}

void UNeuralTexture::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	if (PropertyChangedEvent.MemberProperty && 
		PropertyChangedEvent.MemberProperty->GetFName() == GET_MEMBER_NAME_CHECKED(UNeuralTexture, InputTexture))
	{
		GenerateTexture();
	}
}
