#include <utils/utils.h>

#include <fmt/format.h>

#include <utils/ctre.h>

using namespace ctre::literals;

int main()
{
  long position = 50;
  long count    = 0;
  long clicks   = 0;

  utils::for_each_line([&](auto const& line) {
    auto const [_, dir, rotation] = ctre::match<R"((R|L)(\d+))">(line);
    auto const full_rot           = utils::svtol(rotation);
    auto const mod                = (dir == "R") ? 1 : -1;

    auto const turns = (full_rot - (full_rot % 100)) / 100;
    clicks += turns;

    auto const extra  = full_rot % 100;
    auto const passed = position == 0 ? 0 : 1;
    position += extra * mod;

    if (position < 0) {
      position += 100;
      clicks += passed;
    }

    if (position == 100) {
      position -= 100;
    }

    if (position > 100) {
      position -= 100;
      clicks += passed;
    }

    if (position == 0) {
      count++;
      clicks++;
    }

    fmt::print(
        "Position: {}, Count: {}, Clicks: {}, Line: {}\n", position, count,
        clicks, line);
  });

  fmt::print("{}\n", count);
  fmt::print("{}\n", clicks);
}
