#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    char vendor[24];
    uint32_t serial;
    float angle;
    float payload;
    uint8_t calib_error;
} RobotArm;

static void print_header(void)
{
    printf("%-4s %-8s %-12s %9s %10s %9s\n", "No", "Serial", "Vendor", "Angle", "Payload,kg", "CalibErr");
}

static void print_row(size_t i, const RobotArm *r)
{
    printf("%-4zu %-8u %-12s %9.2f %10.2f %9u\n", i, (unsigned)r->serial, r->vendor, r->angle, r->payload,
           (unsigned)r->calib_error);
}

int main(void)
{
    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open database.bin for reading\n");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fprintf(stderr, "Error: fseek failed\n");
        fclose(file);
        return 1;
    }
    long size = ftell(file);
    if (size < 0) {
        fprintf(stderr, "Error: ftell failed\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)size / sizeof(RobotArm);
    printf("File size: %ld bytes, record size: %zu bytes, records: %zu\n", size, sizeof(RobotArm), count);
    if (count == 0) {
        fclose(file);
        return 0;
    }

    RobotArm *db = malloc(count * sizeof(RobotArm));
    if (db == NULL) {
        fprintf(stderr, "Error: malloc failed\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t read = fread(db, sizeof(RobotArm), count, file);
    if (read != count) {
        fprintf(stderr, "Error: read %zu of %zu records\n", read, count);
        free(db);
        db = NULL;
        fclose(file);
        return 1;
    }

    printf("\nAll manipulators:\n");
    print_header();
    for (size_t i = 0; i < count; i++) {
        print_row(i, &db[i]);
    }

    printf("\nManipulators with payload > 15 kg:\n");
    print_header();
    size_t found = 0;
    for (size_t i = 0; i < count; i++) {
        if (db[i].payload > 15.0f) {
            print_row(i, &db[i]);
            found++;
        }
    }
    if (found == 0) {
        printf("none\n");
    }

    size_t with_error = 0;
    for (size_t i = 0; i < count; i++) {
        if (db[i].calib_error != 0) {
            with_error++;
        }
    }
    printf("\nDevices with calibration error: %zu of %zu (%.2f%%)\n", with_error, count,
           100.0 * (double)with_error / (double)count);

    free(db);
    db = NULL;
    fclose(file);
    return 0;
}
