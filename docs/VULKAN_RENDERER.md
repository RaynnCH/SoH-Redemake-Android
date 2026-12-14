# Vulkan renderer — stage 2

Branch: `graphics/vulkan-renderer`, based on `ports-9.3.2-release.3`
(`efc8f53`) plus `main` (workflow + README). Graphics work stays on
its own branch so upstream/ports updates do not overwrite it. OpenGL
remains the default renderer and the automatic fallback at every
stage; each stage must build green and be tested on device before the
next one starts.

## What stage 2 contains

The backend lives in libultraship/Fast3D next to OpenGL
(`include/fast/backends/gfx_vulkan.h`,
`include/fast/backends/gfx_vulkan_spirv.h`,
`src/fast/backends/gfx_vulkan.cpp`, implementing the same
`GfxRenderingAPI` interface as `gfx_opengl`). Because libultraship is
a submodule (`kenix3/libultraship` at `da6daf1` in this basis), the
backend is carried as `CMake/patches/libultraship-vulkan-stage1.patch`
(filename kept from stage 1) — the same mechanism the basis already
uses for its Android support patches — and the top-level
`CMakeLists.txt` applies it idempotently on Android before configuring
the submodule (`SOH_VULKAN_STAGE1`, default ON for Android, OFF
elsewhere).

Stage 1 (green in Android Build run #4, commit `9320d29`): instance,
surface, physical/logical device, swapchain, render pass,
framebuffers, command objects, clear/present loop.

Stage 2 adds the game rendering path:

- **Combiner -> SPIR-V.** There is no glslang/shaderc in the Android
  dependency set, so `gfx_vulkan_spirv.h` emits SPIR-V 1.0 words
  directly for the exact combiner program the interpreter requests,
  mirroring the OpenGL `default.shader.glsl` template: vertex inputs
  in interpreter order (position, texcoord/clamp, fog, grayscale,
  inputs), texel fetch with clamp attribs, mask/blend textures,
  three-point filtering, one/two combiner cycles
  ((a-b)*c+d with single/multiply/mix shortcuts), fog, texture edge,
  noise alpha, grayscale, alpha threshold, invisible, sRGB
  conversion, prim-depth fragment depth. Uniforms are push constants
  (frame count, noise scale, prim depth, texture sizes/filtering);
  textures are combined image samplers in descriptor set 0,
  bindings 0..5 (tex0, tex1, mask0, mask1, blend0, blend1).
  Custom prism shaders are not ported yet and fall back to the
  default combiner program.
- **Vertex buffer.** Draws are recorded during the interpreter run
  (vertices appended to a CPU frame buffer) and submitted in
  `EndFrame` through a host-visible coherent vertex buffer that
  grows as needed. One frame in flight, descriptor pool reset per
  frame after the fence.
- **Textures/samplers.** RGBA8 images with staging-buffer upload and
  layout transitions, sampler cache keyed by filter/wrap modes
  (mirror-clamp falls back to mirrored repeat on core Vulkan; shader
  clamp attribs cover the edge). Replacing/deleting a texture waits
  for device idle — uploads are cache-driven, so this is infrequent
  after warmup.
- **Depth/blending/viewport.** Swapchain-sized depth attachment
  (D32/D24/D16 by device support), depth test/mask/decal-bias and
  alpha-blend pipeline variants cached per combiner program, dynamic
  viewport/scissor converted from interpreter bottom-origin
  framebuffer pixels, letterboxed to the swapchain.

Known stage-2 limitations (stage 3): off-screen framebuffer objects
(draws to custom framebuffers are skipped; the game framebuffer is
presented by scaling directly to the swapchain), MSAA resolve,
framebuffer readback/pixel depth, framebuffer-as-texture (samples
black), ImGui Vulkan backend (menus/HUD overlays drawn through ImGui
do not appear; the font atlas is built on CPU so ImGui does not
assert), custom prism shaders.

## Renderer selection and OpenGL fallback

- Settings -> Graphics -> **Renderer API (Needs reload)** gains
  **Vulkan (Stage 2)** next to OpenGL, using the existing
  video-backend widget (`Window.Backend.Id` in the config;
  OpenGL = 2, Vulkan = 4).
- The Vulkan backend is registered **after** OpenGL, so the default
  backend stays OpenGL, and only when a driver probe
  (`Vulkan_IsSupported()`: bare instance + a physical device with a
  graphics queue) succeeds. On a device without working Vulkan the
  option never appears, and a previously saved Vulkan selection falls
  back to OpenGL automatically at startup. If the driver disappears
  between registration and init, init also falls back to OpenGL.
- Recovery if a selected Vulkan backend misbehaves on a device: set
  `Window.Backend.Id` back to `2` in the config file, or clear app
  data.

## Build status

Pushing `graphics/*` triggers Android Build (workflow merged from
`main` in `a5c4bb8`). Stage 1 verified green in run #4. A green run
proves compilation and APK packaging only — combiner correctness,
orientation, texture filtering and stability still need on-device
testing per title screen / gameplay / pause.

## Next stages

3. Framebuffer objects, MSAA resolve, readback/pixel depth,
   framebuffer-as-texture, ImGui Vulkan backend, custom prism
   shaders, then parity testing against OpenGL before Vulkan is ever
   considered as a default.
