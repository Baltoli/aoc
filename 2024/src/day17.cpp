#include <utils/ctre.h>
#include <utils/utils.h>

#include <fmt/format.h>
#include <fmt/ranges.h>

#include <queue>
#include <unordered_set>

using namespace ctre::literals;

constexpr auto reg_pattern = "Register [ABC]: (\\d+)"_ctre;
static_assert(reg_pattern.match("Register A: 87234"));
static_assert(reg_pattern.match("Register B: 0"));

constexpr auto prog_pattern = "Program: ([0-7,]*)"_ctre;
static_assert(prog_pattern.match("Program: 3,2,1,4,5,6"));

/*
bst 4 :: B = A % 8
bxl 5 :: B = B ^ 5
cdv 5 :: C = A >> B
bxc   :: B = B ^ C
bxl 6 :: B = B ^ 6
adv 3 :: A = A / 8
out 5 :: O ~ B % 8
jnz 0 :: ?   A == 0
*/

enum opcode : std::uint8_t {
  adv = 0,
  bxl = 1,
  bst = 2,
  jnz = 3,
  bxc = 4,
  out = 5,
  bdv = 6,
  cdv = 7,
};

enum reg : std::uint8_t {
  A = 0,
  B = 1,
  C = 2,
};

class machine {
public:
  using inst_t = std::underlying_type_t<opcode>;

  template <std::ranges::range Range>
  machine(Range&& r)
      : pc_ {0}
  {
    auto current_reg = 0;

    for (auto&& line : std::forward<Range>(r)) {
      if (auto [m, val] = reg_pattern.match(line); m) {
        regs_[current_reg++] = utils::to_int<std::int64_t>(val);
      }

      if (auto [m, prog] = prog_pattern.match(line); m) {
        program_ = utils::map(
            utils::split(prog.to_string(), ","),
            [](auto const& str) { return utils::to_int<inst_t>(str); });
      }
    }

    initial_regs_ = regs_;
  }

  std::int64_t combo_op(inst_t op) const
  {
    assert(op <= 6);

    if (op < 4) {
      return op;
    }

    return regs_[op - 4];
  }

  void div(reg result, inst_t data)
  {
    auto num      = regs_[A];
    auto den      = std::pow(2, combo_op(data));
    regs_[result] = num / den;
  }

  void dispatch(inst_t op, inst_t data)
  {
    auto jumped = false;

    switch (op) {
    case adv: div(A, data); break;
    case bxl: regs_[B] = regs_[B] ^ data; break;
    case bst: regs_[B] = combo_op(data) % 8; break;
    case jnz:
      if (regs_[A] != 0) {
        pc_    = data;
        jumped = true;
      }
      break;
    case bxc: regs_[B] = regs_[B] ^ regs_[C]; break;
    case out: output_.push_back(combo_op(data) % 8); break;
    case bdv: div(B, data); break;
    case cdv: div(C, data); break;
    default: std::unreachable();
    }

    if (!jumped) {
      pc_ += 2;
    }
  }

  void run(std::int64_t a)
  {
    output_.clear();
    regs_    = initial_regs_;
    regs_[A] = a;
    pc_      = 0;

    while ((pc_ + 1) < program_.size()) {
      dispatch(program_[pc_], program_[pc_ + 1]);
    }
  }

  void run() { run(initial_regs_[A]); }

  std::string get_output() const
  {
    return fmt::format("{}", fmt::join(output_, ","));
  }

  std::int64_t lowest_quine()
  {
    auto queue   = std::queue<std::int64_t> {};
    auto visited = std::unordered_set<std::int64_t> {};
    queue.push(0);

    auto best = std::numeric_limits<std::int64_t>::max();

    while (!queue.empty()) {
      auto next = queue.front();
      queue.pop();

      if (auto [_, ins] = visited.insert(next); !ins) {
        continue;
      }

      run(next);

      if (output_ == program_) {
        best = std::min(next, best);
        fmt::print("{}\n", best);
      } else {
        if (has_suffix_match()) {
          queue.push(next * 8);
        } else if (next % 8 == 0) {
          for (auto i = 1; i <= 8; ++i) {
            queue.push(next + i);
          }
        }
      }
    }

    return best;
  }

private:
  bool has_suffix_match() const
  {
    return std::equal(output_.rbegin(), output_.rend(), program_.rbegin());
  }

  std::array<std::int64_t, 3> regs_;
  std::array<std::int64_t, 3> initial_regs_;
  std::vector<inst_t>         program_;
  std::size_t                 pc_;
  std::vector<std::uint8_t>   output_;
};

int main()
{
  /*
  Insight: output value at each loop is uniquely determined by A%8, and the
  number of output values is given by A/8.

  We can therefore break the problem down to some substructure. For each A_0
  that produces a quine that's a suffix of the entire program, we can use
  A_0*8+k for 0<=k<8 as a seed to produce an extended quine.
  */
  auto in = machine(utils::lines());
  in.run();
  fmt::print("{}\n", in.get_output());
  fmt::print("{}\n", in.lowest_quine());
}
