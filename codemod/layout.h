// Where the game keeps a wheel, which differs between its builds. standalone.cpp sets PhysLabWheel once, for the build it
// finds itself in, before anything reads a wheel. Offsets are into one wheel record of the machine's wheel list.
#pragma once
#define STRIDE_MAX 0x1C0             // the longest record of any build we know (for buffers)
typedef struct {
    int stride;                      // bytes from one wheel to the next
    int susp_min, susp_max;          // float, m
    int inertia;                     // float, the wheel plus the driveline it is geared to (kg m^2)
    int brake_max, steer_max;        // float, Nm and rad
    int track, shaft;                // int: the track it carries (-1: a tyre); the first of the wheels on its drive shaft (-1: none)
    int torque, brake;               // float, drive torque now (Nm), brake applied (0..1)
    int steer, spin;                 // float, rad (+ = left) and rad/s (+ = rolling forward)
    int length, load;                // float, suspension length (m) and force (N)
    int flong, flat;                 // float, friction impulses of the last step (N s)
    int centre;                      // double[3], the wheel's centre (world)
} WheelLayout;
#ifdef __cplusplus
extern "C" WheelLayout PhysLabWheel;
#else
extern WheelLayout PhysLabWheel;
#endif
#define STRIDE (PhysLabWheel.stride)
#define RADII_OFF 0x158              // machine -> each wheel's radius (floats)
