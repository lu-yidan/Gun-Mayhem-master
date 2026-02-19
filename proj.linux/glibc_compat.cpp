/****************************************************************************
 * Compatibility layer for removed glibc functions
 * __powf_finite and __expf_finite were removed in glibc 2.23+
 * This provides compatibility aliases for older prebuilt libraries
 ****************************************************************************/

#if defined(__linux__) && defined(__GNUC__)
#include <math.h>

// Compatibility aliases for removed glibc functions
// These functions were removed in glibc 2.23+ and replaced with standard functions
extern "C" {
    float __powf_finite(float x, float y) {
        return powf(x, y);
    }
    
    float __expf_finite(float x) {
        return expf(x);
    }
}
#endif

