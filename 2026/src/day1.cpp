#include <utils/utils.h>

#include <fmt/format.h>

#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

int main()
{
  auto counts = std::unordered_map<long, size_t> {};

  utils::for_each_line([&counts](auto const& line) {
    auto const val = utils::stol(line);
    counts.try_emplace(val, 0);
    counts[val]++;
  });

  auto pairs = std::vector<std::pair<long, std::size_t>> {};
  for (auto const& [v, c] : counts) {
    pairs.emplace_back(v, c);
  }

  std::ranges::sort(
      pairs, [](auto const& a, auto const& b) { return a.second > b.second; });

  assert(pairs.size() >= 3);
  fmt::println("{}", pairs[0].first * pairs[1].first * pairs[2].first);

  auto const last = pairs.size() - 1;
  fmt::println(
      "{}", pairs[last].first * pairs[last - 1].first * pairs[last - 2].first);
}
