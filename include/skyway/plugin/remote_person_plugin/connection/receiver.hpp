//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_PLUGIN_REMOTE_PERSON_PLUGIN_CONNECTION_RECEIVER_HPP_
#define SKYWAY_PLUGIN_REMOTE_PERSON_PLUGIN_CONNECTION_RECEIVER_HPP_

#include <api/media_stream_interface.h>
#include <api/peer_connection_interface.h>
#include <api/rtp_transceiver_interface.h>

#include <atomic>
#include <unordered_map>

#include "skyway/analytics/interface/analytics_client.hpp"
#include "skyway/core/interface/ice_manager.hpp"
#include "skyway/core/interface/subscription.hpp"
#include "skyway/core/stream/remote/data_stream.hpp"
#include "skyway/plugin/remote_person_plugin/connection/dto/message.hpp"
#include "skyway/plugin/remote_person_plugin/connection/peer.hpp"

namespace skyway {
namespace plugin {
namespace remote_person {
namespace connection {

class Receiver : public Peer,
                 public Peer::Listener,
                 public core::interface::Subscription::Callback,
                 public std::enable_shared_from_this<Receiver> {
public:
    Receiver(const signaling::interface::Member& remote_member,
             core::interface::IceManager* ice_manager,
             signaling::interface::SignalingClient* signaling_client,
             rtc::scoped_refptr<webrtc::PeerConnectionFactoryInterface> peer_connection_factory);
    ~Receiver();

    void Dispose();

    bool Subscribe(std::shared_ptr<core::interface::Subscription> subscription);

    bool Unsubscribe(const std::string& subscription_id);

    bool HandleProducePayloadPayload(const dto::ProducePayloadPayload& payload);

    bool HandleUnproducePayloadPayload(const dto::UnproducePayloadPayload& payload);

    bool HandleRestartIcePayloadPayload(const dto::RestartIcePayloadPayload& payload);

    bool ShouldClose();

    void OnConnect(rtc::scoped_refptr<webrtc::DataChannelInterface> data_channel,
                   const DataChannelLabel& label) override;
    void OnMessage(const webrtc::DataBuffer& buffer, const DataChannelLabel& label) override;

    const std::optional<nlohmann::json> GetStatsReport(
        std::shared_ptr<core::interface::Subscription> subscription) override;

protected:
    void OnConnectionChange(
        webrtc::PeerConnectionInterface::PeerConnectionState new_state) override;

    void OnTrack(rtc::scoped_refptr<webrtc::RtpTransceiverInterface> transceiver) override;

private:
    bool Answer(const std::string& remote_sdp);
    void SetupTransportAccessForStream();
    bool IsInvalidSignalingState();
    void AddSubscription(std::shared_ptr<core::interface::Subscription> subscription);
    void AddConnectionStateChangedTask(const core::ConnectionState new_state);
    void NotifyConnectionStateChanged(const core::ConnectionState new_state);

    std::weak_ptr<core::interface::Subscription> target_subscription_;
    std::mutex subscriptions_mutex_;
    std::vector<std::weak_ptr<core::interface::Subscription>> subscriptions_;
    std::mutex data_streams_mutex_;
    std::unordered_map<std::string, std::weak_ptr<core::stream::remote::RemoteDataStream>>
        data_streams_;
    std::mutex publication_info_mutex_;
    std::vector<dto::ProducePayloadPayloadInfo> publication_info_;
    std::atomic<bool> is_receiver_disposed_              = false;
    std::atomic<core::ConnectionState> connection_state_ = core::ConnectionState::kNew;

public:
    friend class RemotePersonPluginReceiverTest;
};

}  // namespace connection
}  // namespace remote_person
}  // namespace plugin
}  // namespace skyway

#endif
