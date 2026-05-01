#pragma once

#include <vector>
#include <array>
#include <memory>
#include <vulkan/vulkan.h>

namespace nerf {

struct NerfConfig {
    int num_samples = 128;
    int num_levels = 16;
    float near_clip = 0.1f;
    float far_clip = 100.0f;
    int network_precision = 16;
    bool enable_acceleration = true;
};

struct NerfCamera {
    std::array<float, 3> position;
    std::array<float, 4> rotation;
    float fov;
    float aspect_ratio;
};

struct RenderOutput {
    std::vector<float> color_buffer;
    int width;
    int height;
    float render_time_ms;
};

class NerfRenderer {
public:
    NerfRenderer();
    ~NerfRenderer();

    void loadModel(const std::string& model_path);
    void setConfig(const NerfConfig& config);
    RenderOutput render(const NerfCamera& camera);

private:
    void initializeVulkan();
    void createAccelerationStructure();
    void buildPipelines();

    struct Impl;
    std::unique_ptr<Impl> pImpl;
};

class MLPNetwork {
public:
    MLPNetwork(int input_dim, const std::vector<int>& hidden_dims, int output_dim);
    ~MLPNetwork();

    std::vector<float> forward(const std::vector<float>& input);
    void loadWeights(const std::string& weights_path);
    void quantize(int precision);

private:
    struct Impl;
    std::unique_ptr<Impl> pImpl;
};

}
