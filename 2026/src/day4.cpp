#include <utils/utils.h>

#include <fmt/format.h>

constexpr bool check_consistency(std::string_view const in, size_t const n) {
  assert(n < in.size());

  for(auto start = 0UL; start < n; ++start) {
    auto constraint = in[start];
    for(auto next = start + n; next < in.size(); next += n) {
      auto const next_inst = in[next];

      if (next_inst == '?') {
      } else if (constraint == '?') {
        constraint = next_inst;
      } else if (constraint != next_inst) {
        return false;
      }
    }
  }

  return true;
}

constexpr size_t smallest_n(std::string_view const in) {
  for(auto i = 1UL; i < in.size(); ++i) {
    if(check_consistency(in, i)) {
      return i;
    }
  }

  return in.size();
}

size_t part_1(std::vector<std::string> const& lines) {
  return utils::sum(lines, [](auto const& in) {
    return smallest_n(in);
  });
}

std::string concatenated(std::vector<std::string> const& lines) {
  auto ret = std::string{};
  for(auto s : lines) {
    ret += s;
  }
  return ret;
}

int main() {
  auto in = utils::get_lines();
  fmt::println("{}", part_1(in));
  fmt::println("{}", smallest_n(concatenated(in)));
}
