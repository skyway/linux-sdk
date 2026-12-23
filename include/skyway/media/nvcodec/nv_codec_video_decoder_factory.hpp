//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_NVCODEC_NV_CODEC_VIDEO_DECODER_FACTORY_HPP_
#define SKYWAY_MEDIA_NVCODEC_NV_CODEC_VIDEO_DECODER_FACTORY_HPP_

#include <memory>
#include <vector>

#include <api/environment/environment.h>
#include <api/video_codecs/video_decoder_factory.h>

#include "skyway/media/types.hpp"

namespace skyway {
namespace media {
namespace nvcodec {

/// @cond INTERNAL_SECTION

/// @brief NVIDIA Video Codec SDKによる映像デコーダーファクトリ
/// @details 指定されたコーデックについて、コーデックごとのNVDEC実装へ振り分ける。
class NvCodecVideoDecoderFactory : public webrtc::VideoDecoderFactory {
public:
    explicit NvCodecVideoDecoderFactory(const std::vector<HardwareVideoCodecType>& types);

    // Impl webrtc::VideoDecoderFactory
    std::vector<webrtc::SdpVideoFormat> GetSupportedFormats() const override;
    std::unique_ptr<webrtc::VideoDecoder> Create(const webrtc::Environment& env,
                                                 const webrtc::SdpVideoFormat& format) override;

private:
    std::vector<HardwareVideoCodecType> types_;
};

/// @endcond

}  // namespace nvcodec
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_NVCODEC_NV_CODEC_VIDEO_DECODER_FACTORY_HPP_ */
