#include "const.h"
#include "solution.h"
#include <iostream>
#include <arm_neon.h>

std::vector<short> mandelbrot(int image_width, int image_height) {
  const auto data_width = image_width + 2;
  const auto data_height = image_height + 2;
  const auto diameter_y = kDiameterX / image_width * image_height;
  const auto min_x = kCenterX - kDiameterX / 2;
  const auto max_x = kCenterX + kDiameterX / 2;
  const auto min_y = kCenterY - diameter_y / 2;
  const auto max_y = kCenterY + diameter_y / 2;
  std::vector<short> result(data_width * data_height);
  // auto result_idx = 0;
  // int sum_count = 0;
  const int zero = 0;
  const double floatzero = 0;
  for (auto py = 0; py < data_height; ++py) {
    short posX = 0;
    short index0 = -1, index1 = -1;
    uint32x2_t accumulator;
    uint32x2_t add1 = vdup_n_s32(1);
    float64x2_t vz_x;
    float64x2_t vz_y;
    float64x2_t vc_x;
    float64x2_t vc_y;
    float64x2_t vz_xx;
    float64x2_t vz_yy;
    float64x2_t vz_xy;
    float64x2_t vadd_xx_yy;
    while (true) {
      if (index0 == -1) {
        if (posX >= data_width) break;
        const auto c_x = min_x + (max_x - min_x) * posX / data_width;
        const auto c_y = min_y + (max_y - min_y) * py / data_height;
        accumulator = vld1_lane_u32(&zero, accumulator, 0);
        vz_x = vld1q_lane_f64(&floatzero, vz_x, 0);
        vz_y = vld1q_lane_f64(&floatzero, vz_y, 0);
        vc_x = vld1q_lane_f64(&c_x, vc_x, 0);
        vc_y = vld1q_lane_f64(&c_y, vc_y, 0);
        index0 = posX++;
      }
      if (index1 == -1) {
        if (posX >= data_width) break;
        const auto c_x = min_x + (max_x - min_x) * posX / data_width;
        const auto c_y = min_y + (max_y - min_y) * py / data_height;
        accumulator = vld1_lane_u32(&zero, accumulator, 1);
        vz_x = vld1q_lane_f64(&floatzero, vz_x, 1);
        vz_y = vld1q_lane_f64(&floatzero, vz_y, 1);
        vc_x = vld1q_lane_f64(&c_x, vc_x, 1);
        vc_y = vld1q_lane_f64(&c_y, vc_y, 1);
        index1 = posX++;
      }
      while (true) {
        vz_xx = vmulq_f64(vz_x, vz_x);
        vz_yy = vmulq_f64(vz_y, vz_y);
        vadd_xx_yy = vaddq_f64(vz_xx, vz_yy);
        
        if (vmaxvq_f64(vadd_xx_yy) > kSquareBound) {
          if (vgetq_lane_f64(vadd_xx_yy, 0) > kSquareBound) {
            result[py * data_width + index0] = vget_lane_s32(accumulator, 0);
            index0 = -1;
          }
          if (vgetq_lane_f64(vadd_xx_yy, 1) > kSquareBound) {
            result[py * data_width + index1] = vget_lane_s32(accumulator, 1);
            index1 = -1;
          }
          break;
        }
        vz_xy = vmulq_f64(vz_x, vz_y);
        vz_x = vaddq_f64(vsubq_f64(vz_xx, vz_yy), vc_x);
        vz_y = vaddq_f64(vaddq_f64(vz_xy, vz_xy), vc_y);
        accumulator = vadd_s32(accumulator, add1);
        if (vmaxv_u32(accumulator) >= kMaxIterations) {
          if (vget_lane_u32(accumulator, 0) >= kMaxIterations) {
            result[py * data_width + index0] = kMaxIterations;
            index0 = -1;
          }
          if (vget_lane_u32(accumulator, 1) >= kMaxIterations) {
            result[py * data_width + index1] = kMaxIterations;
            index1 = -1;
          }
          break;
        }
      }
      // std::cout << "DEBUG " << index0 << ' ' << index1 << ' ' << posX << ' ' << data_width << '\n';
    }
    if (index0 != -1) {
      while (true) {
        vz_xx = vmulq_f64(vz_x, vz_x);
        vz_yy = vmulq_f64(vz_y, vz_y);
        vadd_xx_yy = vaddq_f64(vz_xx, vz_yy);
        
        if (vgetq_lane_f64(vadd_xx_yy, 0) > kSquareBound) {
          result[py * data_width + index0] = vget_lane_s32(accumulator, 0);
          index0 = -1;
          break;
        }
        vz_xy = vmulq_f64(vz_x, vz_y);
        vz_x = vaddq_f64(vsubq_f64(vz_xx, vz_yy), vc_x);
        vz_y = vaddq_f64(vaddq_f64(vz_xy, vz_xy), vc_y);
        accumulator = vadd_s32(accumulator, add1);
        if (vmaxv_u32(accumulator) >= kMaxIterations) {
          if (vget_lane_u32(accumulator, 0) >= kMaxIterations) {
            result[py * data_width + index0] = kMaxIterations;
            index0 = -1;
          }
          if (vget_lane_u32(accumulator, 1) >= kMaxIterations) {
            result[py * data_width + index1] = kMaxIterations;
            index1 = -1;
          }
          break;
        }
      }
    }
    if (index1 != -1) {
      while (true) {
        vz_xx = vmulq_f64(vz_x, vz_x);
        vz_yy = vmulq_f64(vz_y, vz_y);
        vadd_xx_yy = vaddq_f64(vz_xx, vz_yy);
        
        if (vgetq_lane_f64(vadd_xx_yy, 1) > kSquareBound) {
          result[py * data_width + index1] = vget_lane_s32(accumulator, 1);
          index1 = -1;
          break;
        }
        vz_xy = vmulq_f64(vz_x, vz_y);
        vz_x = vaddq_f64(vsubq_f64(vz_xx, vz_yy), vc_x);
        vz_y = vaddq_f64(vaddq_f64(vz_xy, vz_xy), vc_y);
        accumulator = vadd_s32(accumulator, add1);
        if (vmaxv_u32(accumulator) >= kMaxIterations) {
          if (vget_lane_u32(accumulator, 0) >= kMaxIterations) {
            result[py * data_width + index0] = kMaxIterations;
            index0 = -1;
          }
          if (vget_lane_u32(accumulator, 1) >= kMaxIterations) {
            result[py * data_width + index1] = kMaxIterations;
            index1 = -1;
          }
          break;
        }
      }
    }
  }
  // std::cout << "AVERAGE " << 1.0 * sum_count / (data_height * data_width) << '\n';
  return result;
}

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           1185 ms         1094 ms            3

