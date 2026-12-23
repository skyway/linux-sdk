//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_V4L2_V4L2_M2M_VIDEO_DECODER_FACTORY_HPP_
#define SKYWAY_MEDIA_V4L2_V4L2_M2M_VIDEO_DECODER_FACTORY_HPP_

#include <memory>
#include <string>
#include <vector>

#include <api/environment/environment.h>
#include <api/video_codecs/video_decoder_factory.h>

#include "skyway/media/types.hpp"

namespace skyway {
namespace media {
namespace v4l2 {

/// @cond INTERNAL_SECTION

/// @brief V4L2 M2Mによる映像デコーダーファクトリ
/// @details 指定されたコーデックについて、コーデックごとのV4L2 M2M実装へ振り分ける。
class V4l2M2mVideoDecoderFactory : public webrtc::VideoDecoderFactory {
public:
    /// @param types ハードウェア実装を利用するコーデック
    /// @param device 利用するデバイスのパス
    V4l2M2mVideoDecoderFactory(const std::vector<HardwareVideoCodecType>& types,
                               const std::string& device);

    // Impl webrtc::VideoDecoderFactory
    std::vector<webrtc::SdpVideoFormat> GetSupportedFormats() const override;
    std::unique_ptr<webrtc::VideoDecoder> Create(const webrtc::Environment& env,
                                                 const webrtc::SdpVideoFormat& format) override;

private:
    std::vector<HardwareVideoCodecType> types_;
    std::string device_;
};

/// @endcond

}  // namespace v4l2
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_V4L2_V4L2_M2M_VIDEO_DECODER_FACTORY_HPP_ */
