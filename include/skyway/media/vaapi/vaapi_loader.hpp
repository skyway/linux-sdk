//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_VAAPI_VAAPI_LOADER_HPP_
#define SKYWAY_MEDIA_VAAPI_VAAPI_LOADER_HPP_

#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

#include "skyway/global/logger.hpp"
#include "skyway/media/types.hpp"

namespace skyway {
namespace media {
namespace vaapi {

struct VaFunctions;
struct VaDevice;

/// @cond INTERNAL_SECTION

/// @brief VAAPIのライブラリを実行時ロードし、利用するデバイスを管理するクラス
/// @details
/// /dev/dri/renderD*を番号順に確認し、H.264のエンコード/デコードに対応したデバイスを探す。
/// 自動検出は初回のみ行い、見つからなかった場合も含めて結果を保持する。
/// デバイスパスが明示指定された場合は、そのデバイスが対応しているかのみを確認する。
class VaapiLoader {
public:
    static VaapiLoader& GetInstance();

    /// @brief 利用するデバイスパスを設定する。
    void SetDevices(const VideoCodecSettings::VaapiOptions& options);

    /// @brief 指定コーデックのエンコードに利用するデバイスのパスを返す。
    /// @param logger 共有ロガーが未設定のContext::Setup中にログを出力するためのロガー。
    /// nullptrの場合は共有ロガーへ出力する。
    std::optional<std::string> FindEncoderDevice(HardwareVideoCodecType type,
                                                 global::Logger* logger);
    /// @brief 指定コーデックのデコードに利用するデバイスのパスを返す。
    /// @param logger FindEncoderDeviceと同様。
    std::optional<std::string> FindDecoderDevice(HardwareVideoCodecType type,
                                                 global::Logger* logger);

    /// @brief 初期化済みのデバイスを返す。初期化できない場合はnullptrを返す。
    /// エンコードとデコードのどちらにも対応しない場合は、対応状況のみを持つデバイスを返す。
    VaDevice* GetDevice(const std::string& path);

private:
    VaapiLoader() = default;
    // ライブラリ(dlcloseしない)と初期化済みのデバイスはプロセス終了まで保持する。
    // プロセス終了処理中のドライバー呼び出しはドライバー側の終了処理と競合し得るため解放しない。
    ~VaapiLoader();

    bool Load(global::Logger* logger);
    // デバイスを開けなかった場合は、openのerrnoをopen_errnoへ格納する。
    // 開けたが初期化できなかった場合は、open_errnoを変更せずにnullptrを返す。
    VaDevice* GetDeviceInternal(const std::string& path, global::Logger* logger, int* open_errno);
    // 明示指定されたデバイスを確認する、または自動検出したデバイスを返す。
    std::optional<std::string> FindDevice(HardwareVideoCodecType type,
                                          bool encoder,
                                          global::Logger* logger);
    // 明示指定デバイスの検証、または/dev/dri/renderD*の中からコーデック対応デバイスを探す。
    std::optional<std::string> ProbeDevice(const std::optional<std::string>& configured_device,
                                           HardwareVideoCodecType type,
                                           bool encoder,
                                           global::Logger* logger);

    std::mutex mutex_;
    std::unique_ptr<VaFunctions> va_;
    bool load_failed_ = false;
    // デバイスのパスごとの初期化済みのデバイス
    std::unordered_map<std::string, std::unique_ptr<VaDevice>> devices_;
    std::optional<std::string> encoder_device_;
    std::optional<std::string> decoder_device_;
    // 自動検出の結果。見つからなかった場合はstd::nulloptを保持する。
    std::unordered_map<HardwareVideoCodecType, std::optional<std::string>>
        detected_encoder_devices_;
    std::unordered_map<HardwareVideoCodecType, std::optional<std::string>>
        detected_decoder_devices_;
};

/// @endcond

}  // namespace vaapi
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_VAAPI_VAAPI_LOADER_HPP_ */
