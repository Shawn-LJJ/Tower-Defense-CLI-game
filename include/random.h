#include <random>

namespace Random {
    inline std::mt19937_64& get_mt() {
        static std::mt19937_64 mt {
            std::random_device{}()
        };
        return mt;
    }

    // for getting probability of yes or no based on a given threshold. If threshold = 0.1, then 10% chance of returning true
    inline bool random_bool(double threshold) {
        static std::uniform_real_distribution<double> generator {0., 1.};
        return generator(get_mt()) < threshold;
    }

    // for getting probability of certain enemies to spawn based on difficulty variable n
    inline int poisson_dist(int n) {
        std::poisson_distribution<int> generator (n);
        return generator(get_mt());
    }
}