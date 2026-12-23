//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_V4L2_V4L2_M2M_PROBE_HPP_
#define SKYWAY_MEDIA_V4L2_V4L2_M2M_PROBE_HPP_

#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

#include "skyway/global/logger.hpp"
#include "skyway/media/types.hpp"

namespace skyway {
namespace media {
namespace v4l2 {

/// @cond INTERNAL_SECTION

/// @brief V4L2 M2Mデバイスを探し、利用するデバイスのパスを管理するクラス
/// @details
/// /dev/video*を走査し、H.264のエンコード/デコードに対応したM2Mデバイスを探す。
/// 走査は初回のみ行い、見つからなかった場合も含めて結果を保持する。
/// デバイスパスが明示指定された場合は、そのデバイスが対応しているかのみを確認する。
/// (Raspberry Pi 4ではエンコーダーが/dev/video11、デコーダーが/dev/video10)
class V4l2M2mProbe {
public:
    static V4l2M2mProbe& GetInstance();

    /// @brief 利用するデバイスパスを設定する。
    void SetDevices(const VideoCodecSettings::V4l2M2mOptions& options);

    /// @brief 指定コーデックのエンコードに利用するデバイスのパスを返す。
    /// @param logger 共有ロガーが未設定のContext::Setup中にログを出力するためのロガー。
    /// nullptrの場合は共有ロガーへ出力する。
    std::optional<std::string> FindEncoderDevice(HardwareVideoCodecType type,
                                                 global::Logger* logger);
    /// @brief 指定コーデックのデコードに利用するデバイスのパスを返す。
    /// @param logger FindEncoderDeviceと同様。
    std::optional<std::string> FindDecoderDevice(HardwareVideoCodecType type,
                                                 global::Logger* logger);

private:
    V4l2M2mProbe()  = default;
    ~V4l2M2mProbe() = default;

    // 明示指定されたデバイスを確認する、または自動検出したデバイスを返す。
    std::optional<std::string> FindDevice(HardwareVideoCodecType type,
                                          bool encoder,
                                          global::Logger* logger);

    std::mutex mutex_;
    std::optional<std::string> encoder_device_;
    std::optional<std::string> decoder_device_;
    // 自動検出の結果。見つからなかった場合はstd::nulloptを保持する。
    std::unordered_map<HardwareVideoCodecType, std::optional<std::string>>
        detected_encoder_devices_;
    std::unordered_map<HardwareVideoCodecType, std::optional<std::string>>
        detected_decoder_devices_;
};

/// @endcond

}  // namespace v4l2
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_V4L2_V4L2_M2M_PROBE_HPP_ */
