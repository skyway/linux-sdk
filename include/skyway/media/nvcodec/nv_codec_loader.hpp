//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_MEDIA_NVCODEC_NV_CODEC_LOADER_HPP_
#define SKYWAY_MEDIA_NVCODEC_NV_CODEC_LOADER_HPP_

#include <memory>
#include <mutex>
#include <unordered_map>

#include "skyway/global/logger.hpp"
#include "skyway/media/types.hpp"

struct CUctx_st;

namespace skyway {
namespace media {
namespace nvcodec {

struct CudaFunctions;
struct NvencFunctions;
struct CuvidFunctions;

/// @cond INTERNAL_SECTION

/// @brief NVIDIAドライバーのライブラリを実行時ロードし、共有リソースを管理するクラス
class NvCodecLoader {
public:
    static NvCodecLoader& GetInstance();

    /// @brief 実行環境のNVENCで指定コーデックのエンコードが利用可能か。
    /// @param logger 共有ロガーが未設定のContext::Setup中にログを出力するためのロガー。
    /// nullptrの場合は共有ロガーへ出力する。
    bool IsEncoderAvailable(HardwareVideoCodecType type, global::Logger* logger);
    /// @brief 実行環境のNVDECで指定コーデックのデコードが利用可能か。
    /// @param logger IsEncoderAvailableと同様。
    bool IsDecoderAvailable(HardwareVideoCodecType type, global::Logger* logger);

    CudaFunctions* Cuda();
    NvencFunctions* Nvenc();
    CuvidFunctions* Cuvid();
    CUctx_st* GetCudaContext();

    /// @brief 利用するCUDAデバイス番号を設定する
    void SetCudaDeviceIndex(int device_index);

private:
    NvCodecLoader() = default;
    // ドライバーライブラリ(dlcloseしない)と共有CUDAコンテキストはプロセス終了まで保持する。
    // プロセス終了処理中のCUDA呼び出しはドライバー側の終了処理と競合し得るため解放しない。
    ~NvCodecLoader();

    bool LoadCuda(global::Logger* logger);
    bool LoadNvenc(global::Logger* logger);
    bool LoadCuvid(global::Logger* logger);
    CUctx_st* GetCudaContextInternal(global::Logger* logger);

    std::mutex mutex_;
    std::unique_ptr<CudaFunctions> cuda_;
    std::unique_ptr<NvencFunctions> nvenc_;
    std::unique_ptr<CuvidFunctions> cuvid_;
    // デバイス番号ごとのCUDAコンテキスト
    std::unordered_map<int, CUctx_st*> cuda_contexts_;
    int cuda_device_index_  = 0;
    bool cuda_load_failed_  = false;
    bool nvenc_load_failed_ = false;
    bool cuvid_load_failed_ = false;
};

/// @endcond

}  // namespace nvcodec
}  // namespace media
}  // namespace skyway

#endif /* SKYWAY_MEDIA_NVCODEC_NV_CODEC_LOADER_HPP_ */
