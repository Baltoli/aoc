#include <utils/ctre.h>
#include <utils/grid.h>
#include <utils/utils.h>

#include <fmt/format.h>

#include <cassert>
#include <limits>
#include <queue>
#include <unordered_set>

using namespace ctre::literals;

constexpr std::size_t dimension = 71;

constexpr auto line_pattern = "(\\d+),(\\d+)"_ctre;
static_assert(line_pattern.match("62,34"));

struct tile {
  std::size_t  wall_from = std::numeric_limits<std::size_t>::max();
  std::int64_t cost      = std::numeric_limits<std::int64_t>::max();
};

constexpr tile clear = tile {};
constexpr tile wall  = tile {.wall_from = 0};

using base_grid = utils::grid<utils::fill_pad<wall>, tile>;

class memory_grid : public base_grid {
public:
  template <typename Range>
  memory_grid(Range&& r)
      : base_grid(clear, dimension, dimension)
  {
    for (auto [i, line] :
         std::forward<Range>(r) | std::ranges::views::enumerate) {
      auto [m, x, y] = line_pattern.match(line);
      assert(m);

      auto p = utils::point {
          utils::to_int<std::int64_t>(x),
          utils::to_int<std::int64_t>(y),
      };

      bytes_.push_back(p);
      at_unchecked(p).wall_from = i;
    }
  }

  std::int64_t shortest_path(std::size_t time)
  {
    reset_costs();

    auto visited = std::unordered_set<utils::point> {};
    auto queue   = std::queue<utils::point> {};

    queue.push(start_);
    at_unchecked(start_).cost = 0;

    while (!queue.empty()) {
      auto curr = queue.front();
      queue.pop();

      if (auto [_, ins] = visited.insert(curr); !ins) {
        continue;
      }

      if (curr == end_) {
        return at(end_).cost;
      }

      for (auto np : ortho_neighbours(curr)) {
        if (at(np).wall_from >= time && at(np).cost > at(curr).cost + 1) {
          at_unchecked(np).cost = at(curr).cost + 1;
          queue.push(np);
        }
      }
    }

    return -1;
  }

  utils::point part_2()
  {
    for (auto i = 1024u;; ++i) {
      if (shortest_path(i) == -1) {
        return bytes_.at(i - 1);
      }
    }
  }

private:
  void reset_costs()
  {
    for (auto p : coords()) {
      at_unchecked(p).cost = std::numeric_limits<std::int64_t>::max();
    }
  }

  utils::point start_ = {0, 0};
  utils::point end_   = {dimension - 1, dimension - 1};

  std::vector<utils::point> bytes_ = {};
};

int main()
{
  auto in = memory_grid(utils::lines());
  fmt::print("{}\n", in.shortest_path(1024));

  auto p2 = in.part_2();
  fmt::print("{},{}\n", p2.x, p2.y);
}
