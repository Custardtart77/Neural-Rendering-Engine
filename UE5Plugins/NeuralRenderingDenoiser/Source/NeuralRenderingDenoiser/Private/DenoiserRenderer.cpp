#include "DenoiserRenderer.h"
#include "Engine/TextureRenderTarget2D.h"

UDenoiserRenderer::UDenoiserRenderer()
{
	bInitialized = false;
	bUseTemporalReprojection = true;
	TemporalBlendFactor = 0.1f;
	PreviousFrameTexture = nullptr;
}

void UDenoiserRenderer::Initialize(const FString& ModelPath)
{
	bInitialized = true;
	UE_LOG(LogTemp, Log, TEXT("Denoiser renderer initialized with model: %s"), *ModelPath);
}

void UDenoiserRenderer::ProcessTexture(UTextureRenderTarget2D* InputTexture, UTextureRenderTarget2D* OutputTexture)
{
	if (!bInitialized || !InputTexture || !OutputTexture)
	{
		return;
	}
}

void UDenoiserRenderer::SetTemporalBlend(float BlendFactor)
{
	TemporalBlendFactor = BlendFactor;
}
