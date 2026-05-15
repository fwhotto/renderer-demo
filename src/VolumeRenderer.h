#pragma once
#include <QVulkanWindowRenderer>
#include <vulkan/vulkan.h>
#include <array>
#include <optional>
#include "VolumeLoader.h"

class VulkanWindow;

class VolumeRenderer : public QVulkanWindowRenderer {
public:
    explicit VolumeRenderer(VulkanWindow *window);

    void initResources() override;
    void initSwapChainResources() override;
    void releaseSwapChainResources() override;
    void releaseResources() override;
    void startNextFrame() override;

private:
    void uploadVolume(const VolumeData &vol);
    void buildPipeline();
    uint32_t findMemory(uint32_t filter, VkMemoryPropertyFlags props);

    VulkanWindow *m_window;

    // Volume texture
    VkImage        m_volImage  = VK_NULL_HANDLE;
    VkDeviceMemory m_volMem    = VK_NULL_HANDLE;
    VkImageView    m_volView   = VK_NULL_HANDLE;
    VkSampler      m_sampler   = VK_NULL_HANDLE;
    bool           m_hasVolume = false;

    // Per-frame UBOs (up to MAX_CONCURRENT_FRAME_COUNT = 3)
    static constexpr int kMaxFrames = 3;
    std::array<VkBuffer,       kMaxFrames> m_ubo{};
    std::array<VkDeviceMemory, kMaxFrames> m_uboMem{};
    std::array<void *,         kMaxFrames> m_uboPtr{};
    int m_frameCount = 0;

    // Descriptors
    VkDescriptorSetLayout               m_dsLayout = VK_NULL_HANDLE;
    VkDescriptorPool                    m_dsPool   = VK_NULL_HANDLE;
    std::array<VkDescriptorSet, kMaxFrames> m_ds{};

    // Pipeline
    VkPipelineLayout m_pipeLayout = VK_NULL_HANDLE;
    VkPipeline       m_pipeline   = VK_NULL_HANDLE;

    // Volume metadata (for UBO)
    std::array<float, 3> m_volSize    = {1, 1, 1};
    std::array<float, 3> m_volSpacing = {1, 1, 1};
};
