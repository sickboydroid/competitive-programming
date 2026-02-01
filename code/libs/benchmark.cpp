
void benchmark(const string &name, const function<void()> &func, int runs = 100) {
  using namespace chrono;
  func();  // warm-up
  auto start = steady_clock::now();
  for (int i = 0; i < runs; i++)
    func();
  auto end = steady_clock::now();

  auto total_ns = duration_cast<nanoseconds>(end - start).count();
  double avg_ns = (double)total_ns / runs;

  auto print_time = [](double ns) {
    if (ns < 1'000)
      return to_string((long long)ns) + " ns";
    if (ns < 1'000'000)
      return to_string((long long)(ns / 1'000)) + " µs";
    if (ns < 1'000'000'000)
      return to_string((long long)(ns / 1'000'000)) + " ms";
    ostringstream oss;
    oss << fixed << setprecision(3) << ns / 1'000'000'000 << " s";
    return oss.str();
  };

  cout << name << " | avg: " << print_time(avg_ns) << " | total: " << print_time(total_ns) << " (" << runs
       << " runs)\n";
}

// Example functions
void function1() {
}
void function2() {
}

int main() {
  benchmark("func1", function1);
  benchmark("func2", function2);
}
