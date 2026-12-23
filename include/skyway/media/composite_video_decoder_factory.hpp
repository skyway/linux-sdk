//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_COMPOSITE_VIDEO_DECODER_FACTORY_HPP_
#define SKYWAY_MEDIA_COMPOSITE_VIDEO_DECODER_FACTORY_HPP_

#include <memory>
#include <vector>

#include <api/environment/environment.h>
#include <api/video_codecs/video_decoder_factory.h>

#include "skyway/media/video_codec_support.hpp"

namespace skyway {
namespace media {

/// @cond INTERNAL_SECTION

/// @brief
/// ソフトウェア実装と各ハードウェアバックエンドのファクトリを合成した映像デコーダーファクトリ
class CompositeVideoDecoderFactory : public webrtc::VideoDecoderFactory {
public:
    explicit CompositeVideoDecoderFactory(const ResolvedVideoCodecSettings& settings);

    // Impl webrtc::VideoDecoderFactory
    std::vector<webrtc::SdpVideoFormat> GetSupportedFormats() const override;
    std::unique_ptr<webrtc::VideoDecoder> Create(const webrtc::Environment& env,
                                                 const webrtc::SdpVideoFormat& format) override;

private:
    std::vector<std::unique_ptr<webrtc::VideoDecoderFactory>> factories_;
};

/// @endcond

}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_COMPOSITE_VIDEO_DECODER_FACTORY_HPP_ */
