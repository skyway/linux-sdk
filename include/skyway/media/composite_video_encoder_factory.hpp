//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_COMPOSITE_VIDEO_ENCODER_FACTORY_HPP_
#define SKYWAY_MEDIA_COMPOSITE_VIDEO_ENCODER_FACTORY_HPP_

#include <memory>
#include <vector>

#include <api/environment/environment.h>
#include <api/video_codecs/video_encoder_factory.h>

#include "skyway/media/video_codec_support.hpp"

namespace skyway {
namespace media {

/// @cond INTERNAL_SECTION

/// @brief
/// ソフトウェア実装と各ハードウェアバックエンドのファクトリを合成した映像エンコーダーファクトリ
class CompositeVideoEncoderFactory : public webrtc::VideoEncoderFactory {
public:
    explicit CompositeVideoEncoderFactory(const ResolvedVideoCodecSettings& settings);

    // Impl webrtc::VideoEncoderFactory
    std::vector<webrtc::SdpVideoFormat> GetSupportedFormats() const override;
    std::unique_ptr<webrtc::VideoEncoder> Create(const webrtc::Environment& env,
                                                 const webrtc::SdpVideoFormat& format) override;

private:
    std::vector<std::unique_ptr<webrtc::VideoEncoderFactory>> factories_;
};

/// @endcond

}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_COMPOSITE_VIDEO_ENCODER_FACTORY_HPP_ */
