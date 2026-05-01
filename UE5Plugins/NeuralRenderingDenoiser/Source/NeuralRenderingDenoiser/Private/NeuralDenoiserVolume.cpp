#include "NeuralDenoiserVolume.h"
#include "DenoiserPass.h"

ANeuralDenoiserVolume::ANeuralDenoiserVolume()
{
	PrimaryActorTick.bCanEverTick = false;
	bEnabled = true;
	bUnbound = true;
}

void ANeuralDenoiserVolume::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("Neural Denoiser Volume activated"));
}
