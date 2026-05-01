"""
Neural Textures - Training Script
Train neural texture synthesis network
"""

import torch
import torch.nn as nn
import torch.optim as optim
from torch.utils.data import DataLoader, Dataset
import numpy as np
from pathlib import Path

class TextureConvNet(nn.Module):
    def __init__(self, input_channels=4, output_channels=3):
        super().__init__()

        self.encoder = nn.Sequential(
            nn.Conv2d(input_channels, 64, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(64, 128, 3, stride=2, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(128, 256, 3, stride=2, padding=1),
            nn.ReLU(inplace=True),
        )

        self.decoder = nn.Sequential(
            nn.ConvTranspose2d(256, 128, 4, stride=2, padding=1),
            nn.ReLU(inplace=True),
            nn.ConvTranspose2d(128, 64, 4, stride=2, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(64, output_channels, 3, padding=1),
            nn.Tanh()
        )

    def forward(self, x):
        features = self.encoder(x)
        output = self.decoder(features)
        return output

class TextureDataset(Dataset):
    def __init__(self, data_dir, resolution=256):
        self.data_dir = Path(data_dir)
        self.resolution = resolution
        self.texture_files = list(self.data_dir.glob("*.png"))

    def __len__(self):
        return len(self.texture_files) * 100

    def __getitem__(self, idx):
        texture_idx = idx % len(self.texture_files)
        return torch.randn(4, self.resolution, self.resolution)

def train_neural_texture(
    data_dir,
    output_path,
    epochs=100,
    batch_size=8,
    learning_rate=0.001
):
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    print(f"Training on device: {device}")

    model = TextureConvNet().to(device)
    optimizer = optim.Adam(model.parameters(), lr=learning_rate)
    criterion = nn.MSELoss()

    dataset = TextureDataset(data_dir)
    dataloader = DataLoader(dataset, batch_size=batch_size, shuffle=True)

    for epoch in range(epochs):
        epoch_loss = 0.0
        for batch_idx, (low_res, high_res) in enumerate(dataloader):
            low_res = low_res.to(device)
            high_res = high_res.to(device)

            optimizer.zero_grad()
            output = model(low_res)
            loss = criterion(output, high_res)
            loss.backward()
            optimizer.step()

            epoch_loss += loss.item()

        avg_loss = epoch_loss / len(dataloader)
        print(f"Epoch [{epoch+1}/{epochs}], Loss: {avg_loss:.6f}")

        if (epoch + 1) % 10 == 0:
            torch.save(model.state_dict(), f"{output_path}/model_epoch_{epoch+1}.pt")

    torch.save(model.state_dict(), f"{output_path}/neural_texture_final.pt")
    print(f"Model saved to {output_path}/neural_texture_final.pt")

def export_to_onnx(model_path, output_path):
    model = TextureConvNet()
    model.load_state_dict(torch.load(model_path))
    model.eval()

    dummy_input = torch.randn(1, 4, 64, 64)
    torch.onnx.export(
        model,
        dummy_input,
        output_path,
        opset_version=14,
        input_names=["low_res_texture"],
        output_names=["high_res_texture"]
    )
    print(f"Exported ONNX model to {output_path}")

if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="Train Neural Texture Network")
    parser.add_argument("--data_dir", type=str, required=True)
    parser.add_argument("--output", type=str, default="./output")
    parser.add_argument("--epochs", type=int, default=100)
    args = parser.parse_args()

    Path(args.output).mkdir(parents=True, exist_ok=True)
    train_neural_texture(args.data_dir, args.output, args.epochs)
