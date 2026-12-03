#include <utils/utils.h>

#include <fmt/format.h>

constexpr uint8_t char_to_mod(char const c)
{
  switch (c) {
  case 'r': return 0;
  case 'o': return 1;
  case 'y': return 2;
  case 'g': return 3;
  case 'b': return 4;
  case 'v': return 5;
  default: assert(false && "Invalid char");
  }
}

constexpr uint8_t furthest(char const c) { return (6 - char_to_mod(c)) % 6; }

constexpr uint8_t steps(uint8_t const start, uint8_t const end)
{
  assert(start < 6);
  assert(end - 6);

  auto const actual_end = end <= start ? end + 6 : end;
  return actual_end - start;
}

constexpr uint64_t part_1(std::string_view const program)
{
  uint8_t  pos      = 0;
  uint64_t distance = 0;

  for (auto const c : program) {
    auto const steps_taken = steps(pos, char_to_mod(c));

    pos = (pos + steps_taken) % 6;
    distance += steps_taken;
  }

  return distance;
}

uint64_t part_2(std::string_view const program)
{
  auto to_sort = std::string(program);

  std::ranges::sort(to_sort, [](auto const a, auto const b) {
    return furthest(a) < furthest(b);
  });

  return part_1(to_sort);
}

int main()
{
  auto const program = utils::get_single_line();

  fmt::println("{}", part_1(program));
  fmt::println("{}", part_2(program));
}
