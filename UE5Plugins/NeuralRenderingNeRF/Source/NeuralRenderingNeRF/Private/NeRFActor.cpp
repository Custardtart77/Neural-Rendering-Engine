#include "NeRFActor.h"
#include "NeRFRenderer.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/Material.h"
#include "UObject/ConstructorHelpers.h"

ANeRFActor::ANeRFActor()
{
	PrimaryActorTick.bCanEverTick = true;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialFinder(TEXT("/NeuralRenderingNeRF/Materials/M_NeRF"));
	if (MaterialFinder.Succeeded())
	{
		NeRFMaterial = MaterialFinder.Object;
	}

	Renderer = nullptr;
}

void ANeRFActor::BeginPlay()
{
	Super::BeginPlay();

	if (!ModelPath.IsEmpty())
	{
		LoadModel(ModelPath);
	}
}

void ANeRFActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Renderer)
	{
		Renderer->RenderFrame();
	}
}

void ANeRFActor::LoadModel(FString InModelPath)
{
	ModelPath = InModelPath;

	if (!Renderer)
	{
		Renderer = NewObject<UNeRFRenderer>(this);
	}

	Renderer->LoadModel(ModelPath);
}

void ANeRFActor::RenderFrame()
{
	if (Renderer)
	{
		Renderer->RenderFrame();
	}
}
