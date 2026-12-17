#ifndef LAB08_STORAGE_H
#define LAB08_STORAGE_H

#include <stddef.h>
#include "robot_arm.h"

extern unsigned g_io_ops;

int storage_save(const char *filename, const RobotArm *items, size_t count);

RobotArm *storage_load(const char *filename, size_t *out_count);

int storage_read_record(const char *filename, size_t index, RobotArm *out);
int storage_update_record(const char *filename, size_t index, const RobotArm *item);
size_t storage_count(const char *filename);
unsigned storage_error_count(void);

#endif
