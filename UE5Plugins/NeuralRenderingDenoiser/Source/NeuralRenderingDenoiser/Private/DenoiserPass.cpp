#include "DenoiserPass.h"

UDenoiserPass::UDenoiserPass()
{
	bEnabled = true;
	TemporalBlendFactor = 0.1f;
}

void UDenoiserPass::EnableDenoiser(bool bNewEnabled)
{
	bEnabled = bNewEnabled;
	UE_LOG(LogTemp, Log, TEXT("Denoiser %s"), bEnabled ? TEXT("Enabled") : TEXT("Disabled"));
}

void UDenoiserPass::SetModelPath(const FString& InModelPath)
{
	ModelPath = InModelPath;
	UE_LOG(LogTemp, Log, TEXT("Denoiser model path set to: %s"), *ModelPath);
}
