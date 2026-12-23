//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_NVCODEC_NV_CODEC_VIDEO_ENCODER_FACTORY_HPP_
#define SKYWAY_MEDIA_NVCODEC_NV_CODEC_VIDEO_ENCODER_FACTORY_HPP_

#include <memory>
#include <vector>

#include <api/environment/environment.h>
#include <api/video_codecs/video_encoder_factory.h>

#include "skyway/media/types.hpp"

namespace skyway {
namespace media {
namespace nvcodec {

/// @cond INTERNAL_SECTION

/// @brief NVIDIA Video Codec SDKによる映像エンコーダーファクトリ
/// @details 指定されたコーデックについて、コーデックごとのNVENC実装へ振り分ける。
class NvCodecVideoEncoderFactory : public webrtc::VideoEncoderFactory {
public:
    explicit NvCodecVideoEncoderFactory(const std::vector<HardwareVideoCodecType>& types);

    // Impl webrtc::VideoEncoderFactory
    std::vector<webrtc::SdpVideoFormat> GetSupportedFormats() const override;
    std::unique_ptr<webrtc::VideoEncoder> Create(const webrtc::Environment& env,
                                                 const webrtc::SdpVideoFormat& format) override;

private:
    std::vector<HardwareVideoCodecType> types_;
};

/// @endcond

}  // namespace nvcodec
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_NVCODEC_NV_CODEC_VIDEO_ENCODER_FACTORY_HPP_ */
