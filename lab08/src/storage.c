#include "storage.h"
#include <stdio.h>
#include <stdlib.h>

unsigned g_io_ops = 0;
static unsigned s_error_count = 0;

static FILE *open_checked(const char *filename, const char *mode)
{
    FILE *f = fopen(filename, mode);
    if (f == NULL) {
        s_error_count++;
        fprintf(stderr, "Error: cannot open %s (mode %s)\n", filename, mode);
    } else {
        g_io_ops++;
    }
    return f;
}

static long file_size(FILE *f)
{
    if (fseek(f, 0, SEEK_END) != 0) {
        return -1;
    }
    return ftell(f);
}

unsigned storage_error_count(void)
{
    LOG_DEBUG("storage_error_count: %u open errors", s_error_count);
    return s_error_count;
}

int storage_save(const char *filename, const RobotArm *items, size_t count)
{
    FILE *f = open_checked(filename, "wb");
    if (f == NULL) {
        return 0;
    }
    size_t written = fwrite(items, sizeof(RobotArm), count, f);
    g_io_ops++;
    fclose(f);
    LOG_DEBUG("storage_save: written %zu of %zu records", written, count);
    return written == count;
}

RobotArm *storage_load(const char *filename, size_t *out_count)
{
    *out_count = 0;
    FILE *f = open_checked(filename, "rb");
    if (f == NULL) {
        return NULL;
    }
    long size = file_size(f);
    if (size <= 0) {
        fclose(f);
        return NULL;
    }
    size_t count = (size_t)size / sizeof(RobotArm);
    RobotArm *items = malloc(count * sizeof(RobotArm));
    if (items == NULL) {
        fclose(f);
        return NULL;
    }
    rewind(f);
    size_t read = fread(items, sizeof(RobotArm), count, f);
    g_io_ops++;
    fclose(f);
    LOG_DEBUG("storage_load: file size %ld bytes, read %zu of %zu records", size, read, count);
    if (read != count) {
        free(items);
        return NULL;
    }
    *out_count = count;
    return items;
}

size_t storage_count(const char *filename)
{
    FILE *f = open_checked(filename, "rb");
    if (f == NULL) {
        return 0;
    }
    long size = file_size(f);
    fclose(f);
    if (size < 0) {
        return 0;
    }
    LOG_DEBUG("storage_count: %ld bytes, %zu records", size, (size_t)size / sizeof(RobotArm));
    return (size_t)size / sizeof(RobotArm);
}

int storage_read_record(const char *filename, size_t index, RobotArm *out)
{
    FILE *f = open_checked(filename, "rb");
    if (f == NULL) {
        return 0;
    }
    long offset = (long)(index * sizeof(RobotArm));
    LOG_DEBUG("storage_read_record: index %zu, offset %ld", index, offset);
    int ok = fseek(f, offset, SEEK_SET) == 0 && fread(out, sizeof(RobotArm), 1, f) == 1;
    g_io_ops++;
    fclose(f);
    return ok;
}

int storage_update_record(const char *filename, size_t index, const RobotArm *item)
{
    FILE *f = open_checked(filename, "rb+");
    if (f == NULL) {
        return 0;
    }
    long offset = (long)(index * sizeof(RobotArm));
    LOG_DEBUG("storage_update_record: index %zu, offset %ld", index, offset);
    int ok = fseek(f, offset, SEEK_SET) == 0 && fwrite(item, sizeof(RobotArm), 1, f) == 1;
    g_io_ops++;
    fclose(f);
    return ok;
}
