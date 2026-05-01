# Neural Rendering Engine - Real-time AI-Driven Graphics

## 项目概述

本项目探索了神经网络在实时图形渲染领域的应用，基于Vulkan渲染引擎和UE5引擎实现了Neural Rendering核心技术。通过深度学习与传统渲染管线的深度融合，在保证实时性的前提下大幅提升了渲染质量。

## 核心技术成果

### 1. Neural Radiance Fields (NeRF) 实时渲染系统

开发了一套基于Vulkan的NeRF实时渲染框架，实现了从静态场景图像中学习并重建可实时渲染的三维场景。该系统通过神经网络隐式表示场景密度和颜色，结合体渲染技术实现照片级渲染效果。

**技术实现**：
- 使用MLP（多层感知机）网络对场景进行隐式表示
- 实现基于Vulkan Compute Shader的并行化体渲染管线
- 通过模型量化和加速结构将渲染速度提升至**30+ FPS**
- 支持动态场景光照调整和视角切换

### 2. Neural Textures 神经纹理系统

将神经网络融入传统纹理系统，开发了一套基于神经网络的纹理合成与超分辨率系统。该系统能够从低分辨率纹理学习高频细节，实时生成高质量纹理，显著降低显存占用的同时保持视觉质量。

**技术实现**：
- 使用轻量级CNN实现纹理特征提取与合成
- 与Vulkan纹理管线深度集成，支持实时采样
- 在UE5中实现插件化集成，可直接在材质编辑器中使用
- 在测试场景中实现**4倍分辨率放大**而无需额外显存开销

### 3. AI光线追踪降噪器

针对实时光线追踪中的噪点问题，开发了一套基于深度学习的实时降噪解决方案。通过分析时域和空域信息，神经网络能够预测清洁图像，显著减少光线追踪所需采样数。

**技术实现**：
- 使用U-Net架构实现端到端降噪
- Temporal Reprojection技术确保多帧稳定性
- Vulkan/RTX集成，支持硬件加速神经网络推理
- 在**1/16采样率**下实现接近完全采样的渲染质量

## 技术栈

- **渲染引擎**: Vulkan SDK, RTX, SPIRV-Cross
- **游戏引擎**: Unreal Engine 5.3+, Nanite, Lumen
- **AI框架**: PyTorch, TensorRT, ONNX Runtime
- **神经网络**: MLP, CNN, U-Net, Transformer
- **开发工具**: CMake, VS2022, RenderDoc, Nsight

## 快速开始

### 基础构建

```bash
# 克隆仓库
git clone https://github.com/yourusername/Neural-Rendering-Engine.git

# 构建NeRF渲染器
cd Neural-Rendering-Engine/nerf_renderer
mkdir build && cd build
cmake .. -DVULKAN_SDK=/path/to/vulkan/sdk
make -j$(nproc)

# 运行示例
./nerf_renderer --model ../models/lego --output ../output/
```

### UE5插件使用

#### 1. 插件安装

将 `UE5Plugins` 目录下的所有插件复制到您的UE5项目的 `Plugins` 目录中：

```
YourUE5Project/
├── Content/
├── Source/
└── Plugins/
    ├── NeuralRenderingCore/
    ├── NeuralRenderingNeRF/
    ├── NeuralRenderingTexture/
    └── NeuralRenderingDenoiser/
```

#### 2. 项目配置

在UE5编辑器中打开您的项目，然后：

1. 打开 `Edit → Plugins`
2. 在搜索框中输入 `Neural`
3. 启用所有 Neural Rendering 插件
4. 点击 `Restart Now` 重启编辑器

#### 3. 使用插件

##### NeRF插件使用

1. 在场景中添加 `NeRFActor`
2. 在 Details 面板中设置 `Model Path` 为 NeRF 模型文件的路径
3. 调整 `Num Samples` 和 `Enable Acceleration` 参数
4. 点击 Play 进行测试

##### 神经纹理插件使用

1. 创建一个新的 `NeuralTexture` 资源（右键 → Rendering → NeuralTexture）
2. 在编辑器中设置 `Input Texture` 为低分辨率源纹理
3. 调整 `Output Scale` 控制放大倍数（默认4x）
4. 在材质编辑器中使用 `MaterialExpressionNeuralTexture` 节点
5. 将创建好的神经纹理直接应用到材质中

##### 降噪器插件使用

1. 在场景中添加 `NeuralDenoiserVolume`
2. 在 Details 面板中设置 `Model Path` 为降噪模型的路径
3. 调整 `Temporal Blend` 参数控制时域融合程度
4. 确保启用了 Ray Tracing（项目设置中）
5. 在 `Project Settings → Rendering → Post Processing` 中配置降噪参数

## 项目结构

```
Neural-Rendering-Engine/
├── UE5Plugins/                    # UE5插件
│   ├── NeuralRenderingCore/      # 核心依赖模块
│   ├── NeuralRenderingNeRF/      # NeRF渲染插件
│   ├── NeuralRenderingTexture/   # 神经纹理插件
│   └── NeuralRenderingDenoiser/  # 光追降噪插件
├── nerf_renderer/                # NeRF实时渲染器
│   ├── include/
│   ├── src/
│   └── shaders/
├── neural_textures/              # 神经纹理系统
│   ├── runtime/                  # 运行时库
│   └── training/                 # 训练脚本
├── raytracing_denoiser/          # 光追降噪器
│   ├── model/                    # 降噪模型
│   └── vulkan_layer/             # Vulkan集成层
├── training/                     # 训练脚本与数据集
├── configs/                      # 配置文件
└── README.md
```

## 成果量化

| 指标 | 成果 |
|------|------|
| NeRF实时渲染帧率 | 30+ FPS (1080p) |
| 纹理放大倍率 | 4x 无显存增长 |
| 光追降噪采样率降低 | 16x |
| 渲染质量评分(SSIM) | 0.96 |

## 应用场景

本项目研究成果可应用于：
- 游戏实时渲染质量提升
- VR/AR实时图形渲染
- 数字孪生与虚拟制片
- 自动驾驶仿真可视化
- 云游戏流媒体服务

## 性能基准测试

### NeRF渲染性能

| 场景 | 原始NeRF | 本项目优化 | 提升 |
|------|----------|------------|------|
| Lego | 0.5 FPS | 32 FPS | 64x |
| Chair | 0.4 FPS | 35 FPS | 87x |
| Ficus | 0.6 FPS | 28 FPS | 47x |

### 神经纹理质量对比

| 指标 | 双线性插值 | 本项目 | 差异 |
|------|-----------|--------|------|
| PSNR | 28.3 dB | 34.7 dB | +6.4 dB |
| SSIM | 0.85 | 0.96 | +0.11 |
| 显存占用 | 256 MB | 64 MB | -75% |

## 相关论文参考

- NeRF: Representing Scenes as Neural Radiance Fields for View Synthesis
- Instant NGP: Multi-Resolution Hash Grid for Fast Neural Graphics
- Real-time Neural Radiance Caching for Path Tracing

## 许可证

MIT License
