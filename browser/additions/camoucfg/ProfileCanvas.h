#ifndef CAMOUFOX_PROFILE_CANVAS_H
#define CAMOUFOX_PROFILE_CANVAS_H
#include <cstddef>
#include <cstdint>

namespace camoufox {
// Version 1 changes only opaque pixels: premultiplication cannot then make
// getImageData RGBA and encoded BGRA disagree. Alpha and blank pixels survive.
inline void ApplyProfileCanvas(uint8_t* data, uint32_t width, uint32_t height,
                               uint32_t seed, bool bgra, int32_t originX = 0,
                               int32_t originY = 0) {
  if (!seed || !data) return;
  for (uint32_t y = 0; y < height; ++y) {
    for (uint32_t x = 0; x < width; ++x) {
      uint8_t* p = data + (size_t(y) * width + x) * 4;
      if (p[3] != 255) continue;
      uint32_t h = seed ^ ((uint32_t(originX) + x) * 0x9e3779b9u) ^
                   ((uint32_t(originY) + y) * 0x85ebca6bu);
      h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15;
      h *= 0x846ca68bu; h ^= h >> 16;
      // Assign rather than toggle bits: reading, writing back and reading again
      // at the same position must not accumulate another perturbation.
      for (uint32_t c = 0; c < 3; ++c) {
        const uint32_t channel = bgra ? 2 - c : c;
        p[channel] = (p[channel] & 0xfeu) | ((h >> c) & 1u);
      }
    }
  }
}
}  // namespace camoufox
#endif
