//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_H264_LEVEL_HELPER_HPP_
#define SKYWAY_MEDIA_H264_LEVEL_HELPER_HPP_

#include <cstdint>
#include <optional>

#include <api/video_codecs/h264_profile_level_id.h>

namespace skyway {
namespace media {
namespace h264_level_helper {

/// @cond INTERNAL_SECTION

// 解像度、フレームレート、ビットレートが上限に収まる最小のH.264のレベルを返す。
// SDPで申告するレベル3.1から5.2までを対象とし、収まるレベルが無い場合はstd::nulloptを返す。
std::optional<webrtc::H264Level> SelectLevel(int width,
                                             int height,
                                             uint32_t framerate,
                                             uint32_t bitrate_bps);

/// @endcond

}  // namespace h264_level_helper
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_H264_LEVEL_HELPER_HPP_ */
