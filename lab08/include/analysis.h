#ifndef LAB08_ANALYSIS_H
#define LAB08_ANALYSIS_H

#include <stddef.h>
#include "robot_arm.h"

size_t analysis_filter_payload(const RobotArm *items, size_t count, float threshold);
size_t analysis_count_errors(const RobotArm *items, size_t count);
float analysis_average_angle(const RobotArm *items, size_t count);
size_t analysis_closest_to_average(const RobotArm *items, size_t count, float average);

#endif
