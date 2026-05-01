#include "NeuralRenderingTextureModule.h"

#define LOCTEXT_NAMESPACE "FNeuralRenderingTextureModule"

void FNeuralRenderingTextureModule::StartupModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingTexture Module Started"));
}

void FNeuralRenderingTextureModule::ShutdownModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingTexture Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FNeuralRenderingTextureModule, NeuralRenderingTexture)
