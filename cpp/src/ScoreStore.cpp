#include "flappy/ScoreStore.hpp"
#include <fstream>
#include <utility>

namespace flappy {
ScoreStore::ScoreStore(std::filesystem::path path) : path_(std::move(path)) {}

int ScoreStore::load() const {
    std::ifstream input(path_);
    int score = 0;
    if (!(input >> score) || score < 0) return 0;
    input >> std::ws;
    return input.eof() ? score : 0;
}

bool ScoreStore::save(int score) const {
    if (score < 0) return false;
    std::error_code error;
    if (!path_.parent_path().empty()) {
        std::filesystem::create_directories(path_.parent_path(), error);
        if (error) return false;
    }
    auto temporary = path_;
    temporary += ".tmp";
    {
        std::ofstream output(temporary, std::ios::trunc);
        output << score << '\n';
        output.close();
        if (!output) return false;
    }
    std::filesystem::rename(temporary, path_, error);
    if (error) {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
    }
    return !error;
}
}
