//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_PLUGIN_REMOTE_PERSON_PLUGIN_CONNECTION_SENDER_HPP_
#define SKYWAY_PLUGIN_REMOTE_PERSON_PLUGIN_CONNECTION_SENDER_HPP_

#include <api/media_stream_interface.h>
#include <api/peer_connection_interface.h>
#include <api/rtp_transceiver_interface.h>

#include <atomic>
#include <condition_variable>
#include <unordered_map>

#include "skyway/analytics/interface/analytics_client.hpp"
#include "skyway/core/interface/ice_manager.hpp"
#include "skyway/core/interface/local_media_stream.hpp"
#include "skyway/core/interface/publication.hpp"
#include "skyway/core/stream/local/data_stream.hpp"
#include "skyway/global/interface/worker.hpp"
#include "skyway/model/domain.hpp"
#include "skyway/plugin/remote_person_plugin/connection/dto/message.hpp"
#include "skyway/plugin/remote_person_plugin/connection/peer.hpp"

namespace skyway {
namespace plugin {
namespace remote_person {
namespace connection {

class Sender : public Peer,
               public Peer::Listener,
               public core::stream::local::LocalDataStream::InternalListener,
               public core::interface::Publication::InternalListener,
               public core::interface::Publication::Callback,
               public std::enable_shared_from_this<Sender> {
public:
    using SubscriptionId = std::string;

    Sender(const signaling::interface::Member& remote_member,
           core::interface::IceManager* ice_manager,
           signaling::interface::SignalingClient* signaling_client,
           rtc::scoped_refptr<webrtc::PeerConnectionFactoryInterface> peer_connection_factory);
    ~Sender();

    void Dispose();

    bool Publish(std::shared_ptr<core::interface::Publication> publication,
                 const SubscriptionId& subscription_id);

    bool Unpublish(std::shared_ptr<core::interface::Publication> publication,
                   const bool skip_response_wait = false);

    bool HandleAnswerPayloadPayload(const dto::AnswerPayloadPayload& payload);

    bool ShouldClose();

    bool OnWriteData(const core::stream::local::LocalDataStream::SendingData& buffer,
                     const std::string& publication_id) override;

    void OnConnect(rtc::scoped_refptr<webrtc::DataChannelInterface> data_channel,
                   const DataChannelLabel& label) override;
    void OnDisconnect(const DataChannelLabel& label) override;
    void OnBufferedAmountChange(uint64_t sent_data_size, const DataChannelLabel& label) override;

    void OnEncodingsUpdated(std::shared_ptr<core::interface::Publication> publication,
                            std::vector<model::Encoding> encodings) override;
    void OnStreamReplaced(std::shared_ptr<core::interface::Publication>,
                          std::shared_ptr<core::interface::LocalMediaStream> stream) override;

    const std::optional<nlohmann::json> GetStatsReport(
        std::shared_ptr<core::interface::Publication> publication) override;

protected:
    void OnConnectionChange(
        webrtc::PeerConnectionInterface::PeerConnectionState new_state) override;

private:
    webrtc::SessionDescriptionInterface* CreateOffer(bool ice_restart);
    bool SetLocalDescription(webrtc::SessionDescriptionInterface* desc);
    bool ApplyCodecCapabilities(std::vector<model::Codec> codec_caps,
                                const std::string& mid,
                                std::string& sdp);
    bool ApplyEncoding(const model::Encoding& encoding,
                       rtc::scoped_refptr<webrtc::RtpTransceiverInterface> transceiver);
    dto::SenderProduceMessage CreateProduceMessage(
        const std::string& publication_id,
        std::shared_ptr<core::interface::LocalStream> stream,
        const std::string& sdp,
        std::optional<std::string> mid);

    rtc::scoped_refptr<webrtc::RtpTransceiverInterface> GetTransceiver(
        const std::string& publication_id);
    bool SetTransceiver(rtc::scoped_refptr<webrtc::RtpTransceiverInterface> transceiver,
                        const std::string& publication_id);
    bool RestartIce();
    bool WaitForBufferedAmountLow(const std::string& publication_id);

    void AddConnectionStateChangedTask(const core::ConnectionState new_state);
    void NotifyConnectionStateChanged(const core::ConnectionState new_state);
    void NotifyCurrentConnectionState(std::shared_ptr<core::interface::Publication> publication,
                                      const uint64_t notified_count_on_added);
    void UpdateIceServers();

    uint64_t AddPublication(std::shared_ptr<core::interface::Publication> publication);
    void RemovePublication(std::shared_ptr<core::interface::Publication> publication);
    void RemoveFromPublication(std::shared_ptr<core::interface::Publication> publication);
    void Reconnect(int max_ice_restart_count);
    void NotifyDataStreamWritable(const DataChannelLabel& label, bool is_writable);

    using PublicationId = std::string;
    std::mutex transceivers_mutex_;
    std::unordered_map<PublicationId, rtc::scoped_refptr<webrtc::RtpTransceiverInterface>>
        transceivers_;
    std::mutex publications_mutex_;
    std::vector<std::weak_ptr<core::interface::Publication>> publications_;
    std::unique_ptr<global::interface::Worker> reconnect_worker_;
    std::mutex send_data_mtx_;
    std::mutex buffered_amount_mtx_;
    std::condition_variable buffered_amount_cv_;

    core::interface::IceManager* ice_manager_;
    std::atomic<bool> is_sender_disposed_                = false;
    std::atomic<core::ConnectionState> connection_state_ = core::ConnectionState::kNew;

    uint64_t connection_state_notified_count_ = 0;

public:
    friend class P2PConnectionTest;
    friend class RemotePersonPluginSenderTest;
};

}  // namespace connection
}  // namespace remote_person
}  // namespace plugin
}  // namespace skyway

#endif
