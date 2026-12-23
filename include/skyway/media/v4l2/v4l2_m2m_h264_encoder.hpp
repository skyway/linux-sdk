//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_V4L2_V4L2_M2M_H264_ENCODER_HPP_
#define SKYWAY_MEDIA_V4L2_V4L2_M2M_H264_ENCODER_HPP_

#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <api/video_codecs/sdp_video_format.h>
#include <api/video_codecs/video_encoder.h>
#include <common_video/include/bitrate_adjuster.h>

namespace skyway {
namespace media {
namespace v4l2 {

/// @cond INTERNAL_SECTION

struct DequeuedBuffer;

/// @brief V4L2 M2MによるH.264ハードウェアエンコーダー
class V4l2M2mH264Encoder : public webrtc::VideoEncoder {
public:
    /// @brief このエンコーダーがSDPで申告するフォーマット一覧を返す。
    static std::vector<webrtc::SdpVideoFormat> SupportedFormats();

    /// @param device 利用するデバイスのパス
    explicit V4l2M2mH264Encoder(const std::string& device);
    ~V4l2M2mH264Encoder();

    // Impl webrtc::VideoEncoder
    int InitEncode(const webrtc::VideoCodec* codec_settings, const Settings& settings) override;
    int32_t RegisterEncodeCompleteCallback(webrtc::EncodedImageCallback* callback) override;
    int32_t Release() override;
    int32_t Encode(const webrtc::VideoFrame& frame,
                   const std::vector<webrtc::VideoFrameType>* frame_types) override;
    void SetRates(const RateControlParameters& parameters) override;
    webrtc::VideoEncoder::EncoderInfo GetEncoderInfo() const override;

private:
    // V4L2の型をヘッダに露出させないため、セッション一式はcpp内で定義する。
    struct Session;

    // 既存のセッションを破棄し、新しいセッションを生成する。
    // 失敗時はセッションを持たない状態となり、Encodeで間隔を空けて生成を再試行する。
    // ドライバーが対応しない解像度の場合は、解像度が変わるまで再試行しない。
    bool InitSession();
    // 設定値と異なる場合にビットレートとフレームレートを再設定する。
    // セッションのH.264のレベルの上限を超える場合は、収まるレベルでセッションを作り直す。
    // セッションが無い間は要求値の記録のみ行う。失敗時はエラーログを出力しfalseを返す。
    bool Reconfigure(uint32_t bitrate_bps, uint32_t framerate);
    // CAPTUREキューからエンコード済みフレームを取り出して渡し続けるスレッドを開始する。
    void StartCaptureThread();
    // CAPTUREスレッドを停止する。
    void StopCaptureThread();
    // CAPTUREキューからエンコード済みフレームを取り出して渡し続ける。停止を要求されると終了する。
    void CaptureLoop();
    // 最後にキューした入力のエンコード済みフレームを取り出すまで、CAPTUREキューから取り出して渡す。
    // CAPTUREスレッドの停止後に呼ぶ。
    void DrainCaptureQueue();
    // 取り出したエンコード済みフレームをコールバックへ渡し、CAPTUREバッファをキューへ戻す。
    // エラーフラグの付いた出力と空の出力は渡さない。
    void DeliverEncodedImage(const DequeuedBuffer& output, uint32_t rtp_timestamp);

    std::unique_ptr<Session> session_;
    std::string device_;
    std::atomic<webrtc::EncodedImageCallback*> callback_{nullptr};
    webrtc::BitrateAdjuster bitrate_adjuster_;
    std::thread capture_thread_;
    int width_                       = 0;
    int height_                      = 0;
    uint32_t configured_bitrate_bps_ = 0;
    uint32_t configured_framerate_   = 0;
    // セッションの生成に失敗した後に生成を再試行する時刻。生成を試みるまでは再試行しない。
    std::chrono::steady_clock::time_point session_retry_time_ =
        std::chrono::steady_clock::time_point::max();
};

/// @endcond

}  // namespace v4l2
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_V4L2_V4L2_M2M_H264_ENCODER_HPP_ */
