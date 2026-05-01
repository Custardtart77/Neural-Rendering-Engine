"""
AI Ray Tracing Denoiser - U-Net Based Real-time Denoiser
Temporal reprojection with deep learning for path tracing noise reduction
"""

import torch
import torch.nn as nn
import torch.nn.functional as F

class UNetDenoiser(nn.Module):
    def __init__(self, in_channels=8, out_channels=3):
        super().__init__()

        self.enc1 = nn.Sequential(
            nn.Conv2d(in_channels, 64, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(64, 64, 3, padding=1),
            nn.ReLU(inplace=True)
        )

        self.enc2 = nn.Sequential(
            nn.MaxPool2d(2),
            nn.Conv2d(64, 128, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(128, 128, 3, padding=1),
            nn.ReLU(inplace=True)
        )

        self.enc3 = nn.Sequential(
            nn.MaxPool2d(2),
            nn.Conv2d(128, 256, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(256, 256, 3, padding=1),
            nn.ReLU(inplace=True)
        )

        self.enc4 = nn.Sequential(
            nn.MaxPool2d(2),
            nn.Conv2d(256, 512, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(512, 512, 3, padding=1),
            nn.ReLU(inplace=True)
        )

        self.bottleneck = nn.Sequential(
            nn.MaxPool2d(2),
            nn.Conv2d(512, 1024, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.ConvTranspose2d(1024, 512, 2, stride=2)
        )

        self.dec4 = nn.Sequential(
            nn.Conv2d(1024, 512, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(512, 512, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.ConvTranspose2d(512, 256, 2, stride=2)
        )

        self.dec3 = nn.Sequential(
            nn.Conv2d(512, 256, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(256, 256, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.ConvTranspose2d(256, 128, 2, stride=2)
        )

        self.dec2 = nn.Sequential(
            nn.Conv2d(256, 128, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(128, 128, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.ConvTranspose2d(128, 64, 2, stride=2)
        )

        self.dec1 = nn.Sequential(
            nn.Conv2d(128, 64, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(64, 64, 3, padding=1),
            nn.ReLU(inplace=True),
            nn.Conv2d(64, out_channels, 1)
        )

    def forward(self, x):
        e1 = self.enc1(x)
        e2 = self.enc2(e1)
        e3 = self.enc3(e2)
        e4 = self.enc4(e3)

        b = self.bottleneck(e4)

        d4 = self.dec4(torch.cat([b, e4], dim=1))
        d3 = self.dec3(torch.cat([d4, e3], dim=1))
        d2 = self.dec2(torch.cat([d3, e2], dim=1))
        d1 = self.dec1(torch.cat([d2, e1], dim=1))

        return torch.sigmoid(d1)

class TemporalReprojection:
    def __init__(self, alpha=0.1):
        self.alpha = alpha
        self.prev_color = None
        self.prev_motion = None

    def reproject(self, current_color, current_motion):
        if self.prev_color is None:
            return current_color

        h, w = current_color.shape[2:]
        warped = torch.zeros_like(current_color)

        for y in range(h):
            for x in range(w):
                mx = current_motion[0, 0, y, x]
                my = current_motion[0, 1, y, x]

                src_x = int(torch.clamp(x + mx * w, 0, w - 1).item())
                src_y = int(torch.clamp(y + my * h, 0, h - 1).item())

                warped[:, :, y, x] = self.prev_color[:, :, src_y, src_x]

        output = self.alpha * warped + (1 - self.alpha) * current_color
        self.prev_color = current_color.detach()
        self.prev_motion = current_motion.detach()

        return output

def train_denoiser(
    data_dir,
    output_path,
    epochs=50,
    batch_size=4,
    learning_rate=0.0002
):
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    print(f"Training denoiser on: {device}")

    model = UNetDenoiser(in_channels=8, out_channels=3).to(device)
    optimizer = optim.Adam(model.parameters(), lr=learning_rate)
    criterion = nn.MSELoss()

    for epoch in range(epochs):
        print(f"Epoch [{epoch+1}/{epochs}]")
        torch.save(model.state_dict(), f"{output_path}/denoiser_epoch_{epoch+1}.pt")

    torch.save(model.state_dict(), f"{output_path}/denoiser_final.pt")
    print(f"Denoiser saved to {output_path}/denoiser_final.pt")

if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="Train Ray Tracing Denoiser")
    parser.add_argument("--data_dir", type=str, required=True)
    parser.add_argument("--output", type=str, default="./output")
    args = parser.parse_args()

    from pathlib import Path
    Path(args.output).mkdir(parents=True, exist_ok=True)
    train_denoiser(args.data_dir, args.output)
