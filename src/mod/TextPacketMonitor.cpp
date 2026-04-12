#include "mod/TextPacketMonitor.h"

#include "ll/api/mod/RegisterHelper.h"
#include "ll/api/memory/Hook.h"

#include "mc/network/LoopbackPacketSender.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/packet/TextPacket.h"
#include "mc/network/MinecraftPacketIds.h"

namespace text_packet_monitor {

// 全局 Logger 指针
static ll::io::Logger* g_logger = nullptr;

// 使用普通成员函数 Hook（不用 $ 前缀）
LL_AUTO_TYPE_INSTANCE_HOOK(
    PacketSendHook,
    ll::memory::HookPriority::Normal,
    LoopbackPacketSender,
    &LoopbackPacketSender::send,        // 注意：没有 $ 前缀
    void,
    NetworkIdentifier const& netId,
    Packet const&           packet
) {
    // 检查是否为 TextPacket
    if (packet.getId() == MinecraftPacketIds::Text) {
        auto* textPkt = static_cast<TextPacket const*>(&packet);
        
        if (g_logger) {
            g_logger->info("[TextPacket] Type: {} | Message: '{}' | Source: '{}'",
                static_cast<int>(textPkt->mType),
                textPkt->mMessage,
                textPkt->mSourceName
            );
            
            // 拦截加入消息（测试用，先注释掉）
            // if (textPkt->mType == TextPacketType::Translate && 
            //     textPkt->mMessage == "multiplayer.player.joined") {
            //     return; // 不调用 origin，即拦截
            // }
        }
    }
    
    origin(netId, packet);
}

TextPacketMonitor& TextPacketMonitor::getInstance() {
    static TextPacketMonitor instance;
    return instance;
}

bool TextPacketMonitor::load() {
    g_logger = &getSelf().getLogger();
    getSelf().getLogger().info("TextPacketMonitor 加载中...");
    return true;
}

bool TextPacketMonitor::enable() {
    getSelf().getLogger().info("TextPacketMonitor 已启用 - 正在监控所有 TextPacket");
    return true;
}

bool TextPacketMonitor::disable() {
    getSelf().getLogger().info("TextPacketMonitor 已禁用");
    return true;
}

} // namespace text_packet_monitor

LL_REGISTER_MOD(text_packet_monitor::TextPacketMonitor, text_packet_monitor::TextPacketMonitor::getInstance());