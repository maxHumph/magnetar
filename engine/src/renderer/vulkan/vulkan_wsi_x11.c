/**
 * Copyright 2026 Max Humphreys
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file vulkan_wsi_x11.c
 */



#include "define.h"
#include "vulkan/vk_enum_string_helper.h"
#include "vulkan_defines.h"

#if MPLATFORM_LINUX

#include <X11/Xlib-xcb.h>
#include <vulkan/vulkan_xcb.h>

#include "core/log.h"
#include "platform/platform_linux_types.h"
#include "vulkan_wsi.h"

#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>

b8 vulkan_create_platform_surface(VulkanContext* vulkan_context, PlatformState* platform_state) {
  InternalState* state = (InternalState*)platform_state->internal_state;

  assert(state != NULL);
  assert(state->connection != NULL);
  assert(state->window != XCB_WINDOW_NONE);

  i32 connection_error = xcb_connection_has_error(state->connection);

  if (connection_error != 0) {
    MERROR_CORE("XCB connection error: %d", connection_error);
    return FALSE;
  }

  VkXcbSurfaceCreateInfoKHR xcb_surface_create_info = {
    .sType = VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR,
    .pNext = NULL_PTR,
    .connection = state->connection,
    .window = state->window,
  };

  VkResult create_xcb_surface_result =
      vkCreateXcbSurfaceKHR(vulkan_context->instance, &xcb_surface_create_info,
                            vulkan_context->allocator, &vulkan_context->surface);



  if (create_xcb_surface_result != VK_SUCCESS) {
    MERROR_CORE("Failed to create vulkan XCB surface: %s",
                string_VkResult(create_xcb_surface_result));
    return FALSE;
  } else {
    MINFO_CORE("CREATED XCB SURFACE");
  }
  MTRACE_CORE("Surface: 0x%" PRIx64,
	      (uint64_t)(uintptr_t)vulkan_context->surface);


  /** TEST **/


  /** TEST END **/


fprintf(stderr, "CREATE: context=%p instance=%p physical_device=%p\n",
        (void*)vulkan_context,
        (void*)vulkan_context->instance,
        (void*)vulkan_context->physical_device);

fprintf(stderr, "CREATE: VkResult=%d surface=0x%" PRIx64 "\n",
        create_xcb_surface_result,
        (uint64_t)(uintptr_t)vulkan_context->surface);
fflush(stderr);

VkSurfaceCapabilitiesKHR capabilities;

fprintf(stderr, "QUERY: about to call capabilities query\n");
fflush(stderr);

VkResult query_result = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
    vulkan_context->physical_device,
    vulkan_context->surface,
    &capabilities);

fprintf(stderr, "QUERY: returned VkResult=%d\n", query_result);
fflush(stderr);
    
  return TRUE;
}

#endif
