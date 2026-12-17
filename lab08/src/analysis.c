#include "analysis.h"

static float abs_diff(float a, float b)
{
    return a > b ? a - b : b - a;
}

size_t analysis_filter_payload(const RobotArm *items, size_t count, float threshold)
{
    size_t found = 0;
    robot_arm_print_header();
    for (size_t i = 0; i < count; i++) {
        if (items[i].payload > threshold) {
            robot_arm_print_row(i, &items[i]);
            found++;
        }
    }
    return found;
}

size_t analysis_count_errors(const RobotArm *items, size_t count)
{
    size_t errors = 0;
    for (size_t i = 0; i < count; i++) {
        if (items[i].calib_error != 0) {
            errors++;
        }
    }
    return errors;
}

float analysis_average_angle(const RobotArm *items, size_t count)
{
    if (count == 0) {
        return 0.0f;
    }
    double sum = 0.0;
    for (size_t i = 0; i < count; i++) {
        sum += items[i].angle;
    }
    return (float)(sum / (double)count);
}

size_t analysis_closest_to_average(const RobotArm *items, size_t count, float average)
{
    size_t best = 0;
    for (size_t i = 1; i < count; i++) {
        if (abs_diff(items[i].angle, average) < abs_diff(items[best].angle, average)) {
            best = i;
        }
    }
    return best;
}
