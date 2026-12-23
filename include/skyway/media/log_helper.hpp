//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_LOG_HELPER_HPP_
#define SKYWAY_MEDIA_LOG_HELPER_HPP_

#include <string>

#include "skyway/global/logger.hpp"

namespace skyway {
namespace media {
namespace log_helper {

/// @cond INTERNAL_SECTION

// Context::Setup中は共有ロガーが未設定でSKW_*マクロが機能しないため、
// loggerが渡された場合はそちらへ出力する。
// nullptrの場合は共有ロガーへ出力する。
void LogDebug(global::Logger* logger, const std::string& message);
void LogInfo(global::Logger* logger, const std::string& message);
void LogWarn(global::Logger* logger, const std::string& message);
void LogError(global::Logger* logger, const std::string& message);

/// @endcond

}  // namespace log_helper
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_LOG_HELPER_HPP_ */
