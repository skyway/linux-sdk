//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_TYPES_HPP_
#define SKYWAY_MEDIA_TYPES_HPP_

#include <optional>
#include <string>
#include <vector>

/// @file types.hpp
/// @brief メディアに関する型を定義するヘッダーファイル

namespace skyway {
namespace media {

/// @brief オーディオバックエンドの種類
enum class AudioBackendType {
    /// @brief PulseAudioを使用します
    kPulseAudio,
    /// @brief オーディオバックエンドを使用しません
    kNone,
};

/// @brief ハードウェア実装を持つ映像コーデックの種類
enum class HardwareVideoCodecType {
    /// @brief H.264
    /// @details
    /// H.264は特許の対象となる技術を含むため、利用にあたり特許ライセンスが必要となる場合があります。
    /// 利用者の責任において、必要なライセンスを必ず確認してください。
    ///
    /// 詳細は[H.264ライセンスについて](https://skyway.ntt.com/ja/docs/user-guide/commons/codecs/#h-264%E3%83%A9%E3%82%A4%E3%82%BB%E3%83%B3%E3%82%B9%E3%81%AB%E3%81%A4%E3%81%84%E3%81%A6)をご確認ください。
    kH264,
};

/// @brief 映像コーデックの実装の種類
/// @details
/// ハードウェア実装で同時に利用できるエンコーダーとデコーダーの数には、
/// 端末のスペックに応じた上限があります。上限が映像の解像度によって異なる端末もあります。
/// エンコードおよびデコードできる映像の解像度にも、端末のスペックに応じた上限があります。
///
/// 上限を超えた映像はエンコードまたはデコードされず、送信または受信されません。
/// 受信側の端末でデコードできない映像は表示されないため、送信側で映像の解像度を調整してください。
enum class VideoCodecImplementation {
    /// @brief SkyWayが実行環境に応じて実装を自動選択します
    /// @details
    /// 利用可能なハードウェア実装があればそれを、無ければソフトウェア実装を利用します。
    /// ハードウェア実装はhardware_backendの指定に関係なく、
    /// NVIDIA Video Codec SDK、V4L2 M2M、VAAPIの順に優先して選択します。
    /// 選択された実装はInfoレベルのログに出力されます。
    kAuto,
    /// @brief ソフトウェア実装
    /// @details
    /// H.264はソフトウェア実装では使用することができません。
    kSoftware,
    /// @brief ハードウェア実装(バックエンドはVideoCodecHardwareBackendで指定)
    kHardware,
};

/// @brief ハードウェア実装のバックエンド
enum class VideoCodecHardwareBackend {
    /// @brief 実行環境で利用可能なバックエンドをSkyWayが自動選択します
    /// @details
    /// NVIDIA Video Codec SDK、V4L2 M2M、VAAPIの順に優先して選択します。
    kAuto,
    /// @brief NVIDIA Video Codec SDK
    /// @details
    /// NVIDIAドライバー580.178.04以降を推奨します。
    /// Ubuntu 20.04ではaptで580系をインストールできないため、NVIDIA公式サイトからインストールしてください。
    kNvidiaVideoCodec,
    /// @brief V4L2 M2M
    /// @details
    /// Raspberry Pi 4で動作を確認しています。
    /// Raspberry Pi 4でエンコードおよびデコードできる映像の解像度は、
    /// 幅と高さがそれぞれ1920ピクセルまでです。
    ///
    /// 実行するユーザーに/dev/video*へのアクセス権が必要です。
    /// 通常は実行するユーザーをvideoグループに所属させてください。
    kV4l2M2m,
    /// @brief VAAPI
    /// @details
    /// libva 2系(libva.so.2とlibva-drm.so.2)とVAAPIのドライバーが必要です。
    /// OSのカーネルとVAAPIのドライバーは利用するGPUに対応している必要があります。
    /// Ubuntu 20.04など古いOSは新しいGPUに対応しておらず、利用できない場合があります。
    /// その場合はGPUに対応したバージョンのOSを利用してください。
    ///
    /// 実行するユーザーに/dev/dri/renderD*へのアクセス権が必要です。
    /// 通常は実行するユーザーをrenderグループに所属させてください。
    ///
    /// IntelのGPUでドライバーが低電力エンコードにのみ対応する場合、
    /// エンコードにはHuCのファームウェアを有効にする必要があります。
    /// HuCのファームウェアが読み込まれていない場合はエンコーダーを利用できないか、
    /// ビットレートが制御されません。
    ///
    /// AMDのGPUでエンコードするにはMesa 24.3以降のVAAPIのドライバーが必要です。
    /// Ubuntu 24.04では更新を適用してください。
    /// Ubuntu 20.04と22.04の標準のパッケージでは、AMDのGPUでエンコーダーを利用できません。
    kVaapi,
};

/// @brief 映像コーデックごとに利用する実装の設定
struct VideoCodecSettings {
    /// @brief コーデックごとの実装の設定
    /// @details
    /// 対象のコーデックによって、利用にあたり特許ライセンスが必要となる場合があります。
    /// 利用者の責任において、必要なライセンスを必ず確認してください。
    /// H.264の場合は[H.264ライセンスについて](https://skyway.ntt.com/ja/docs/user-guide/commons/codecs/#h-264%E3%83%A9%E3%82%A4%E3%82%BB%E3%83%B3%E3%82%B9%E3%81%AB%E3%81%A4%E3%81%84%E3%81%A6)をご確認ください。
    struct Codec {
        /// @brief 対象のコーデック
        HardwareVideoCodecType type = HardwareVideoCodecType::kH264;
        /// @brief エンコーダーの実装
        VideoCodecImplementation encoder = VideoCodecImplementation::kSoftware;
        /// @brief デコーダーの実装
        VideoCodecImplementation decoder = VideoCodecImplementation::kSoftware;
        /// @brief kHardware選択時のバックエンド
        /// @details
        /// encoder/decoderにkAutoまたはkSoftwareを指定した場合は無視されます。
        VideoCodecHardwareBackend hardware_backend = VideoCodecHardwareBackend::kAuto;
    };
    /// @brief コーデックごとの実装の設定一覧
    std::vector<Codec> codecs;

