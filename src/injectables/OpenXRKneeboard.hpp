// OpenKneeboard
//
// Copyright (c) 2025 Fred Emmott <fred@fredemmott.com>
//
// This program is open source; see the LICENSE file in the root of the
// OpenKneeboard repository.

#pragma once

#include <OpenKneeboard/SpriteAtlas.hpp>
#include <OpenKneeboard/VRKneeboard.hpp>

#include <OpenKneeboard/config.hpp>

#include <shims/openxr/openxr.h>

#include <Windows.h>
#include <d3d11.h>

#include <format>
#include <source_location>
#include <span>

template <class CharT>
struct std::formatter<XrResult, CharT> : std::formatter<int, CharT> {};

namespace OpenKneeboard {

struct OpenXRRuntimeID {
  XrVersion mVersion;
  char mName[XR_MAX_RUNTIME_NAME_SIZE];
};

class OpenXRNext;

class OpenXRKneeboard : public VRKneeboard {
 public:
  OpenXRKneeboard() = delete;
  OpenXRKneeboard(
    XrInstance,
    XrSystemId,
    XrSession,
    OpenXRRuntimeID,
    const std::shared_ptr<OpenXRNext>&);
  virtual ~OpenXRKneeboard();

  XrResult xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo);

  // Public so the xrBeginSession hook can attach action sets before the
  // session starts running.
  bool InitializeControllerTracking(XrSession session);

 protected:
  virtual XrSwapchain CreateSwapchain(XrSession, const PixelSize&) = 0;
  // Release any buffers, views, caches etc, but do not destroy the swap chain
  virtual void ReleaseSwapchainResources(XrSwapchain) = 0;

  virtual void RenderLayers(
    XrSwapchain swapchain,
    uint32_t swapchainTextureIndex,
    SHM::Frame frame,
    const std::span<SHM::LayerSprite>& layers) = 0;
  virtual SHM::Reader& GetSHM() = 0;

  OpenXRNext* GetOpenXR();

 private:
  std::shared_ptr<OpenXRNext> mOpenXR;
  XrInstance mXRInstance;
  XrSession mXRSession;

  uint32_t mMaxLayerCount {};

  XrSwapchain mSwapchain {};
  PixelSize mSwapchainDimensions;
  std::array<uint64_t, MaxViewCount> mRenderCacheKeys;

  std::vector<const XrCompositionLayerBaseHeader*> mNextCompositionLayers;

  XrSpace mLocalSpace = nullptr;
  XrSpace mViewSpace = nullptr;

  struct ControllerTracking {
    XrActionSet mActionSet {nullptr};
    XrAction mLeftAction {nullptr};
    XrAction mRightAction {nullptr};
    XrSpace mLeftSpace {nullptr};
    XrSpace mRightSpace {nullptr};
    bool mInitialized {false};
    bool mFailed {false};
  };
  ControllerTracking mControllers;

  bool mIsVarjoRuntime {false};

  uint64_t mSpriteAtlasCacheKey {};
  std::optional<SpriteAtlas> mSpriteAtlas;

  Pose GetHMDPose(XrTime displayTime);
  DevicePoses GetDevicePoses(XrTime displayTime);
  void ReleaseControllerTracking();
  std::optional<Pose> LocateControllerPose(
    XrSpace space,
    XrTime displayTime);
  static XrPosef GetXrPosef(const Pose& pose);
  [[nodiscard]]
  bool IsUpscalingEnabled(const SHM::Config& config) const noexcept {
    using enum VRSettings::Quirks::Upscaling;
    switch (config.mVR.mQuirks.mOpenXR_Upscaling) {
      case Automatic:
        return mIsVarjoRuntime;
      case AlwaysOn:
        return true;
      case AlwaysOff:
        return false;
    }
    std::unreachable();
  }

  [[nodiscard]]
  const SpriteAtlas& GetSpriteAtlas(const SHM::Frame& frame) noexcept;
};
}// namespace OpenKneeboard
