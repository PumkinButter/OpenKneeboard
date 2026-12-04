// OpenKneeboard
//
// Copyright (c) 2025 Fred Emmott <fred@fredemmott.com>
//
// This program is open source; see the LICENSE file in the root of the
// OpenKneeboard repository.
#pragma once

#include "bitflags.hpp"

#include <OpenKneeboard/Geometry2D.hpp>

#include <cstdint>
#include <numbers>

namespace OpenKneeboard {

enum class VRAnchor : uint8_t {
  World = 0,
  HeadsetHUD = 1,
  HeadsetYaw = 2,
  LeftController = 3,
  RightController = 4,
};

/** What a view is anchored to in VR.
 *
 * `World` is the historical behaviour: a fixed position in the play space
 * (optionally recentered). The other values attach the view to a tracked
 * device.
 */
enum class VRAttachmentTarget : uint32_t {
  /** Fixed in the play space; not attached to anything. */
  World = 0,
  /** Attached to the headset/HMD. */
  Headset = 1,
  /** Attached to the left controller. */
  LeftController = 2,
  /** Attached to the right controller. */
  RightController = 3,
};

/** How a view that is attached to a device follows that device.
 *
 * This only has an effect when `VRAttachmentTarget` is not `World`.
 */
enum class VRAttachmentMode : uint32_t {
  /** Rigidly attached, like a HUD: the view moves and rotates with the
   * device. */
  Rigid = 0,
  /** The view follows the position of the device, but only ever yaws with
   * the headset - it does not pitch or roll. The yaw anchor point is always
   * the headset, similar to SteamVR's 'follow' behaviour. */
  YawFollow = 1,
>>>>>>> pumkin/master
};

/** Position and orientation.
 *
 * This is what's stored in the config file, so intended to be
 * semi-human-editable: distances in meters, rotations in radians.
 */
struct VRPose {
  float mX = 0.15f, mEyeY = -0.7f, mZ = -0.4f;
  float mRX = -2 * std::numbers::pi_v<float> / 5,
        mRY = -std::numbers::pi_v<float> / 32, mRZ = 0.0f;

  VRPose GetHorizontalMirror() const;

  constexpr bool operator==(const VRPose&) const noexcept = default;
};

/** If gaze zoom is enabled, how close you need to be looking for zoom to
 * activate */
struct GazeTargetScale {
  float mVertical {1.0f};
  float mHorizontal {1.0f};
  constexpr bool operator==(const GazeTargetScale&) const noexcept = default;
};

struct VROpacitySettings {
  float mNormal {1.0f};
  float mGaze {1.0f};
  constexpr bool operator==(const VROpacitySettings&) const noexcept = default;
};

/** VR settings that apply to every view/layer.
 *
 * Per-view settings are in `ViewVRSettings`
 *
 * This ends up in the SHM; it is extended by `VRSettings` for
 * values that are stored in the config file but need further processing before
 * being put in SHM.
 */
struct VRRenderSettings {
  struct Quirks final {
    enum class Upscaling {
      Automatic,// Varjo-only
      AlwaysOff,
      AlwaysOn,
    };
    Upscaling mOpenXR_Upscaling {Upscaling::Automatic};

    constexpr bool operator==(const Quirks&) const noexcept = default;
  };
  Quirks mQuirks {};
  bool mEnableGazeInputFocus {true};

  ///// Runtime-only settings (no JSON) ////

  bool mForceZoom {false};
  // Increment every time binding is pressed
  uint64_t mRecenterCount = 0;

  constexpr bool operator==(const VRRenderSettings&) const noexcept = default;
};
static_assert(std::is_standard_layout_v<VRRenderSettings>);

/// VR settings, including ones that are not directly sent in SHM
struct VRSettings : public VRRenderSettings {
  bool mEnableSteamVR = true;

  // replaced with 'ViewSettings' and `IndependentViewVRSettings` in v1.7
  struct Deprecated {
    VRPose mPrimaryLayer {};
    float mMaxWidth = 0.15f;
    float mMaxHeight = 0.25f;

    bool mEnableGazeZoom {true};
    float mZoomScale = 2.0f;
    GazeTargetScale mGazeTargetScale {};
    VROpacitySettings mOpacity {};

    constexpr bool operator==(const Deprecated&) const noexcept = default;
  };

  Deprecated mDeprecated;

  constexpr bool operator==(const VRSettings&) const noexcept = default;
};

}// namespace OpenKneeboard
