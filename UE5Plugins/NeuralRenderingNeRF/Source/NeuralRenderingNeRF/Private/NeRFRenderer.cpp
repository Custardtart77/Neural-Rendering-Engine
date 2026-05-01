#include "NeRFRenderer.h"

UNeRFRenderer::UNeRFRenderer()
{
	CameraPosition = FVector::ZeroVector;
	CameraRotation = FRotator::ZeroRotator;
	bModelLoaded = false;
}

void UNeRFRenderer::LoadModel(const FString& ModelPath)
{
	UE_LOG(LogTemp, Log, TEXT("Loading NeRF model from: %s"), *ModelPath);
	bModelLoaded = true;
}

void UNeRFRenderer::RenderFrame()
{
	if (!bModelLoaded)
	{
		return;
	}
}

void UNeRFRenderer::SetCameraPosition(FVector Position)
{
	CameraPosition = Position;
}

void UNeRFRenderer::SetCameraRotation(FRotator Rotation)
{
	CameraRotation = Rotation;
}
