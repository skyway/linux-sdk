//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_VAAPI_VAAPI_H264_ENCODER_HPP_
#define SKYWAY_MEDIA_VAAPI_VAAPI_H264_ENCODER_HPP_

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <api/video_codecs/sdp_video_format.h>
#include <api/video_codecs/video_encoder.h>
#include <common_video/include/bitrate_adjuster.h>

namespace skyway {
namespace media {
namespace vaapi {

/// @cond INTERNAL_SECTION

/// @brief VAAPIによるH.264ハードウェアエンコーダー
class VaapiH264Encoder : public webrtc::VideoEncoder {
public:
    /// @brief このエンコーダーがSDPで申告するフォーマット一覧を返す。
    static std::vector<webrtc::SdpVideoFormat> SupportedFormats();

    /// @param device 利用するデバイスのパス
    explicit VaapiH264Encoder(const std::string& device);
    ~VaapiH264Encoder();

    // Impl webrtc::VideoEncoder
    int InitEncode(const webrtc::VideoCodec* codec_settings, const Settings& settings) override;
    int32_t RegisterEncodeCompleteCallback(webrtc::EncodedImageCallback* callback) override;
    int32_t Release() override;
    int32_t Encode(const webrtc::VideoFrame& frame,
                   const std::vector<webrtc::VideoFrameType>* frame_types) override;
    void SetRates(const RateControlParameters& parameters) override;
    webrtc::VideoEncoder::EncoderInfo GetEncoderInfo() const override;

private:
    // VAAPIの型をヘッダに露出させないため、セッション一式はcpp内で定義する。
    struct Session;

    // 既存のセッションを破棄し、新しいセッションを生成する。
    // 失敗時はセッションを持たない状態となり、Encodeで間隔を空けて生成を再試行する。
    // ドライバーが対応しない解像度の場合は、解像度が変わるまで再試行しない。
    bool InitSession();
    // ビットレートとフレームレートの要求値を記録する。
    // セッションのH.264のレベルの上限を超える場合は、収まるレベルのSPSを付けたキーフレームを
    // 次に出力する。
    void Reconfigure(uint32_t bitrate_bps, uint32_t framerate);

    std::unique_ptr<Session> session_;
    std::string device_;
    webrtc::EncodedImageCallback* callback_ = nullptr;
    webrtc::BitrateAdjuster bitrate_adjuster_;
    int width_                       = 0;
    int height_                      = 0;
    uint32_t configured_bitrate_bps_ = 0;
    uint32_t configured_framerate_   = 0;
    // セッションの生成やエンコードに失敗した後に、セッションの生成を再試行する時刻。
    // 生成を試みるまでは再試行しない。
    std::chrono::steady_clock::time_point session_retry_time_ =
        std::chrono::steady_clock::time_point::max();
};

/// @endcond

}  // namespace vaapi
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_VAAPI_VAAPI_H264_ENCODER_HPP_ */
