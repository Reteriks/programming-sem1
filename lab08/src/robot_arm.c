#include "robot_arm.h"
#include <stdio.h>
#include <string.h>

static void print_separator(void)
{
    puts("------------------------------------------------------------");
}

void robot_arm_set(RobotArm *r, uint32_t serial, const char *vendor, float angle, float payload,
                   uint8_t calib_error)
{
    memset(r, 0, sizeof(*r));
    r->serial = serial;
    strncpy(r->vendor, vendor, sizeof(r->vendor) - 1);
    r->angle = angle;
    r->payload = payload;
    r->calib_error = calib_error;
}

int robot_arm_input(RobotArm *r)
{
    unsigned serial;
    unsigned err;
    char vendor[VENDOR_LEN];
    float angle;
    float payload;

    printf("%s", PR_SERIAL);
    if (scanf("%u", &serial) != 1) {
        return 0;
    }
    printf("%s", PR_VENDOR);
    if (scanf("%23s", vendor) != 1) {
        return 0;
    }
    printf("%s", PR_ANGLE);
    if (scanf("%f", &angle) != 1 || !in_range(angle, ANGLE_MIN, ANGLE_MAX)) {
        return 0;
    }
    printf("%s", PR_PAYLOAD);
    if (scanf("%f", &payload) != 1 || !IN_RANGE(payload, 0.0f, PAYLOAD_MAX)) {
        return 0;
    }
    printf("%s", PR_ERROR);
    if (scanf("%u", &err) != 1) {
        return 0;
    }
    robot_arm_set(r, serial, vendor, angle, payload, (uint8_t)(err != 0));
    return 1;
}

void robot_arm_print_header(void)
{
    puts(TXT_TABLE_HEADER);
    print_separator();
}

void robot_arm_print_row(size_t index, const RobotArm *r)
{
    printf("%-4zu %-8u %-12s %9.2f %10.2f %9u\n", index, (unsigned)r->serial, r->vendor, r->angle, r->payload,
           (unsigned)r->calib_error);
}
