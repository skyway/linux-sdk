//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_NVCODEC_NV_CODEC_H264_ENCODER_HPP_
#define SKYWAY_MEDIA_NVCODEC_NV_CODEC_H264_ENCODER_HPP_

#include <cstdint>
#include <memory>
#include <vector>

#include <api/video_codecs/sdp_video_format.h>
#include <api/video_codecs/video_encoder.h>
#include <common_video/include/bitrate_adjuster.h>

namespace skyway {
namespace media {
namespace nvcodec {

/// @cond INTERNAL_SECTION

/// @brief NVENCによるH.264ハードウェアエンコーダー
class NvCodecH264Encoder : public webrtc::VideoEncoder {
public:
    /// @brief このエンコーダーがSDPで申告するフォーマット一覧を返す。
    static std::vector<webrtc::SdpVideoFormat> SupportedFormats();

    NvCodecH264Encoder();
    ~NvCodecH264Encoder();

    // Impl webrtc::VideoEncoder
    int InitEncode(const webrtc::VideoCodec* codec_settings, const Settings& settings) override;
    int32_t RegisterEncodeCompleteCallback(webrtc::EncodedImageCallback* callback) override;
    int32_t Release() override;
    int32_t Encode(const webrtc::VideoFrame& frame,
                   const std::vector<webrtc::VideoFrameType>* frame_types) override;
    void SetRates(const RateControlParameters& parameters) override;
    webrtc::VideoEncoder::EncoderInfo GetEncoderInfo() const override;

private:
    // NVENCの型をヘッダに露出させないため、セッション一式はcpp内で定義する。
    struct Session;

    bool InitSession();
    void DestroySession();
    // 設定値と異なる場合にビットレートとフレームレートを再設定する。
    // 失敗時はエラーログを出力しfalseを返す。
    bool Reconfigure(uint32_t bitrate_bps, uint32_t framerate);

    std::unique_ptr<Session> session_;
    webrtc::EncodedImageCallback* callback_ = nullptr;
    webrtc::BitrateAdjuster bitrate_adjuster_;
    int width_                       = 0;
    int height_                      = 0;
    uint32_t configured_bitrate_bps_ = 0;
    uint32_t configured_framerate_   = 0;
};

/// @endcond

}  // namespace nvcodec
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_NVCODEC_NV_CODEC_H264_ENCODER_HPP_ */
