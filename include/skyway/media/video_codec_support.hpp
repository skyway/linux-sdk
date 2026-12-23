//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_VIDEO_CODEC_SUPPORT_HPP_
#define SKYWAY_MEDIA_VIDEO_CODEC_SUPPORT_HPP_

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "skyway/global/logger.hpp"
#include "skyway/media/types.hpp"

namespace skyway {
namespace media {

/// @cond INTERNAL_SECTION

/// @brief kAuto解決後のコーデック設定。
/// @details 方向ごとに利用するバックエンドを持ち、nulloptはソフトウェア実装を表す。
struct ResolvedVideoCodecSettings {
    struct Codec {
        HardwareVideoCodecType type = HardwareVideoCodecType::kH264;
        std::optional<VideoCodecHardwareBackend> encoder;
        std::optional<VideoCodecHardwareBackend> decoder;
    };
    /// @brief V4L2 M2Mに解決された方向で利用するデバイスのパス
    struct V4l2M2mDevices {
        std::string encoder_device;
        std::string decoder_device;
    };
    /// @brief VAAPIに解決された方向で利用するデバイスのパス
    struct VaapiDevices {
        std::string encoder_device;
        std::string decoder_device;
    };
    std::vector<Codec> codecs;
    VideoCodecSettings::NvidiaVideoCodecOptions nvidia_video_codec;
    V4l2M2mDevices v4l2_m2m;
    VaapiDevices vaapi;
};

/// @brief SDKとして提供するバックエンド×コーデック×方向の対応と照らし合わせ、
/// settingsの指定が全て有効かを確認する
bool ValidateVideoCodecSettings(const VideoCodecSettings& settings, global::Logger* logger);

/// @brief kAutoを解決し、実行環境の可用性と照らし合わせた設定を返す
/// @details kHardwareを明示指定したバックエンドが実行環境で利用できない場合は
/// エラーログを出力してContext::Setupを失敗させる。
std::optional<ResolvedVideoCodecSettings> ResolveVideoCodecSettings(
    const VideoCodecSettings& settings, global::Logger* logger);

/// @brief 実行環境で利用可能なハードウェアエンコーダーの一覧を返す。
std::vector<HardwareVideoCodecCapability> GetHardwareVideoEncoderCapabilitiesInternal();

/// @brief 実行環境で利用可能なハードウェアデコーダーの一覧を返す。
std::vector<HardwareVideoCodecCapability> GetHardwareVideoDecoderCapabilitiesInternal();

/// @brief
/// エンコーダーがハードウェア実装に解決されたコーデックを、バックエンドごとに返す。
std::map<VideoCodecHardwareBackend, std::vector<HardwareVideoCodecType>>
GetHardwareEncoderCodecTypes(const ResolvedVideoCodecSettings& settings);

/// @brief
/// デコーダーがハードウェア実装に解決されたコーデックを、バックエンドごとに返す。
std::map<VideoCodecHardwareBackend, std::vector<HardwareVideoCodecType>>
GetHardwareDecoderCodecTypes(const ResolvedVideoCodecSettings& settings);

/// @brief コーデックのSDP上の名前を返す。
std::string HardwareVideoCodecTypeToName(HardwareVideoCodecType type);

/// @endcond

}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_VIDEO_CODEC_SUPPORT_HPP_ */
