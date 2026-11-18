#pragma once
#include <algorithm>
#include <cctype>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

constexpr int TILE_SIZE = 48;
constexpr bool READ_RIGHT_TO_LEFT = false;   // false면 왼쪽 -> 오른쪽으로 읽음

struct Tile {
    int x = 0, y = 0;
    bool operator==(const Tile& o) const { return x == o.x && y == o.y; }
};

inline int toTile(int pixel) {
    return pixel >= 0 ? pixel / TILE_SIZE
                      : -((-pixel + TILE_SIZE - 1) / TILE_SIZE);
}
inline int toPixel(int tile) { return tile * TILE_SIZE; }

using Value = std::optional<int>;   // 비어 있으면 none

// 맵 문자: '#' 벽, '.' 바닥, 'P' 플레이어, 그 외 글자는 블럭
// legend: 블럭 글자 -> 표시할 문자열 (예: {'1', "10"})
class World {
public:
    explicit World(const std::vector<std::string>& map,
                   const std::map<char, std::string>& legend = {}) {
        const int h = (int)map.size();
        const int w = h ? (int)map[0].size() : 0;
        terrain_.assign(h, std::string(w, '.'));
        blocks_.assign(h, std::vector<std::string>(w));

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                char c = map[y][x];
                if (c == '#') terrain_[y][x] = '#';
                else if (c == 'P') player_ = {x, y};
                else if (c != '.') {
                    auto it = legend.find(c);
                    blocks_[y][x] = (it != legend.end()) ? it->second : std::string(1, c);
                }
            }
        }
        collectVariables();
        evaluate();
    }

    int width() const { return terrain_.empty() ? 0 : (int)terrain_[0].size(); }
    int height() const { return (int)terrain_.size(); }
    Tile player() const { return player_; }

    bool isWall(int x, int y) const {
        if (y < 0 || y >= height() || x < 0 || x >= width()) return true;  // 맵 밖 = 벽
        return terrain_[y][x] == '#';
    }
    const std::string& blockAt(int x, int y) const {
        static const std::string none;
        if (isWall(x, y)) return none;
        return blocks_[y][x];
    }
    bool hasBlock(int x, int y) const { return !blockAt(x, y).empty(); }

    // 화면 위쪽에 표시할 변수 목록 (읽는 순서대로 처음 등장한 순)
    const std::vector<std::pair<std::string, Value>>& variables() const { return vars_; }

    Value get(const std::string& name) const {
        for (const auto& v : vars_)
            if (v.first == name) return v.second;
        return std::nullopt;
    }

    bool tryMove(int dx, int dy) {
        int tx = player_.x + dx, ty = player_.y + dy;

        int ex = tx, ey = ty;
        while (hasBlock(ex, ey)) { ex += dx; ey += dy; }
        if (isWall(ex, ey)) return false;

        for (int x = ex, y = ey; x != tx || y != ty; x -= dx, y -= dy)
            blocks_[y][x] = std::move(blocks_[y - dy][x - dx]);
        blocks_[ty][tx].clear();

        player_ = {tx, ty};
        evaluate();   // 블럭 배치가 바뀌었으니 다시 읽기
        return true;
    }

private:
    static bool isNumber(const std::string& t) {
        return !t.empty() && t.size() <= 9 &&
               std::all_of(t.begin(), t.end(),
                           [](unsigned char c) { return std::isdigit(c); });
    }
    static bool isKeyword(const std::string& t) { return t == "if" || t == "while"; }
    static bool isIdentifier(const std::string& t) {
        if (t.empty() || isKeyword(t)) return false;
        if (!std::isalpha((unsigned char)t[0]) && t[0] != '_') return false;
        return std::all_of(t.begin(), t.end(), [](unsigned char c) {
            return std::isalnum(c) || c == '_';
        });
    }

    int xAt(int i) const { return READ_RIGHT_TO_LEFT ? width() - 1 - i : i; }

    Value* findVar(const std::string& name) {
        for (auto& v : vars_)
            if (v.first == name) return &v.second;
        return nullptr;
    }

    void collectVariables() {
        vars_.clear();
        for (int y = 0; y < height(); ++y)
            for (int i = 0; i < width(); ++i) {
                const std::string& t = blocks_[y][xAt(i)];
                if (isIdentifier(t) && !findVar(t)) vars_.push_back({t, std::nullopt});
            }
    }

    // 모든 변수를 none으로 초기화한 뒤, 위 -> 아래 / 설정한 방향으로 읽으며 실행
    void evaluate() {
        for (auto& v : vars_) v.second.reset();

        for (int y = 0; y < height(); ++y) {
            std::vector<std::string> run;   // 붙어 있는 블럭 덩어리 = 문장 하나
            for (int i = 0; i < width(); ++i) {
                int x = xAt(i);
                if (hasBlock(x, y)) {
                    run.push_back(blockAt(x, y));
                } else {
                    runStatement(run);
                    run.clear();
                }
            }
            runStatement(run);
        }
    }

    // 현재는 "변수 = 숫자"만 지원
    void runStatement(const std::vector<std::string>& r) {
        if (r.size() != 3 || r[1] != "=" || !isNumber(r[2])) return;
        if (Value* v = findVar(r[0])) *v = std::stoi(r[2]);
    }

    std::vector<std::string> terrain_;
    std::vector<std::vector<std::string>> blocks_;
    std::vector<std::pair<std::string, Value>> vars_;
    Tile player_;
};