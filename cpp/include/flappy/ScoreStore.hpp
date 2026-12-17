#pragma once

#include <filesystem>

namespace flappy {
class ScoreStore {
public:
    // 指定最高分文件；父目录在首次保存时创建。
    explicit ScoreStore(std::filesystem::path path);
    // 读取非负整数，文件缺失或内容非法时返回 0。
    int load() const;
    // 先写临时文件再替换存档；失败返回 false，不抛出文件系统异常。
    bool save(int score) const;

private:
    std::filesystem::path path_;
};
}
