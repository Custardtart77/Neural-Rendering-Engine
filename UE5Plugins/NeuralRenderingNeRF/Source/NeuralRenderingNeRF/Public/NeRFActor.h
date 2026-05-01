#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NeRFActor.generated.h"

UCLASS()
class NEURALRENDERINGNERF_API ANeRFActor : public AActor
{
	GENERATED_BODY()

public:
	ANeRFActor();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeRF")
	FString ModelPath;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeRF")
	int32 NumSamples = 128;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeRF")
	bool bEnableAcceleration = true;

	UFUNCTION(BlueprintCallable, Category = "NeRF")
	void LoadModel(FString InModelPath);

	UFUNCTION(BlueprintCallable, Category = "NeRF")
	void RenderFrame();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UMaterialInterface* NeRFMaterial;

	class UNeRFRenderer* Renderer;
};
