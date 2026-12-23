//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_V4L2_V4L2_M2M_H264_DECODER_HPP_
#define SKYWAY_MEDIA_V4L2_V4L2_M2M_H264_DECODER_HPP_

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <api/video_codecs/sdp_video_format.h>
#include <api/video_codecs/video_decoder.h>
#include <common_video/include/video_frame_buffer_pool.h>

namespace skyway {
namespace media {
namespace v4l2 {

/// @cond INTERNAL_SECTION

struct DequeuedBuffer;

/// @brief V4L2 M2MによるH.264ハードウェアデコーダー
class V4l2M2mH264Decoder : public webrtc::VideoDecoder {
public:
    /// @brief このデコーダーがSDPで申告するフォーマット一覧を返す。
    static std::vector<webrtc::SdpVideoFormat> SupportedFormats();

    /// @param device 利用するデバイスのパス
    explicit V4l2M2mH264Decoder(const std::string& device);
    ~V4l2M2mH264Decoder();

    // Impl webrtc::VideoDecoder
    bool Configure(const Settings& settings) override;
    int32_t Decode(const webrtc::EncodedImage& input_image, int64_t render_time_ms) override;
    int32_t RegisterDecodeCompleteCallback(webrtc::DecodedImageCallback* callback) override;
    int32_t Release() override;
    DecoderInfo GetDecoderInfo() const override;

private:
    // V4L2の型をヘッダに露出させないため、セッション一式はcpp内で定義する。
    struct Session;

    // 既存のセッションを破棄し、新しいセッションを生成する。
    // 失敗時はセッションを持たない状態となり、Decodeで間隔を空けて生成を再試行する。
    bool InitSession();
    // SOURCE_CHANGEを処理し、デコード済みフレームを取り出して渡し続けるスレッドを開始する。
    void StartCaptureThread();
    // CAPTUREスレッドを停止する。
    void StopCaptureThread();
    // SOURCE_CHANGEを処理し、デコード済みフレームを取り出して渡し続ける。
    // 停止を要求されるか、CAPTUREキューを扱えなくなると終了する。
    void CaptureLoop();
    // SOURCE_CHANGEを取り出し、CAPTUREキューを構築する。構築できなかった場合はfalseを返す。
    bool HandleSourceChange();
    // CAPTUREキューから待たずに取り出せるデコード済みフレームを全て取り出して渡す。
    // 失敗時はfalseを返す。
    bool DrainCaptureQueue();
    // CAPTUREキューからデコード済みフレームを1つ取り出して渡し、バッファをキューへ戻す。
    // 失敗時はfalseを返す。
    bool DequeueDecodedFrame();
    // キューから取り出したデコード済みフレームをI420Bufferへコピーしてコールバックへ渡す。
    void DeliverDecodedFrame(const DequeuedBuffer& decoded);

    std::unique_ptr<Session> session_;
    std::string device_;
    std::atomic<webrtc::DecodedImageCallback*> callback_{nullptr};
    // デコード済みフレームのバッファをフレームごとに確保しないよう使い回す。
    // CAPTUREスレッドだけが使う。
    webrtc::VideoFrameBufferPool buffer_pool_;
    std::thread capture_thread_;
    // OUTPUTバッファとして要求するサイズ。収まらない入力が届いた場合に広げる。
    size_t input_buffer_size_ = 1024 * 1024;
    // ハードウェアが対応しない解像度の映像を受信している間はtrue。
    std::atomic<bool> unsupported_resolution_{false};
    // セッションの生成に失敗した後に生成を再試行する時刻。生成を試みるまでは再試行しない。
    std::chrono::steady_clock::time_point session_retry_time_ =
        std::chrono::steady_clock::time_point::max();
};

/// @endcond

}  // namespace v4l2
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_V4L2_V4L2_M2M_H264_DECODER_HPP_ */
