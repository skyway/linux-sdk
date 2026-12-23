//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_V4L2_V4L2_M2M_VIDEO_ENCODER_FACTORY_HPP_
#define SKYWAY_MEDIA_V4L2_V4L2_M2M_VIDEO_ENCODER_FACTORY_HPP_

#include <memory>
#include <string>
#include <vector>

#include <api/environment/environment.h>
#include <api/video_codecs/video_encoder_factory.h>

#include "skyway/media/types.hpp"

namespace skyway {
namespace media {
namespace v4l2 {

/// @cond INTERNAL_SECTION

/// @brief V4L2 M2Mによる映像エンコーダーファクトリ
/// @details 指定されたコーデックについて、コーデックごとのV4L2 M2M実装へ振り分ける。
class V4l2M2mVideoEncoderFactory : public webrtc::VideoEncoderFactory {
public:
    /// @param types ハードウェア実装を利用するコーデック
    /// @param device 利用するデバイスのパス
    V4l2M2mVideoEncoderFactory(const std::vector<HardwareVideoCodecType>& types,
                               const std::string& device);

    // Impl webrtc::VideoEncoderFactory
    std::vector<webrtc::SdpVideoFormat> GetSupportedFormats() const override;
    std::unique_ptr<webrtc::VideoEncoder> Create(const webrtc::Environment& env,
                                                 const webrtc::SdpVideoFormat& format) override;

private:
    std::vector<HardwareVideoCodecType> types_;
    std::string device_;
};

/// @endcond

}  // namespace v4l2
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_V4L2_V4L2_M2M_VIDEO_ENCODER_FACTORY_HPP_ */