-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            608 ms          579 ms            5
*/

/*
#include "const.h"
#include "solution.h"
#include <iostream>

std::vector<short> mandelbrot(int image_width, int image_height) {
  const auto data_width = image_width + 2;
  const auto data_height = image_height + 2;
  const auto diameter_y = kDiameterX / image_width * image_height;
  const auto min_x = kCenterX - kDiameterX / 2;
  const auto max_x = kCenterX + kDiameterX / 2;
  const auto min_y = kCenterY - diameter_y / 2;
  const auto max_y = kCenterY + diameter_y / 2;
  std::vector<short> result(data_width * data_height);
  auto result_idx = 0;
  int sum_count = 0;
  for (auto py = 0; py < data_height; ++py) {
    for (auto px = 0; px < data_width; ++px) {
      const auto c_x = min_x + (max_x - min_x) * px / data_width;
      const auto c_y = min_y + (max_y - min_y) * py / data_height;
      auto z_x = 0.0;
      auto z_y = 0.0;
      auto iter_cnt = 0;
      for (; iter_cnt < kMaxIterations; ++iter_cnt) {
        const auto z_xx = z_x * z_x;
        const auto z_yy = z_y * z_y;
        if (z_xx + z_yy > kSquareBound) {
          break;
        }
        const auto z_xy = z_x * z_y;
        z_x = z_xx - z_yy + c_x;
        z_y = z_xy + z_xy + c_y;
      }
      result[result_idx++] = iter_cnt;
      sum_count += iter_cnt;
    }
  }
  std::cout << "AVERAGE " << 1.0 * sum_count / (data_height * data_width) << '\n';
  return result;
}
*/