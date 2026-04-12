#include "mod/TextPacketMonitor.h"

#include "ll/api/mod/RegisterHelper.h"
#include "ll/api/memory/Hook.h"

#include "mc/network/LoopbackPacketSender.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/packet/TextPacket.h"
#include "mc/network/MinecraftPacketIds.h"

namespace text_packet_monitor {

// 全局 Logger 指针，用于在静态 Hook 函数中记录日志
static ll::io::Logger* g_logger = nullptr;

// 使用自动注册的 Hook 宏
LL_AUTO_TYPE_INSTANCE_HOOK(
    PacketSendHook,                     // 任意 Hook 名称
    ll::memory::HookPriority::Normal,   // 优先级
    LoopbackPacketSender,               // 目标类
    LoopbackPacketSender::$send,        // 目标虚函数（注意 $ 前缀）
    void,                               // 返回值类型
    NetworkIdentifier const& netId,     // 参数1
    Packet const&           packet      // 参数2
) {
    // 检查是否为 TextPacket
    if (packet.getId() == MinecraftPacketIds::Text) {
        auto* textPkt = static_cast<TextPacket const*>(&packet);
        
        // 使用全局 logger 打印信息
        if (g_logger) {
            g_logger->info("[TextPacket] Type: {} | Message: '{}' | Source: '{}'",
                static_cast<int>(textPkt->mType),
                textPkt->mMessage,
                textPkt->mSourceName
            );
            
            // 如果要拦截特定消息，在这里判断并 return
            // if (textPkt->mType == TextPacketType::Translate && 
            //     textPkt->mMessage == "multiplayer.player.joined") {
            //     return; // 拦截
            // }
        }
    }
    
    // 对于未拦截的包，调用原始函数
    origin(netId, packet);
}

// 模组类实现
TextPacketMonitor& TextPacketMonitor::getInstance() {
    static TextPacketMonitor instance;
    return instance;
}

bool TextPacketMonitor::load() {
    g_logger = &getSelf().getLogger(); // 初始化全局 logger
    return true;
}

bool TextPacketMonitor::enable() {
    // Hook 会自动激活，因为使用了 LL_AUTO_TYPE_INSTANCE_HOOK
    getSelf().getLogger().info("TextPacketMonitor 已启用");
    return true;
}

bool TextPacketMonitor::disable() {
    // Hook 会自动清理
    getSelf().getLogger().info("TextPacketMonitor 已禁用");
    return true;
}

} // namespace text_packet_monitor

// 注册模组
LL_REGISTER_MOD(text_packet_monitor::TextPacketMonitor, text_packet_monitor::TextPacketMonitor::getInstance());