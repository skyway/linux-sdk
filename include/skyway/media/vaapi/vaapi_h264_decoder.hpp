//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_VAAPI_VAAPI_H264_DECODER_HPP_
#define SKYWAY_MEDIA_VAAPI_VAAPI_H264_DECODER_HPP_

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <api/video_codecs/sdp_video_format.h>
#include <api/video_codecs/video_decoder.h>
#include <common_video/include/video_frame_buffer_pool.h>

namespace skyway {
namespace media {
namespace vaapi {

/// @cond INTERNAL_SECTION

/// @brief VAAPIによるH.264ハードウェアデコーダー
/// @details
/// VAAPIはビットストリームの解析と参照フレームの管理を行わないため、
/// ChromiumのH.264のパーサーとデコーダー(deps/chromium)で行う。
class VaapiH264Decoder : public webrtc::VideoDecoder {
public:
    /// @brief このデコーダーがSDPで申告するフォーマット一覧を返す。
    static std::vector<webrtc::SdpVideoFormat> SupportedFormats();

    /// @param device 利用するデバイスのパス
    explicit VaapiH264Decoder(const std::string& device);
    ~VaapiH264Decoder();

    // Impl webrtc::VideoDecoder
    bool Configure(const Settings& settings) override;
    int32_t Decode(const webrtc::EncodedImage& input_image, int64_t render_time_ms) override;
    int32_t RegisterDecodeCompleteCallback(webrtc::DecodedImageCallback* callback) override;
    int32_t Release() override;
    DecoderInfo GetDecoderInfo() const override;

private:
    // VAAPIとChromiumの型をヘッダに露出させないため、セッション一式はcpp内で定義する。
    struct Session;

    // 新しいセッションを生成する。
    // 失敗時はセッションを持たない状態となり、Decodeで間隔を空けて生成を再試行する。
    bool InitSession();

    std::unique_ptr<Session> session_;
    std::string device_;
    webrtc::DecodedImageCallback* callback_ = nullptr;
    // デコード済みフレームのバッファをフレームごとに確保しないよう使い回す。
    webrtc::VideoFrameBufferPool buffer_pool_;
    // セッションの生成に失敗した後に生成を再試行する時刻。生成を試みるまでは再試行しない。
    std::chrono::steady_clock::time_point session_retry_time_ =
        std::chrono::steady_clock::time_point::max();
};

/// @endcond

}  // namespace vaapi
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_VAAPI_VAAPI_H264_DECODER_HPP_ */
