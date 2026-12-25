#include <vector>
#include <iostream>
#include <cstdint>
#include <array>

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
  RNG rng(seed); 
  seed ^= (seed << 13);
  seed ^= (seed >> 17);
  seed ^= (seed << 5); 
  RNG rng2(seed);
  seed ^= (seed << 13);
  seed ^= (seed >> 17);
  seed ^= (seed << 5); 
  RNG rng3(seed);
  seed ^= (seed << 13);
  seed ^= (seed >> 17);
  seed ^= (seed << 5); 
  RNG rng4(seed);
  
  auto sz = particles.size();
 
  for (int i = 0; i < STEPS; i++) {
    int ind = 0;
    for (;ind < sz;ind += 4) {
      uint32_t angle = rng.gen();
      float angle_rad = angle * DEGREE_TO_RADIAN;
      particles[ind].x += cosine(angle_rad) * particles[ind].velocity;
      particles[ind].y += sine(angle_rad) * particles[ind].velocity;

      if (ind+1 == sz) break;
      uint32_t angle2 = rng2.gen();
      float angle_rad2 = angle2 * DEGREE_TO_RADIAN;
      particles[ind+1].x += cosine(angle_rad2) * particles[ind+1].velocity;
      particles[ind+1].y += sine(angle_rad2) * particles[ind+1].velocity;

      if (ind+2 == sz) break;
      uint32_t angle3 = rng3.gen();
      float angle_rad3 = angle3 * DEGREE_TO_RADIAN;
      particles[ind+2].x += cosine(angle_rad3) * particles[ind+2].velocity;
      particles[ind+2].y += sine(angle_rad3) * particles[ind+2].velocity;

      if (ind+3 == sz) break;
      uint32_t angle4 = rng4.gen();
      float angle_rad4 = angle4 * DEGREE_TO_RADIAN;
      particles[ind+3].x += cosine(angle_rad4) * particles[ind+3].velocity;
      particles[ind+3].y += sine(angle_rad4) * particles[ind+3].velocity;
    }
  }
}