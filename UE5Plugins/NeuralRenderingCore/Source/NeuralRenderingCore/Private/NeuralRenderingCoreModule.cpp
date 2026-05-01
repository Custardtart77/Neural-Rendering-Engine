#include "NeuralRenderingCoreModule.h"

#define LOCTEXT_NAMESPACE "FNeuralRenderingCoreModule"

void FNeuralRenderingCoreModule::StartupModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingCore Module Started"));
}

void FNeuralRenderingCoreModule::ShutdownModule()
{
	UE_LOG(LogTemp, Log, TEXT("NeuralRenderingCore Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FNeuralRenderingCoreModule, NeuralRenderingCore)
