#pragma once

#include <fast/Fast3dWindow.h>
#include <ship/audio/Audio.h>

static const std::map<Ship::AudioBackend, const char*> audioBackendsMap = {
    { Ship::AudioBackend::WASAPI, "Windows Audio Session API" },
    { Ship::AudioBackend::SDL, "SDL" },
    { Ship::AudioBackend::COREAUDIO, "Core Audio" },
    { Ship::AudioBackend::NUL, "Null" },
};

static const std::map<Fast::WindowBackend, const char*> windowBackendsMap = {
    { Fast::WindowBackend::FAST3D_DXGI_DX11, "DirectX" },
    { Fast::WindowBackend::FAST3D_SDL_OPENGL, "OpenGL" },
    { Fast::WindowBackend::FAST3D_SDL_METAL, "Metal" },
#ifdef FAST3D_HAS_VULKAN_BACKEND
    // Only listed in settings when the Vulkan driver probe succeeds;
    // OpenGL stays the default. Stage 1 presents clear colour only.
    { Fast::WindowBackend::FAST3D_SDL_VULKAN, "Vulkan (Stage 1)" },
#endif
};
