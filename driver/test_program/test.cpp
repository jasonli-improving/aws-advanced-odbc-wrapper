// Mirrors CustomEndpointMonitor::IncreaseDelay / DecreaseDelay
// (driver/plugin/custom_endpoint/custom_endpoint_monitor.cpp:155-170).
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unistd.h>

using ms = std::chrono::milliseconds;

struct Sim {
    ms refresh{1000}, min{1000}, max{300000};
    int rate;
    void Increase() {
        const ms updated = refresh * rate;
        if (updated < max) refresh = updated;
    }
    void Decrease() {
        const ms updated = refresh / rate;
        if (updated > min) refresh = updated > max ? max : updated;
    }
};

int main(int argc, char** argv) {
    volatile int rate = argc > 1 ? std::atoi(argv[1]) : 0;  // volatile: stop the compiler folding the division
    const std::string mode = argc > 2 ? argv[2] : "decrease";
    Sim s;
    s.rate = rate;
    std::printf("rate=%d mode=%s start=%lldms\n", s.rate, mode.c_str(), (long long)s.refresh.count());
    std::fflush(stdout);
    if (mode == "increase") {
        for (int i = 0; i < 3; i++) {
            s.Increase();
            std::printf("  after IncreaseDelay #%d: %lldms\n", i + 1, (long long)s.refresh.count());
        }
    } else {
        s.Decrease();
        std::printf("  after DecreaseDelay: %lldms\n", (long long)s.refresh.count());
    }
    std::printf("survived\n");
    return 0;
}
