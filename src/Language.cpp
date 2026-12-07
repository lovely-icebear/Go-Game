#include "Language.h"
#include <iterator>

Language currentLanguage = Language::English;

namespace {
// Columns follow Language: English, simplified Chinese, Vietnamese.
const char* const translations[][3] = {
    {"", "", ""},
    {"GO GAME", "围棋", "CỜ VÂY"},
    {"GAME MODE", "对弈模式", "CHẾ ĐỘ CHƠI"},
    {"SELECT GAME MODE", "选择对弈模式", "CHỌN CHẾ ĐỘ CHƠI"},
    {"Human: Black", "玩家：黑方", "Người chơi: Đen"},
    {"Human: White", "玩家：白方", "Người chơi: Trắng"},
    {"EASY", "简单", "DỄ"},
    {"MEDIUM", "中等", "TRUNG BÌNH"},
    {"HARD", "困难", "KHÓ"},
    {"PvP", "双人对弈", "Người đấu người"},
    {"PvAI", "人机对弈", "Người đấu máy"},
    {"Load Game", "读取棋局", "Tải ván cờ"},
    {"Board Size: {n}", "棋盘大小：{n}", "Cỡ bàn: {n}"},
    {"Settings", "设置", "Cài đặt"},
    {"RULE", "规则", "LUẬT CHƠI"},
    {"FINISH", "完成", "HOÀN TẤT"},
    {"AI", "电脑", "Máy"},
    {"Human", "玩家", "Người"},
    {"Player A", "玩家 A", "Người chơi A"},
    {"Player B", "玩家 B", "Người chơi B"},
    {"P", "子", "Quân"},
    {"T", "地", "Đất"},
    {"K", "贴目", "Bù"},
    {"SCORE", "得分", "ĐIỂM"},
    {"Select dead groups", "选择死棋棋块", "Chọn nhóm quân chết"},
    {"Click again to unmark", "再次点击取消标记", "Nhấn lại để bỏ chọn"},
    {"Press FINISH to confirm", "点击完成以确认", "Nhấn HOÀN TẤT để xác nhận"},
    {"Occupied", "该位置已有棋子", "Vị trí đã có quân"},
    {"KO", "禁止立即回提", "Vi phạm luật Ko"},
    {"Out of Bound", "超出棋盘范围", "Ngoài bàn cờ"},
    {"Success", "落子成功", "Thành công"},
    {"Suicide", "禁止自杀着法", "Không được tự sát"},
    {"Black captures {n} stone!", "黑方提走 {n} 子！", "Đen bắt {n} quân!"},
    {"Black captures {n} stones!", "黑方提走 {n} 子！", "Đen bắt {n} quân!"},
    {"White captures {n} stone!", "白方提走 {n} 子！", "Trắng bắt {n} quân!"},
    {"White captures {n} stones!", "白方提走 {n} 子！", "Trắng bắt {n} quân!"},
    {"GAME OVER", "对局结束", "KẾT THÚC VÁN CỜ"},
    {"Winner: Black", "胜方：黑方", "Bên thắng: Đen"},
    {"Winner: White", "胜方：白方", "Bên thắng: Trắng"},
    {"Loser: Black", "负方：黑方", "Bên thua: Đen"},
    {"Loser: White", "负方：白方", "Bên thua: Trắng"},
    {"PLAY AGAIN", "再来一局", "CHƠI LẠI"},
    {"HOME", "主页", "TRANG CHỦ"},
    {"RESET GAME?", "重新开始？", "CHƠI LẠI?"},
    {"Start a new game and discard the current game?", "开始新棋局并放弃当前棋局？", "Bắt đầu ván mới và bỏ ván hiện tại?"},
    {"RESIGN?", "认输？", "ĐẦU HÀNG?"},
    {"Resign and end the current game?", "认输并结束当前棋局？", "Đầu hàng và kết thúc ván cờ hiện tại?"},
    {"CONFIRM", "确认", "XÁC NHẬN"},
    {"CANCEL", "取消", "HỦY"},
    {"SAVE GAME", "保存棋局", "LƯU VÁN CỜ"},
    {"LOAD GAME", "读取棋局", "TẢI VÁN CỜ"},
    {"Slot {n}", "存档 {n}", "Ô lưu {n}"},
    {" (Unavailable)", "（不可用）", " (Không khả dụng)"},
    {" (Empty)", "（空）", " (Trống)"},
    {"CLOSE", "关闭", "ĐÓNG"},
    {"Cannot load: missing or invalid save file.", "无法读取：存档文件缺失或无效。", "Không thể tải: tệp lưu bị thiếu hoặc không hợp lệ."},
    {"Cannot save. Check the folder and permissions.", "无法保存，请检查文件夹和权限。", "Không thể lưu. Hãy kiểm tra thư mục và quyền ghi."},
    {"Saved to Slot {n}.", "已保存到存档 {n}。", "Đã lưu vào ô {n}."},
    {"Cannot read the rules file.", "无法读取规则文件。", "Không thể đọc tệp luật chơi."},
    {"No rules available in the rules file.", "规则文件中没有内容。", "Tệp luật chơi không có nội dung."},
    {"Cannot open the rules file.", "无法打开规则文件。", "Không thể mở tệp luật chơi."},
    {"Language:", "语言：", "Ngôn ngữ:"},
    {"BG Volume:", "背景音乐音量：", "Nhạc nền:"},
    {"Sound Effects:", "音效：", "Hiệu ứng:"},
};
static_assert(std::size(translations) == static_cast<std::size_t>(TextId::Count));
} // namespace

std::string tr(TextId id, const std::string& number) {
    std::size_t column = 0;
    switch (currentLanguage) {
        case Language::Chinese: column = 1; break;
        case Language::Vietnamese: column = 2; break;
        default: break;
    }
    const auto row = static_cast<std::size_t>(id);
    if (row >= std::size(translations)) return "";
    std::string result = translations[row][column];
    const auto placeholder = result.find("{n}");
    if (placeholder != std::string::npos) result.replace(placeholder, 3, number);
    return result;
}

sf::String utf8(const std::string& value) {
    return sf::String::fromUtf8(value.begin(), value.end());
}

const char* ruleFilePath() {
    switch (currentLanguage) {
        case Language::Chinese: return "docs/Rule.zh-CN";
        case Language::Vietnamese: return "docs/Rule.vi-VN";
        default: return "docs/Rule";
    }
}
