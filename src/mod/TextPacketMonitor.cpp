#include "mod/TextPacketMonitor.h"

#include "ll/api/event/EventBus.h"
#include "ll/api/event/network/PacketSendBeforeEvent.h"
#include "ll/api/mod/RegisterHelper.h"

#include "mc/network/MinecraftPacketIds.h"
#include "mc/network/packet/TextPacket.h"

namespace text_packet_monitor {

TextPacketMonitor& TextPacketMonitor::getInstance() {
    static TextPacketMonitor instance;
    return instance;
}

bool TextPacketMonitor::load() {
    getSelf().getLogger().info("TextPacketMonitor 加载中...");
    return true;
}

bool TextPacketMonitor::enable() {
    auto& bus = ll::event::EventBus::getInstance();

    // 注册数据包发送前事件监听器
    bus.emplaceListener<ll::event::PacketSendBeforeEvent>([](ll::event::PacketSendBeforeEvent& ev) {
        auto packet = ev.getPacket();

        // 仅处理文本数据包
        if (packet->getId() != MinecraftPacketIds::Text) {
            return;
        }

        auto* textPkt = static_cast<TextPacket*>(packet.get());

        // 打印基础信息
        ll::mod::NativeMod::current()->getLogger().info(
            "[TextPacket] Type: {} | Name: {} | Message: '{}'",
            static_cast<int>(textPkt->mType),
            textPkt->mSourceName.empty() ? "(empty)" : textPkt->mSourceName,
            textPkt->mMessage.empty() ? "(empty)" : textPkt->mMessage
        );

        // 打印翻译参数
        if (textPkt->mType == TextPacketType::Translate) {
            if (!textPkt->mParams.empty()) {
                ll::mod::NativeMod::current()->getLogger().info("  └─ 翻译参数 ({} 个):", textPkt->mParams.size());
                for (size_t i = 0; i < textPkt->mParams.size(); ++i) {
                    ll::mod::NativeMod::current()->getLogger().info("       [{}] {}", i, textPkt->mParams[i]);
                }
            }
        }

        // 打印额外数据
        if (!textPkt->mXuid.empty()) {
            ll::mod::NativeMod::current()->getLogger().info("  └─ XUID: {}", textPkt->mXuid);
        }
        if (!textPkt->mPlatformId.empty()) {
            ll::mod::NativeMod::current()->getLogger().info("  └─ PlatformId: {}", textPkt->mPlatformId);
        }
    });

    getSelf().getLogger().info("TextPacketMonitor 已启用 - 正在监控所有 TextPacket");
    return true;
}

bool TextPacketMonitor::disable() {
    getSelf().getLogger().info("TextPacketMonitor 已禁用");
    return true;
}

} // namespace text_packet_monitor

// 注册插件
LL_REGISTER_MOD(text_packet_monitor::TextPacketMonitor, text_packet_monitor::TextPacketMonitor::getInstance());