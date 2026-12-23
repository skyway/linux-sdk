//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_V4L2_V4L2_M2M_QUEUE_HPP_
#define SKYWAY_MEDIA_V4L2_V4L2_M2M_QUEUE_HPP_

#include <poll.h>
#include <sys/time.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace skyway {
namespace media {
namespace v4l2 {

/// @cond INTERNAL_SECTION

// V4L2 M2Mのエンコーダー/デコーダーで共通するキュー操作をまとめたヘッダー

/// @brief mmapしたV4L2バッファ
struct MappedBuffer {
    void* start   = nullptr;
    size_t length = 0;
};

/// @brief キューから取り出したバッファの情報
struct DequeuedBuffer {
    uint32_t index    = 0;
    size_t bytesused  = 0;
    uint32_t flags    = 0;
    timeval timestamp = {};
};

/// @brief シグナル割り込み(EINTR)を再試行するioctl
int Xioctl(int fd, unsigned long request, void* arg);

/// @brief シグナル割り込み(EINTR)を再試行するpoll
/// @details
/// pollはSA_RESTARTを指定したシグナルでも再開されないため、EINTRの場合は残り時間で待ち直す。
/// timeout_msに負の値を指定した場合は、イベントが発生するまで待つ。
int Xpoll(pollfd* poll_fds, nfds_t count, int timeout_ms);
/// @brief 1つのfdを対象とするXpoll
int Xpoll(pollfd* poll_fd, int timeout_ms);

/// @brief デバイスがMPLANE(マルチプレーン)のM2Mデバイスかを返す。失敗時はエラーログを出力する。
std::optional<bool> IsMplaneDevice(int fd);

/// @brief V4L2のコントロールが利用できるかを返す。
bool IsControlSupported(int fd, uint32_t id);

/// @brief RTPタイムスタンプ(90kHz)をV4L2のタイムスタンプへ変換する。
timeval ToV4l2Timestamp(uint32_t rtp_timestamp);

/// @brief V4L2のタイムスタンプをRTPタイムスタンプ(90kHz)へ変換する。
uint32_t ToRtpTimestamp(const timeval& timestamp);

/// @brief 指定キューのバッファを確保してmmapする。
bool AllocateBuffers(
    int fd, uint32_t buf_type, bool mplane, uint32_t count, std::vector<MappedBuffer>* buffers);

/// @brief 指定キューのmmapを解放し、バッファを返却する。失敗時はエラーログを出力する。
void ReleaseBuffers(int fd, uint32_t buf_type, std::vector<MappedBuffer>* buffers);

/// @brief データを格納したバッファをキューへ入れる。
bool QueueBuffer(int fd,
                 uint32_t buf_type,
                 bool mplane,
                 uint32_t index,
                 size_t bytesused,
                 const timeval& timestamp);
/// @brief 空のバッファをキューへ戻す。
bool QueueBuffer(int fd, uint32_t buf_type, bool mplane, uint32_t index);

/// @brief キューからバッファを取り出す。
std::optional<DequeuedBuffer> DequeueBuffer(int fd, uint32_t buf_type, bool mplane);

/// @brief 指定キューのストリーミングを停止する。失敗時はエラーログを出力する。
void StopStreaming(int fd, uint32_t buf_type);

/// @endcond

}  // namespace v4l2
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_V4L2_V4L2_M2M_QUEUE_HPP_ */
