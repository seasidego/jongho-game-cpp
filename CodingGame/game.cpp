#pragma once
#include <map>
#include <string>
#include <utility>
#include <vector>

constexpr int TILE_SIZE = 48;

struct Tile {
    int x = 0, y = 0;
    bool operator==(const Tile& o) const { return x == o.x && y == o.y; }
};

inline int toTile(int pixel) {
    return pixel >= 0 ? pixel / TILE_SIZE
                      : -((-pixel + TILE_SIZE - 1) / TILE_SIZE);
}
inline int toPixel(int tile) { return tile * TILE_SIZE; }

// 맵 문자: '#' 벽, '.' 바닥, 'P' 플레이어, 그 외 글자는 블럭
// legend: 블럭 글자 -> 표시할 문자열 (예: {'i', "if"})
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
    }

    int width() const { return terrain_.empty() ? 0 : (int)terrain_[0].size(); }
    int height() const { return (int)terrain_.size(); }
    Tile player() const { return player_; }

    bool isWall(int x, int y) const {
        if (y < 0 || y >= height() || x < 0 || x >= width()) return true;  // 맵 밖 = 벽
        return terrain_[y][x] == '#';
    }
    // 블럭이 없으면 빈 문자열
    const std::string& blockAt(int x, int y) const {
        static const std::string none;
        if (isWall(x, y)) return none;
        return blocks_[y][x];
    }
    
    bool hasBlock(int x, int y) const { return !blockAt(x, y).empty(); }

    bool tryMove(int dx, int dy) {
        int tx = player_.x + dx, ty = player_.y + dy;

        // 연속된 블럭의 끝 칸 찾기
        int ex = tx, ey = ty;
        while (hasBlock(ex, ey)) { ex += dx; ey += dy; }

        if (isWall(ex, ey)) return false;

        // 끝에서부터 한 칸씩 당겨 오며 블럭을 이동
        for (int x = ex, y = ey; x != tx || y != ty; x -= dx, y -= dy)
            blocks_[y][x] = std::move(blocks_[y - dy][x - dx]);
        blocks_[ty][tx].clear();

        player_ = {tx, ty};
        return true;
    }

private:
    std::vector<std::string> terrain_;               // '#' 또는 '.'
    std::vector<std::vector<std::string>> blocks_;   // 빈 문자열 = 블럭 없음
    Tile player_;
};