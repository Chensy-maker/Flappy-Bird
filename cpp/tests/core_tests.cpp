#include "flappy/Game.hpp"
#include "flappy/Physics.hpp"
#include "flappy/ScoreStore.hpp"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
// 与 Release 构建无关的断言，失败时保留检查名称。
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

// 验证碰撞边界、跳跃参数、管道清理与单次计分。
void testPhysics() {
    using namespace flappy;
    Bird bird;
    physics::jump(bird);
    physics::fall(bird);
    check(bird.velocity == -8.5f && bird.y == 291.5f, "jump integration");
    for (int i = 0; i < 100; ++i) physics::fall(bird);
    check(bird.velocity == config::maxFallSpeed, "terminal velocity");
    check(!physics::overlaps({0, 0, 10, 10}, {10, 0, 5, 5}), "touching edges");
    check(physics::overlaps({0, 0, 10, 10}, {9, 9, 5, 5}), "overlapping rectangles");
    check(physics::contains(pauseButton, 10, 10), "button left edge");
    check(!physics::contains(pauseButton, 50, 10), "button right edge");
    bird.y = 0;
    check(physics::collided(bird, {}), "ceiling collision");
    bird.y = config::groundY - config::birdHeight;
    check(physics::collided(bird, {}), "ground collision");
    bird.y = 250;
    check(!physics::collided(bird, {{150, 250}}), "pipe gap");
    check(physics::collided(bird, {{150, 175}}), "lower pipe collision");
    check(physics::collided(bird, {{150, 330}}), "upper pipe collision");
    std::vector<Pipe> pipes{{140, 250}, {-105, 250}};
    physics::movePipes(pipes);
    check(pipes.size() == 1 && pipes[0].x == 138, "offscreen cleanup");
    check(physics::collectPoints(pipes) == 1, "first score");
    check(physics::collectPoints(pipes) == 0, "no duplicate score");
}

// 验证倒计时、输入操作、暂停冻结、重开和固定种子布局。
void testGame() {
    using namespace flappy;
    Game game(7, true, 42);
    game.handle({ActionType::PreviousColor});
    check(game.state().birdColor == 2, "previous color wrap");
    game.handle({ActionType::NextColor});
    check(game.state().birdColor == 0, "next color wrap");
    game.handle({ActionType::Pause});
    check(game.state().scene == Scene::Start, "space does not start game");
    game.handle({ActionType::Click});
    for (int i = 0; i < 179; ++i) game.update();
    check(game.state().scene == Scene::Ready && game.state().countdown == 1, "countdown before deadline");
    game.update();
    check(game.state().scene == Scene::Playing && game.state().countdown == 0, "three second countdown");
    game.handle({ActionType::Pause});
    const auto frozen = game.state();
    for (int i = 0; i < 100; ++i) game.update();
    check(game.state().paused && game.state().bird.y == frozen.bird.y &&
          game.state().bird.frame == frozen.bird.frame && game.state().pipes.empty(), "pause freezes simulation");
    check(game.state().backgroundOffset < frozen.backgroundOffset, "paused background scroll");
    game.handle({ActionType::Click, 100, 100});
    check(game.state().paused, "click outside resume stays paused");
    game.handle({ActionType::Click, 400, 300});
    check(!game.state().paused, "resume click");
    game.handle({ActionType::Click, 300, 300});
    game.update();
    check(game.state().bird.velocity == config::jumpVelocity, "mouse jumps");
    game.update();
    check(game.state().bird.velocity == config::jumpVelocity + config::gravity, "jump consumed once");
    game.handle({ActionType::Click, 10, 10});
    check(game.state().paused, "pause button");
    game.handle({ActionType::Pause});
    for (int i = 0; i < 200 && game.state().scene != Scene::Over; ++i) game.update();
    check(game.state().scene == Scene::Over, "fall ends round");
    game.handle({ActionType::Click});
    check(game.state().scene == Scene::Start && game.state().score == 0 &&
          game.state().pipes.empty() && game.state().highscore == 7 && game.state().night, "round reset");

    Game first(0, false, 123), second(0, false, 123);
    for (Game* current : {&first, &second}) {
        current->handle({ActionType::Click});
        current->handle({ActionType::Click});
        for (int tick = 0; tick < config::pipeInterval; ++tick) {
            if (current->state().bird.y > 280 && current->state().bird.velocity > 0)
                current->handle({ActionType::Click, 300, 300});
            current->update();
        }
        check(current->state().scene == Scene::Playing && current->state().pipes.size() == 1, "pipe spawn interval");
        const auto& pipe = current->state().pipes.front();
        check(pipe.x == 798 && pipe.gapCenter >= 175 && pipe.gapCenter <= 313, "pipe position and gap range");
    }
    check(first.state().pipes[0].gapCenter == second.state().pipes[0].gapCenter, "deterministic random seed");

    // 用小鸟当前位置控制点击，实际飞过管道后验证结算和下一局最高分。
    Game flight(0, false, 123);
    flight.handle({ActionType::Click});
    flight.handle({ActionType::Click});
    for (int tick = 0; tick < 1800 && flight.state().scene == Scene::Playing; ++tick) {
        float target = 270;
        for (const auto& pipe : flight.state().pipes) {
            if (pipe.x + config::pipeWidth > config::birdX) {
                target = static_cast<float>(pipe.gapCenter + 10);
                break;
            }
        }
        if (flight.state().bird.y >= target && flight.state().bird.velocity >= 0)
            flight.handle({ActionType::Click, 300, 300});
        flight.update();
    }
    check(flight.state().score > 0, "complete flight scores points");
    for (int tick = 0; tick < 200 && flight.state().scene == Scene::Playing; ++tick) flight.update();
    check(flight.state().scene == Scene::Over && flight.state().highscore == flight.state().score,
          "new highscore on collision");
    const int best = flight.state().highscore;
    flight.handle({ActionType::Click});
    check(flight.state().score == 0 && flight.state().highscore == best, "highscore survives restart");
}

// 验证有效存档、重复替换、损坏内容及写入失败，不接触玩家存档。
void testScores(const std::filesystem::path& root) {
    using flappy::ScoreStore;
    const auto file = root / "nested" / "highscore.txt";
    ScoreStore store(file);
    check(store.load() == 0, "missing save");
    check(store.save(12) && store.load() == 12, "save and reload");
    check(store.save(24) && store.load() == 24, "replace existing save");
    for (const auto* invalid : {"oops", "-1", "999999999999999999999999", "12 junk", ""}) {
        std::ofstream(file) << invalid;
        check(store.load() == 0, "invalid save contents");
    }
    check(!store.save(-3), "reject negative score");
    std::ofstream(root / "file") << "not a directory";
    check(!ScoreStore(root / "file" / "score").save(2), "unwritable parent");
}
}

// 在独立临时目录中运行核心测试，并清理本次测试生成的文件。
int main() {
    const auto root = std::filesystem::temp_directory_path() /
        ("flappy-tests-" + std::to_string(std::random_device{}()));
    try {
        testPhysics();
        testGame();
        std::filesystem::create_directories(root);
        testScores(root);
        std::filesystem::remove_all(root);
        std::cout << "Core tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::error_code ignored;
        std::filesystem::remove_all(root, ignored);
        std::cerr << error.what() << '\n';
        return 1;
    }
}
