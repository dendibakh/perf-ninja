#include <vector>
#include <iostream>
#include <cstdint>
#include <array>
#include <vector>
#include <random>

// The number of motion simulation steps.
constexpr uint32_t STEPS = 10000;
// The number of paticles to simulate.
constexpr uint32_t PARTICLES = 1000;

struct Particle {
  float x;
  float y;
  float velocity;
};

// Initialize the particles with random coordinates and velocities.
std::vector<Particle> initParticles();

// Medium-quality random number generator.
// https://www.javamex.com/tutorials/random_numbers/xorshift.shtml
struct XorShift32 {
  uint32_t val;
  XorShift32 (uint32_t seed) : val(seed) {}
public:
  uint32_t gen() {
    val ^= (val << 13);
    val ^= (val >> 17);
    val ^= (val << 5);
    return val;
  }
};

constexpr double PI_D = 3.141592653589793238463;
constexpr float PI_F = 3.14159265358979f;

// Approximate sine and cosine functions
// https://stackoverflow.com/questions/18662261/fastest-implementation-of-sine-cosine-and-square-root-in-c-doesnt-need-to-b
static float sine(float x) {
    const float B = 4 / PI_F;
    const float C = -4/( PI_F * PI_F);
    return B * x + C * x * std::abs(x);
}
static float cosine(float x) {
    return sine(x + (PI_F / 2));
}

// A constant to convert from degrees to radians.
// It maps the random number from [0;UINT32_MAX) to [0;2*pi).
// We do calculations in double precision then convert to float.
constexpr float DEGREE_TO_RADIAN = (2 * PI_D) / UINT32_MAX;

// Simulate the motion of the particles.
// For every particle, we generate a random angle and move the particle
// in the corresponding direction.
template <class RNG>
void randomParticleMotion(std::vector<Particle> &particles, uint32_t seed) {
  const int THEARDCOUNTS = 7;
  std::vector<RNG> generator;
  // RNG rng1(seed), rng2(seed ^ 0x9E3779B9u);
  std::mt19937 seed_generator(12345678);
  for (int i = 0; i < THEARDCOUNTS; i++) {
    generator.push_back(RNG(seed ^ seed_generator()));
  }
  for (int i = 0; i < STEPS; i++) {
    int particle_count = particles.size();
    for (int j = 0; j < particle_count; j += THEARDCOUNTS) {
      for (int k = 0; k < THEARDCOUNTS && k + j < particle_count; k++) {
        int index = j + k;
        uint32_t angle = generator[k].gen();
        float angle_rad = angle * DEGREE_TO_RADIAN;
        particles[index].x += cosine(angle_rad) * particles[index].velocity;
        particles[index].y += sine(angle_rad) * particles[index].velocity;
      }
    }
  }
}

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           16.5 ms         18.2 ms          155

count = 3
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           11.5 ms         12.5 ms          224

count = 5
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           9.14 ms         9.90 ms          284

count = 10
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           12.6 ms         13.6 ms          204

count = 7
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           8.92 ms         9.70 ms          288
*/