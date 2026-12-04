// Inspired by https://cppreference.com/cpp/chrono#Duration
class Timer {
public:
    using elapsed_time_t = std::chrono::steady_clock::duration;
    elapsed_time_t since_started() const {return std::chrono::steady_clock::now()  - start;};
private:
    std::chrono::time_point<std::chrono::steady_clock> start{std::chrono::steady_clock::now()};
}; // Timer
Timer start_timer() {return Timer{};}
