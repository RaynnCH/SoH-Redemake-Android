# Vulkan renderer

Branch: `graphics/vulkan-renderer`, based on `ports-9.3.2-release.3`
(`efc8f53`) plus `main` (workflow + README). Graphics work stays on
its own branch so upstream/ports updates do not overwrite it. OpenGL
remains the default renderer and the automatic fallback; Vulkan is
opt-in under Settings -> Graphics -> **Renderer API (Needs reload)**.

The backend lives in libultraship/Fast3D next to OpenGL
(`include/fast/backends/gfx_vulkan.h`,
`include/fast/backends/gfx_vulkan_spirv.h`,
`src/fast/backends/gfx_vulkan.cpp`, implementing the same
`GfxRenderingAPI` interface as `gfx_opengl`). Because libultraship is
a submodule (`kenix3/libultraship` at `da6daf1` in this basis), the
backend is carried as `CMake/patches/libultraship-vulkan-stage1.patch`
(filename kept from the first stage) — the same mechanism the basis
already uses for its Android support patches — and the top-level
`CMakeLists.txt` applies it idempotently on Android before configuring
the submodule (`SOH_VULKAN_STAGE1`, default ON for Android, OFF
elsewhere).

## Architecture

The implementation mirrors the OpenGL backend's framebuffer model
exactly, because the interpreter, the ImGui game view, and the
enhancements are built on it:

- **Real framebuffer objects.** Every framebuffer id gets its own
  Vulkan images: RGBA8 colour (sampled + attachment + transfer),
  optional MSAA colour with a resolve attachment, and an optional
  depth attachment (D32/D24/D16 by device support). Id 0 is the
  screen framebuffer, id 1 the game framebuffer, id 2 the
  MSAA-resolved framebuffer, ids >= 3 are custom off-screen targets.
  Colour is written with an RGB write mask to match OpenGL's RGB8
  framebuffers (alpha stays 1).
- **OpenGL row order.** Framebuffer row 0 is the bottom row, viewport
  and scissor use bottom-origin pixels, and `GetClipParameters`
  reports the active framebuffer's `invertY`, exactly like OpenGL.
  Conversion to Vulkan's top-origin coordinates happens once, when
  recording: viewport Y is flipped into the attachment and the
  vertex shader flips clip Y.
- **Recorded operations.** Draws, clears, copies, resolves, and
  ImGui draw data are recorded during the interpreter run and
  executed in order in one command buffer at `EndFrame` (or earlier
  when a readback needs finished pixels). Consecutive operations on
  the same framebuffer share one render pass; render-pass variants
  are keyed by sample count, depth presence, resolve, and depth
  store behaviour. Framebuffer passes load existing contents and
  clear explicitly, like `glClear`.
- **Present.** The screen framebuffer is sampled by a fullscreen
  quad into the swapchain, letterboxed with black bars, Y-flipped
  back to display order. `VK_SUBOPTIMAL_KHR` is ignored (it only
  means the pre-transform differs from the display rotation; treating
  it as out-of-date recreated the swapchain every frame and left a
  small dark image). The swapchain is recreated only on
  `VK_ERROR_OUT_OF_DATE_KHR` or a drawable size change. The swapchain
  stays UNORM because the combiner shader performs the sRGB
  conversion itself; an sRGB swapchain would double-convert.

## Rendering features

- **Combiner -> SPIR-V.** There is no glslang/shaderc in the Android
  dependency set, so `gfx_vulkan_spirv.h` emits SPIR-V 1.0 words
  directly for the exact combiner program the interpreter requests,
  mirroring the OpenGL `default.shader.glsl` template: texel fetch
  with clamp attribs, mask/blend textures, three-point filtering,
  one/two combiner cycles, fog, texture edge, noise alpha,
  grayscale, alpha threshold, invisible, sRGB conversion, prim-depth
  fragment depth. Uniforms are push constants; textures are combined
  image samplers (tex0, tex1, mask0, mask1, blend0, blend1).
- **MSAA.** The game framebuffer renders multisampled when MSAA is
  enabled and resolves into its colour image; `ResolveMSAA` also
  blits to a different target framebuffer when asked. Copying from
  an MSAA framebuffer resolves first, like OpenGL's blit.
- **Framebuffer-as-texture.** `GetFramebufferTextureId` returns an
  encoded ImGui texture id; combiner texture slots can also sample
  a framebuffer directly. The ImGui game view therefore shows the
  real game framebuffer, full-screen and at full brightness.
- **ImGui backend.** `RenderDrawData` renders pause/menu/HUD draw
  data into the screen framebuffer with its own pipeline, font-atlas
  upload, scissor clipping, and encoded texture ids (font atlas,
  framebuffers, regular textures share one id space; 0 means
  "do not draw", matching the OpenGL backend).
- **Readback / pixel depth.** `ReadFramebufferToCPU` copies the
  colour image to a staging buffer and converts to RGBA5551 in
  bottom-first row order like `glReadPixels`. `GetPixelDepth` copies
  the depth image and converts with the same 24-bit shift OpenGL
  uses. MSAA depth cannot be copied in Vulkan; those queries return
  the far value instead of garbage.
- **Copy/clear semantics** follow OpenGL including its Y-flip
  adjustment rules for inverted framebuffers, NEAREST filtering,
  and clamped offsets. `ClearDepthRegion` clears depth (and colour
  when requested) in a scissored region.
- **Custom prism shaders.** Mods ship per-backend shader files
  (`.glsl`/`.metal`/`.hlsl`); no Vulkan variant format exists and
  there is no GLSL compiler in the Android dependency set, so a
  custom prism shader logs once and falls back to the equivalent
  combiner program with the same features instead of failing. No
  shader in the base game uses this path.

## Driver stabilisation and fallback

- Pipelines and samplers are created before command recording, never
  inside a render pass (some Adreno drivers fault otherwise).
- Milestone logging is flushed at each init step, so a force-close
  still leaves a usable log.
- An anti-loop marker is written before Vulkan init and cleared only
  after 600 presented frames; if a Vulkan session dies, the next
  launch falls back to OpenGL instead of looping.
- Any init/submit failure falls back to OpenGL and resets the saved
  backend setting.
