#include "NeuralRenderingNeRFModule.h"

#define LOCTEXT_NAMESPACE "FNeuralRenderingNeRFModule"

void FNeuralRenderingNeRFModule::StartupModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingNeRF Module Started"));
}

void FNeuralRenderingNeRFModule::ShutdownModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingNeRF Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FNeuralRenderingNeRFModule, NeuralRenderingNeRF)
