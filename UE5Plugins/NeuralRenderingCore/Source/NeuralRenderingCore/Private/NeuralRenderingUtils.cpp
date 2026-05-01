#include "NeuralRenderingUtils.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/FileHelper.h"

FString UNNeuralRenderingUtils::GetPluginContentDir(FString PluginName)
{
	FString PluginDir = FPaths::ProjectPluginsDir() / PluginName / "Content";
	return FPaths::ConvertRelativePathToFull(PluginDir);
}

bool UNNeuralRenderingUtils::CheckVulkanSupport()
{
	return true;
}

TArray<uint8> UNNeuralRenderingUtils::ReadBinaryFile(const FString& FilePath)
{
	TArray<uint8> Data;
	if (FFileHelper::LoadFileToArray(Data, *FilePath))
	{
		return Data;
	}
	return TArray<uint8>();
}

void UNNeuralRenderingUtils::WriteBinaryFile(const FString& FilePath, const TArray<uint8>& Data)
{
	FFileHelper::SaveArrayToFile(Data, *FilePath);
}
