#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <ratio>
#include <string>
#include <vector>

std::chrono::system_clock::time_point to_clock (const char* cstr) {
  if (!cstr) {
    std::cout << "No string to convert to time!\n";
    std::exit(1);
  }

  std::vector<int> split_time;
  const auto end {cstr + strlen(cstr)};

  for (auto it {cstr}; it != end; ) {
    if (!std::isdigit(*it)) {
      ++it;
      continue;
    }

    auto next_it {std::find_if(
      it,
      end,
      [](const auto& cur) {
        return !std::isdigit(cur); 
      }
    )};

    split_time.emplace_back(std::stoi(std::string(it, next_it)));
    it = next_it;
  }

  if (split_time.empty()) {
    std::cout << "Invalid time format!\n";
    std::exit(1);
  }

  auto now = std::chrono::system_clock::now();
  std::time_t tt = std::chrono::system_clock::to_time_t(now);
  std::tm* local = std::localtime(&tt);
  local->tm_hour = 0;
  local->tm_min = 0;
  local->tm_sec = 0;
  auto today = std::chrono::system_clock::from_time_t(std::mktime(local));

  return std::chrono::system_clock::time_point {
    today
    + std::chrono::hours {split_time[0]} 
    + std::chrono::minutes {split_time.size() > 1 ? split_time[1] : 0}
    + std::chrono::seconds {split_time.size() > 2 ? split_time[2] : 0}
  };
}

void tpdiff(
  const std::chrono::system_clock::time_point& t,
  const std::chrono::system_clock::time_point& u,
  const char* const unit_flag
) {
  if (strlen(unit_flag) < 2) {
    std::cout << "Invalid time unit flag!";
    std::exit(1);
  }

  const char unit {unit_flag[1]};
  const auto diff {t - u};

  switch (unit) {
    case 's': 
      std::cout << std::abs(std::chrono::duration<double>(diff).count());
      return;
    case 'm': 
      std::cout << std::abs(std::chrono::duration<double, std::ratio<60>>(diff).count()); 
      return;
    case 'h': 
      std::cout << std::abs(std::chrono::duration<double, std::ratio<3600>>(diff).count());
      return;
    default: {
      std::cout 
        << std::abs(std::chrono::duration_cast<std::chrono::hours>(diff).count())
        << "h "
        << std::abs(std::chrono::duration_cast<std::chrono::minutes>(diff).count()) % 60
        << "m "
        << std::abs(std::chrono::duration_cast<std::chrono::seconds>(diff).count()) % 60
        << "s";
    }
  }
}

void diff(const char** argv, const char* const unit_flag) {
  auto t {to_clock(argv[0])};
  auto u {to_clock(argv[1])};
  tpdiff(t, u, unit_flag);
}

void diff_to_now(const char** argv, const char* unit_flag) {
  auto now {std::chrono::system_clock::now()};
  auto other {to_clock(argv[0])};
  tpdiff(now, other, unit_flag);
}

int main(const int argc, const char** argv) {
  if (argc < 2) {
    std::cout << "Timediff needs arguments!\n";
    return 1;
  }

  const bool unit_specified {argv[1][0] == '-'};
  const char* const unit_flag {unit_specified ? argv[1] : "-x"};
  const int max_argc {3 + unit_specified};

  if (argc > max_argc) {
    std::cout << "Too many arguments passed!\n";
    return 1;
  }

  (argc == max_argc ? diff : diff_to_now)(argv + unit_specified + 1, unit_flag);
  std::cout << '\n';

  return 0;
}
