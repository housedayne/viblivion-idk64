# Third-party code used by the Vulkan render backend

Copied from the LunarG Vulkan SDK 1.3.243.0 for Windows (`C:\VulkanSDK\1.3.243.0\Include`). One local change, marked
`Local change` in `vma/vk_mem_alloc.h`: `vmaKeepEmptyBlockBytes` lets each block vector keep more than one empty block
for reuse (set from `iRHIHeapKeepMB`).

| Directory | Project | Version | Licence |
|---|---|---|---|
| vulkan-headers/include | KhronosGroup/Vulkan-Headers (C headers only, the .hpp files were dropped) | 1.3.243 | Apache-2.0 OR MIT |
| volk | zeux/volk (meta-loader) | header version 243 | MIT (notice at the end of volk.h) |
| vma | GPUOpen VulkanMemoryAllocator | 3.0.1 (SDK 1.3.243) | MIT (notice at the top of vk_mem_alloc.h) |
| shaderc/include | google/shaderc C API headers (the library is loaded at run time) | SDK 1.3.243 | Apache-2.0 |
| sse2neon | DLTcollab/sse2neon: SSE intrinsics on NEON, for aarch64 builds (Havok's SSE paths) | v1.9.1 | MIT (notice at the top of sse2neon.h) |
| imgui | ocornut/imgui with its SDL2 and SDL_Renderer backends, for the launcher (src/Launcher); the HUD Framework (src/OBSE/HUDFramework) uses it without them | v1.91.9b | MIT (LICENSE.txt) |
| stb | nothings/stb: stb_image.h, for the launcher's picture only | v2.34 | Public domain OR MIT (end of the file) |

Run-time pieces not in the repo: `shaderc_shared.dll` and, for debugging, the Khronos validation layer
(`VK_LAYER_PATH=C:\VulkanSDK\1.3.243.0\Bin`).
