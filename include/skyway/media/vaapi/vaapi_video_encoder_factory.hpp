//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_VAAPI_VAAPI_VIDEO_ENCODER_FACTORY_HPP_
#define SKYWAY_MEDIA_VAAPI_VAAPI_VIDEO_ENCODER_FACTORY_HPP_

#include <memory>
#include <string>
#include <vector>

#include <api/environment/environment.h>
#include <api/video_codecs/video_encoder_factory.h>

#include "skyway/media/types.hpp"

namespace skyway {
namespace media {
namespace vaapi {

/// @cond INTERNAL_SECTION

/// @brief VAAPIによる映像エンコーダーファクトリ
/// @details 指定されたコーデックについて、コーデックごとのVAAPI実装へ振り分ける。
class VaapiVideoEncoderFactory : public webrtc::VideoEncoderFactory {
public:
    /// @param types ハードウェア実装を利用するコーデック
    /// @param device 利用するデバイスのパス
    VaapiVideoEncoderFactory(const std::vector<HardwareVideoCodecType>& types,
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

}  // namespace vaapi
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_VAAPI_VAAPI_VIDEO_ENCODER_FACTORY_HPP_ */
