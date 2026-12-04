//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_PLUGIN_SFU_BOT_PLUGIN_CONNECTION_SENDER_HPP_
#define SKYWAY_PLUGIN_SFU_BOT_PLUGIN_CONNECTION_SENDER_HPP_

#include <Transport.hpp>
#include <optional>

#include "skyway/core/connection_state.hpp"
#include "skyway/core/interface/local_media_stream.hpp"
#include "skyway/core/interface/publication.hpp"
#include "skyway/plugin/sfu_bot_plugin/forwarding.hpp"
#include "skyway/plugin/sfu_bot_plugin/interface/sfu_api_client.hpp"
#include "skyway/plugin/sfu_bot_plugin/interface/sfu_connection.hpp"
#include "skyway/plugin/sfu_bot_plugin/interface/transport_repository.hpp"

namespace skyway {
namespace plugin {
namespace sfu_bot {
namespace connection {

class Sender : public interface::SendTransport::Listener,
               public mediasoupclient::Producer::Listener,
               public core::interface::Publication::InternalListener,
               public core::interface::Publication::Callback,
               public core::ConnectionStateChangeNotifiable,
               public std::enable_shared_from_this<Sender> {
public:
    Sender(const std::string& local_person_id,
           const std::string& bot_id,
           interface::SfuApiClient* client,
           interface::TransportRepository* transport_repo,
           std::shared_ptr<core::interface::Publication> publication,
           ForwardingConfigure configure);
    ~Sender();
    std::optional<interface::StartForwardingResult> StartForwarding(
        const interface::Device::PeerConnectionOptions* pc_options);
    bool StopForwarding(bool with_api_request);
    void Dispose();

    std::future<std::string> OnProduce(mediasoupclient::SendTransport* transport,
                                       const std::string& kind,
                                       nlohmann::json rtp_parameters,
                                       const nlohmann::json& app_data) override;

    void OnTransportClose(mediasoupclient::Producer* producer) override;

    void OnEncodingsUpdated(std::shared_ptr<core::interface::Publication> publication,
                            std::vector<model::Encoding> encodings) override;
    void OnStreamReplaced(std::shared_ptr<core::interface::Publication> publication,
                          std::shared_ptr<core::interface::LocalMediaStream> stream) override;

    const std::optional<nlohmann::json> GetStatsReport(
        std::shared_ptr<core::interface::Publication> publication) override;

    void OnConnectionStateChanged(const core::ConnectionState new_state) override;

private:
    void CleanupSenderState();
    std::shared_ptr<interface::SendTransport> AcquireSendTransport(
        const dto::StartForwardingResponse& response,
        const interface::Device::PeerConnectionOptions* pc_options);
    std::shared_ptr<interface::SendTransport> GetSendTransport();
    bool ApplyEncoding(std::vector<model::Encoding> encoding);
    bool Produce(const std::string& transaction_id);
    void SetupTransportAccessForStream(std::shared_ptr<core::interface::Publication> publication);
    bool SupportedCodecs(const std::vector<model::Codec>& codecs);

    std::string local_person_id_;
    std::string bot_id_;
    interface::SfuApiClient* client_;
    interface::TransportRepository* transport_repo_;

    std::weak_ptr<core::interface::Publication> publication_;
    ForwardingConfigure configure_;

    std::optional<std::string> transport_id_;
    ProducerId producer_id_;

    std::optional<std::string> forwarding_id_;
    std::optional<std::string> transaction_id_;
    std::atomic<bool> is_disposed_             = false;
    std::atomic<bool> sender_state_cleaned_up_ = false;

public:
    friend class SfuBotPluginSenderTest;
};

}  // namespace connection
}  // namespace sfu_bot
}  // namespace plugin
}  // namespace skyway

#endif
