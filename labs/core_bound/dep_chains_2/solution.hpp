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
  RNG r0(seed), r1(seed ^ 0x9E3779B9u), r2(seed ^ 0x85EBCA6Bu), r3(seed ^ 0xC2B2AE35u);
  RNG r4(seed ^ 0x9E3771B9u), r5(seed ^ 0x9E4771B9u), r6(seed ^ 0x9E4771B2u), r7(seed ^ 0x9E4771A9u);
  for (int i = 0; i < STEPS; i++) {
    int particle_count = particles.size(), j = 0;
    int mod_size = particle_count;
    while (mod_size % 8) {
      mod_size--;
    }
    for (j = 0; j < mod_size; j += 8) {
      uint32_t angle0 = r0.gen();
      uint32_t angle1 = r1.gen();
      uint32_t angle2 = r2.gen();
      uint32_t angle3 = r3.gen();
      uint32_t angle4 = r4.gen();
      uint32_t angle5 = r5.gen();
      uint32_t angle6 = r6.gen();
      uint32_t angle7 = r7.gen();
      float angle_rad0 = angle0 * DEGREE_TO_RADIAN;
      float angle_rad1 = angle1 * DEGREE_TO_RADIAN;
      float angle_rad2 = angle2 * DEGREE_TO_RADIAN;
      float angle_rad3 = angle3 * DEGREE_TO_RADIAN;
      float angle_rad4 = angle4 * DEGREE_TO_RADIAN;
      float angle_rad5 = angle5 * DEGREE_TO_RADIAN;
      float angle_rad6 = angle6 * DEGREE_TO_RADIAN;
      float angle_rad7 = angle7 * DEGREE_TO_RADIAN;
      particles[j].x += cosine(angle_rad0) * particles[j].velocity;
      particles[j].y += sine(angle_rad0) * particles[j].velocity;
      particles[j + 1].x += cosine(angle_rad1) * particles[j + 1].velocity;
      particles[j + 1].y += sine(angle_rad1) * particles[j + 1].velocity;
      particles[j + 2].x += cosine(angle_rad2) * particles[j + 2].velocity;
      particles[j + 2].y += sine(angle_rad2) * particles[j + 2].velocity;
      particles[j + 3].x += cosine(angle_rad3) * particles[j + 3].velocity;
      particles[j + 3].y += sine(angle_rad3) * particles[j + 3].velocity;
      particles[j + 4].x += cosine(angle_rad4) * particles[j + 4].velocity;
      particles[j + 4].y += sine(angle_rad4) * particles[j + 4].velocity;
      particles[j + 5].x += cosine(angle_rad5) * particles[j + 5].velocity;
      particles[j + 5].y += sine(angle_rad5) * particles[j + 5].velocity;
      particles[j + 6].x += cosine(angle_rad6) * particles[j + 6].velocity;
      particles[j + 6].y += sine(angle_rad6) * particles[j + 6].velocity;
      particles[j + 7].x += cosine(angle_rad7) * particles[j + 7].velocity;
      particles[j + 7].y += sine(angle_rad7) * particles[j + 7].velocity;
    }
    while (j < particle_count) {
      uint32_t angle0 = r0.gen();
      float angle_rad0 = angle0 * DEGREE_TO_RADIAN;
      particles[j].x += cosine(angle_rad0) * particles[j].velocity;
      particles[j].y += sine(angle_rad0) * particles[j].velocity;
      j++;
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