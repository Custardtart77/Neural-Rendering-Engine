#include "NeuralRenderingDenoiserModule.h"

#define LOCTEXT_NAMESPACE "FNeuralRenderingDenoiserModule"

void FNeuralRenderingDenoiserModule::StartupModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingDenoiser Module Started"));
}

void FNeuralRenderingDenoiserModule::ShutdownModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingDenoiser Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FNeuralRenderingDenoiserModule, NeuralRenderingDenoiser)
