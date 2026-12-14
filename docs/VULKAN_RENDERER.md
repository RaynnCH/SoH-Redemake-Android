# Vulkan renderer — stage 1

Branch: `graphics/vulkan-renderer`, based on `ports-9.3.2-release.3`
(`efc8f53`). Graphics work stays on its own branch so upstream/ports
updates do not overwrite it. OpenGL remains the default renderer and the
automatic fallback at every stage; each stage must build green and be
tested on device before the next one starts.

## What stage 1 contains

The backend lives in libultraship/Fast3D next to OpenGL
(`include/fast/backends/gfx_vulkan.h`, `src/fast/backends/gfx_vulkan.cpp`,
implementing the same `GfxRenderingAPI` interface as `gfx_opengl`).
Because libultraship is a submodule (`kenix3/libultraship` at `da6daf1`
in this basis), the backend is carried as
`CMake/patches/libultraship-vulkan-stage1.patch` — the same mechanism the
basis already uses for its Android support patches — and the top-level
`CMakeLists.txt` applies it idempotently on Android before configuring
the submodule (`SOH_VULKAN_STAGE1`, default ON for Android, OFF elsewhere).

Stage 1 scope, deliberately small:

- Vulkan instance (SDL instance extensions), surface via
  `SDL_Vulkan_CreateSurface`, physical-device pick (graphics + present
  queue), logical device and queue.
- Swapchain (format/present-mode/extent negotiation, recreation on
  out-of-date/suboptimal and on resize), image views, render pass with
  clear load-op, framebuffers.
- Command pool/buffer, semaphores and fence; acquire → record → submit →
  present loop presenting a distinct dark-blue clear colour.
- A minimal graphics pipeline (embedded SPIR-V, no vertex inputs,
  dynamic viewport/scissor). Pipeline creation failure is non-fatal and
  the clear/present loop continues.
- Every other `GfxRenderingAPI` entry point (combiner shaders, textures,
  framebuffer objects, pixel-depth readback, …) is a safe no-op stub.
  The N64 combiner is **not** touched in this stage, so selecting Vulkan
  shows the clear colour only — no game rendering, no ImGui renderer
  backend yet (font atlas is built on CPU so ImGui does not assert).

## Renderer selection and OpenGL fallback

- Settings → Graphics → **Renderer API (Needs reload)** gains
  **Vulkan (Stage 1)** next to OpenGL, using the existing video-backend
  widget (`Window.Backend.Id` in the config; OpenGL = 2, Vulkan = 4).
- The Vulkan backend is registered **after** OpenGL, so the default
  backend stays OpenGL, and only when a driver probe
  (`Vulkan_IsSupported()`: bare instance + a physical device with a
  graphics queue) succeeds. On a device without working Vulkan the
  option never appears, and a previously saved Vulkan selection falls
  back to OpenGL automatically at startup. If the driver disappears
  between registration and init, init also falls back to OpenGL.
- Recovery if a selected Vulkan backend misbehaves on a device: set
  `Window.Backend.Id` back to `2` in the config file, or clear app data.

## Build trigger status (known blocker)

Pushing `graphics/*` does **not** trigger an Android build today:

- The adapted no-secrets `android-build.yml` exists only on `main`
  (old lineage) and triggers on `main` / `build/**`. This branch is
  based on the ports.3 tree, which does not contain that workflow, and
  `graphics/**` matches neither trigger.
- The basis' own `android-standard-release.yml` is present in this tree
  but its job is guarded to `linkzenic/Shipwright-Ports`, triggers on
  `android-9.3.2-release.3`, and needs signing secrets that are not set
  here, so dispatching it on this repository builds nothing.

Options to get a green build for this branch, in order of preference:

1. Manually (Muse's GitHub App has no `workflows` permission) add
   `graphics/**` to the `android-build.yml` triggers on `main`, and copy
   that workflow onto this branch with the basis patch-apply steps
   (`libultraship-android.patch`, `libultraship-powervr.patch`,
   `libultraship-android-fullscreen.patch`) before the Gradle build —
   the Vulkan patch then applies itself from CMake. This also fixes the
   same blocker for the other topic branches (`general/*`, …).
2. Rename topic branches to `build/*` to match the existing trigger —
   still needs the workflow file (with patch steps) on the branch, so
   this alone is not sufficient for ports.3-based branches.
3. Adapt `android-standard-release.yml` on this branch (drop the
   repository guard, use the cached-keystore signing from
   `android-build.yml`, trigger on `graphics/**` / `workflow_dispatch`).
4. Build locally (Termux/PC) until the workflow is sorted:
   apply the three Android patches to `libultraship`, then the normal
   host `GenerateSohOtr` + Gradle `assembleRelease` flow; CMake applies
   the Vulkan patch during the Android configure.

Until one of these lands, stage 1 is verified only by patch-apply checks
against the pristine submodule files and a syntax check of the new
backend against the Vulkan headers — not by a CI APK or a device run.

## Next stages

2. Combiner: SPIR-V shader generation from the N64 combiner, vertex
   buffer upload, textures/samplers, depth, viewport/scissor, blending.
3. Framebuffer objects, MSAA resolve, readback/pixel depth, ImGui
   Vulkan backend, then parity testing against OpenGL per title screen /
   gameplay / pause before Vulkan is ever considered as a default.
