/* SPDX-FileCopyrightText: 2023 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup gpu
 */

#include "GPU_capabilities.hh"

#include "vk_backend.hh"
#include "vk_context.hh"
#include "vk_descriptor_pools.hh"
#include "vk_device.hh"
#include "vk_state_manager.hh"

#include "CLG_log.h"

#include <cstdio>
#include <pthread.h>
#include <string>
#include <time.h>

namespace blender::gpu {

static CLG_LogRef LOG = {"gpu.vulkan"};

/* -------------------------------------------------------------------- */
/** \name Startup Diagnostics
 * \{ */

/* Temporary diagnostic instrumentation for startup crash investigation.
 * Prefix: BLENDER_STARTUP_DIAG. Logs timestamp, thread ID, phase, entry/exit,
 * and result to stderr. */
#if !defined(BLENDER_DIAG)
#  define BLENDER_DIAG(phase, msg) \
  do { \
    struct timespec __diag_ts = {0, 0}; \
    if (clock_gettime(CLOCK_MONOTONIC, &__diag_ts) != 0) { \
      __diag_ts.tv_sec = 0; \
      __diag_ts.tv_nsec = 0; \
    } \
    fprintf(stderr, "BLENDER_STARTUP_DIAG [%ld.%09ld] [%lu] %s %s\n", \
            (long)__diag_ts.tv_sec, (long)__diag_ts.tv_nsec, \
            (unsigned long)pthread_self(), phase, msg); \
  } while (0)
#endif

#if !defined(BLENDER_DIAG_RESULT)
#  define BLENDER_DIAG_RESULT(phase, msg, result) \
  do { \
    struct timespec __diag_ts = {0, 0}; \
    if (clock_gettime(CLOCK_MONOTONIC, &__diag_ts) != 0) { \
      __diag_ts.tv_sec = 0; \
      __diag_ts.tv_nsec = 0; \
    } \
    fprintf(stderr, "BLENDER_STARTUP_DIAG [%ld.%09ld] [%lu] %s %s=%d\n", \
            (long)__diag_ts.tv_sec, (long)__diag_ts.tv_nsec, \
            (unsigned long)pthread_self(), phase, msg, (int)result); \
  } while (0)
#endif

/** \} */


VKDescriptorPools::~VKDescriptorPools()
{
  BLENDER_DIAG("vk_descriptor_pools", "destructor entry");
  const VKDevice &device = VKBackend::get().device;
  for (const VkDescriptorPool vk_descriptor_pool : recycled_pools_) {
    device.functions.vkDestroyDescriptorPool(device.vk_handle(), vk_descriptor_pool, nullptr);
  }
  recycled_pools_.clear();
  if (vk_descriptor_pool_ != VK_NULL_HANDLE) {
    device.functions.vkDestroyDescriptorPool(device.vk_handle(), vk_descriptor_pool_, nullptr);
    vk_descriptor_pool_ = VK_NULL_HANDLE;
  }
  BLENDER_DIAG("vk_descriptor_pools", "destructor exit");
}

void VKDescriptorPools::init(const VKDevice &device)
{
  BLENDER_DIAG("vk_descriptor_pools", "init entry");
  /* Only Imagination PowerVR BXM-8-256 needs the extended recovery (see `use_extended_recovery_`).
   * Other GPUs, Mali included, must keep the plain path that has always worked there. */
  const VkPhysicalDeviceProperties &properties = device.physical_device_properties_get();
  constexpr uint32_t imagination_vendor_id = 0x1010;
  bool is_powervr = properties.vendorID == imagination_vendor_id;
  /* Restrict to the specific PowerVR B-Series BXM-8-256 model when the device name is available. */
  bool is_bxm8256 = is_powervr &&
                    std::string(properties.deviceName).find("BXM-8-256") != std::string::npos;
  use_extended_recovery_ = is_bxm8256;
  allocation_retries_ = MAX_POOL_ALLOCATION_RETRIES;

  CLOG_INFO(&LOG,
            "Descriptor pool recovery: %s (vendor 0x%04x, device 0x%04x, \"%s\")",
            use_extended_recovery_ ? "extended (PowerVR BXM-8-256 workaround)" : "default",
            properties.vendorID,
            properties.deviceID,
            properties.deviceName);

  ensure_pool(device);
  BLENDER_DIAG("vk_descriptor_pools", "init exit");
}

void VKDescriptorPools::ensure_pool(const VKDevice &device)
{
  BLENDER_DIAG("vk_descriptor_pools", "ensure_pool entry");
  if (vk_descriptor_pool_ != VK_NULL_HANDLE) {
    BLENDER_DIAG("vk_descriptor_pools", "ensure_pool exit: pool already exists");
    return;
  }

  std::scoped_lock lock(mutex_);
  if (!recycled_pools_.is_empty()) {
    vk_descriptor_pool_ = recycled_pools_.pop_last();
    BLENDER_DIAG("vk_descriptor_pools", "ensure_pool exit: reused recycled pool");
    return;
  }

  Vector<VkDescriptorPoolSize> pool_sizes = {
      {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, POOL_SIZE_STORAGE_BUFFER},
      {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, POOL_SIZE_STORAGE_IMAGE},
      {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, POOL_SIZE_COMBINED_IMAGE_SAMPLER},
      {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, POOL_SIZE_UNIFORM_BUFFER},
      {VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, POOL_SIZE_UNIFORM_TEXEL_BUFFER},
      {VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, POOL_SIZE_INPUT_ATTACHMENT}};
  if (GPU_ray_query_support()) {
    pool_sizes.append(
        {VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, POOL_SIZE_ACCELERATION_STRUCTURE});
  }
  VkDescriptorPoolCreateInfo pool_info = {};
  pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
  pool_info.maxSets = POOL_SIZE_DESCRIPTOR_SETS;
  pool_info.poolSizeCount = pool_sizes.size();
  pool_info.pPoolSizes = pool_sizes.data();
  VkResult create_result = device.functions.vkCreateDescriptorPool(
      device.vk_handle(), &pool_info, nullptr, &vk_descriptor_pool_);
  BLENDER_DIAG("vk_descriptor_pools", "ensure_pool exit");
  BLENDER_DIAG_RESULT("vk_descriptor_pools", "vkCreateDescriptorPool", create_result);
}

void VKDescriptorPools::discard_active_pool(VKContext &context)
{
  BLENDER_DIAG("vk_descriptor_pools", "discard_active_pool entry");
  context.discard_pool.discard_descriptor_pool_for_reuse(vk_descriptor_pool_, this);
  vk_descriptor_pool_ = VK_NULL_HANDLE;
  if (use_extended_recovery_) {
    /* Sets from the discarded pool become invalid once it is reset: never reuse the cached one.
     * Only PowerVR BXM-8-256 needs this; on other drivers it makes menus and the UI stop working. */
    context.state_manager_get().is_dirty = true;
    context.descriptor_set_get().invalidate();
  }
  BLENDER_DIAG("vk_descriptor_pools", "discard_active_pool exit");
}

void VKDescriptorPools::recycle(VkDescriptorPool vk_descriptor_pool)
{
  BLENDER_DIAG("vk_descriptor_pools", "recycle entry");
  const VKDevice &device = VKBackend::get().device;
  /* vkResetDescriptorPool returns void in Vulkan 1.1+; no VkResult to record. */
  device.functions.vkResetDescriptorPool(device.vk_handle(), vk_descriptor_pool, 0);
  BLENDER_DIAG("vk_descriptor_pools", "vkResetDescriptorPool called");
  std::scoped_lock lock(mutex_);
  recycled_pools_.append(vk_descriptor_pool);
  BLENDER_DIAG("vk_descriptor_pools", "recycle exit");
}

VkDescriptorSet VKDescriptorPools::allocate(const VkDescriptorSetLayout descriptor_set_layout)
{
  BLENDER_DIAG("vk_descriptor_pools", "allocate entry");
  if (!use_extended_recovery_) {
    /* Default recovery path: try again with a fresh pool on the classic out-of-pool results. */
    BLI_assert(descriptor_set_layout != VK_NULL_HANDLE);
    BLI_assert(vk_descriptor_pool_ != VK_NULL_HANDLE);
    const VKDevice &device = VKBackend::get().device;

    VkDescriptorSetAllocateInfo allocate_info = {};
    allocate_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocate_info.descriptorPool = vk_descriptor_pool_;
    allocate_info.descriptorSetCount = 1;
    allocate_info.pSetLayouts = &descriptor_set_layout;
    VkDescriptorSet vk_descriptor_set = VK_NULL_HANDLE;
    VkResult result = device.functions.vkAllocateDescriptorSets(
        device.vk_handle(), &allocate_info, &vk_descriptor_set);

    if (ELEM(result, VK_ERROR_OUT_OF_POOL_MEMORY, VK_ERROR_FRAGMENTED_POOL)) {
      {
        VKContext &context = *VKContext::get();
        discard_active_pool(context);
        ensure_pool(device);
      }
      return allocate(descriptor_set_layout);
    }

    BLENDER_DIAG("vk_descriptor_pools", "allocate exit: default path");
    BLENDER_DIAG_RESULT("vk_descriptor_pools", "vkAllocateDescriptorSets", result);
    return vk_descriptor_set;
  }

  /* PowerVR BXM-8-256: fresh retry budget for every descriptor set. */
  allocation_retries_ = MAX_POOL_ALLOCATION_RETRIES;
  return allocate_with_retries(descriptor_set_layout);
}

VkDescriptorSet VKDescriptorPools::allocate_with_retries(
    const VkDescriptorSetLayout descriptor_set_layout)
{
  BLENDER_DIAG("vk_descriptor_pools", "allocate_with_retries entry");
  BLI_assert(descriptor_set_layout != VK_NULL_HANDLE);
  BLI_assert(vk_descriptor_pool_ != VK_NULL_HANDLE);
  const VKDevice &device = VKBackend::get().device;

  VkDescriptorSetAllocateInfo allocate_info = {};
  allocate_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
  allocate_info.descriptorPool = vk_descriptor_pool_;
  allocate_info.descriptorSetCount = 1;
  allocate_info.pSetLayouts = &descriptor_set_layout;
  VkDescriptorSet vk_descriptor_set = VK_NULL_HANDLE;
  VkResult result = device.functions.vkAllocateDescriptorSets(
      device.vk_handle(), &allocate_info, &vk_descriptor_set);

  /* Some mobile drivers report a full pool as VK_ERROR_OUT_OF_DEVICE_MEMORY. */
  if (ELEM(result,
           VK_ERROR_OUT_OF_POOL_MEMORY,
           VK_ERROR_FRAGMENTED_POOL,
           VK_ERROR_OUT_OF_DEVICE_MEMORY) &&
      allocation_retries_ > 0)
  {
    allocation_retries_--;
    {
      VKContext &context = *VKContext::get();
      discard_active_pool(context);
      ensure_pool(device);
    }
    return allocate_with_retries(descriptor_set_layout);
  }

  if (result != VK_SUCCESS) {
    CLOG_ERROR(&LOG, "Descriptor set allocation failed, VkResult %d", int(result));
  }
  BLENDER_DIAG("vk_descriptor_pools", "allocate_with_retries exit");
  BLENDER_DIAG_RESULT("vk_descriptor_pools", "vkAllocateDescriptorSets", result);
  return vk_descriptor_set;
}

}  // namespace blender::gpu
