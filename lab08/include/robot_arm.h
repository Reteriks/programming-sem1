#ifndef LAB08_ROBOT_ARM_H
#define LAB08_ROBOT_ARM_H

#include <stdint.h>
#include <stddef.h>
#include "config.h"

typedef struct {
    char vendor[VENDOR_LEN];
    uint32_t serial;
    float angle;
    float payload;
    uint8_t calib_error;
} RobotArm;

#define IN_RANGE(x, lo, hi) (((x) >= (lo)) && ((x) <= (hi)))

static inline int in_range(float x, float lo, float hi)
{
    return (x >= lo) && (x <= hi);
}

int robot_arm_input(RobotArm *r);
void robot_arm_print_header(void);
void robot_arm_print_row(size_t index, const RobotArm *r);
void robot_arm_set(RobotArm *r, uint32_t serial, const char *vendor, float angle, float payload,
                   uint8_t calib_error);

#endif