    /// @brief NVIDIA Video Codec SDKバックエンドの詳細設定
    struct NvidiaVideoCodecOptions {
        /// @brief 利用するGPUのCUDAデバイス番号(0以上)
        int cuda_device_index = 0;
    };
    /// @brief NVIDIA Video Codec SDKバックエンドの詳細設定
    NvidiaVideoCodecOptions nvidia_video_codec;

    /// @brief V4L2 M2Mバックエンドの詳細設定
    struct V4l2M2mOptions {
        /// @brief エンコーダーに利用するデバイスのパス(未指定時は自動検出)
        std::optional<std::string> encoder_device;
        /// @brief デコーダーに利用するデバイスのパス(未指定時は自動検出)
        std::optional<std::string> decoder_device;
    };
    /// @brief V4L2 M2Mバックエンドの詳細設定
    V4l2M2mOptions v4l2_m2m;

    /// @brief VAAPIバックエンドの詳細設定
    struct VaapiOptions {
        /// @brief エンコーダーに利用するデバイスのパス(未指定時は自動検出)
        /// @details
        /// 自動検出では、/dev/dri/renderD128から番号順に確認し、最初に利用できたデバイスを使用します。
        std::optional<std::string> encoder_device;
        /// @brief デコーダーに利用するデバイスのパス(未指定時は自動検出)
        /// @details
        /// 自動検出では、/dev/dri/renderD128から番号順に確認し、最初に利用できたデバイスを使用します。
        std::optional<std::string> decoder_device;
    };
    /// @brief VAAPIバックエンドの詳細設定
    VaapiOptions vaapi;
};

/// @brief 実行環境で利用可能なハードウェア映像コーデック実装
/// @details
/// GetHardwareVideoEncoderCapabilities()/GetHardwareVideoDecoderCapabilities()の要素です。
/// リストに含まれるコーデックとバックエンドの組み合わせが利用可能であることを表します。
struct HardwareVideoCodecCapability {
    /// @brief コーデック
    HardwareVideoCodecType type = HardwareVideoCodecType::kH264;
    /// @brief バックエンド
    VideoCodecHardwareBackend backend = VideoCodecHardwareBackend::kAuto;
};

/// @brief 音声処理に関する設定
struct AudioProcessingOptions {
    /// @brief エコーキャンセラーを有効にします
    bool echo_cancellation = true;
    /// @brief 自動音量調整を有効にします
    bool auto_gain_control = true;
    /// @brief ノイズサプレッションを有効にします
    bool noise_suppression = true;
    /// @brief ハイパスフィルターを有効にします
    bool highpass_filter = true;
};

}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_TYPES_HPP_ */
