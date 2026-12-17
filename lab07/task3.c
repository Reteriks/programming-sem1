#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    char vendor[24];
    uint32_t serial;
    float angle;
    float payload;
    uint8_t calib_error;
} RobotArm;

static void print_arm(const RobotArm *r)
{
    printf("Serial: %u\nVendor: %s\nAngle: %.2f\nPayload: %.2f\nCalibration error: %u\n", (unsigned)r->serial,
           r->vendor, r->angle, r->payload, (unsigned)r->calib_error);
}

int main(void)
{
    FILE *file = fopen("database.bin", "rb+");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open database.bin\n");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return 1;
    }
    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        return 1;
    }
    size_t count = (size_t)size / sizeof(RobotArm);
    printf("Records in file: %zu\n", count);
    if (count == 0) {
        fclose(file);
        return 1;
    }

    long index;
    printf("Enter record index (0..%zu): ", count - 1);
    if (scanf("%ld", &index) != 1 || index < 0 || (size_t)index >= count) {
        fprintf(stderr, "Error: index out of range\n");
        fclose(file);
        return 1;
    }

    long offset = index * (long)sizeof(RobotArm);
    if (fseek(file, offset, SEEK_SET) != 0) {
        fprintf(stderr, "Error: fseek failed\n");
        fclose(file);
        return 1;
    }

    RobotArm r;
    if (fread(&r, sizeof(RobotArm), 1, file) != 1) {
        fprintf(stderr, "Error: fread failed\n");
        fclose(file);
        return 1;
    }

    printf("Offset: %ld bytes\nCurrent record:\n", offset);
    print_arm(&r);

    char vendor[24];
    unsigned err;
    printf("New vendor: ");
    if (scanf("%23s", vendor) != 1) {
        fclose(file);
        return 1;
    }
    printf("New angle: ");
    if (scanf("%f", &r.angle) != 1) {
        fclose(file);
        return 1;
    }
    printf("New payload: ");
    if (scanf("%f", &r.payload) != 1) {
        fclose(file);
        return 1;
    }
    printf("New calibration error (0/1): ");
    if (scanf("%u", &err) != 1) {
        fclose(file);
        return 1;
    }
    memset(r.vendor, 0, sizeof(r.vendor));
    strncpy(r.vendor, vendor, sizeof(r.vendor) - 1);
    r.calib_error = (uint8_t)err;

    if (fseek(file, offset, SEEK_SET) != 0) {
        fprintf(stderr, "Error: fseek failed\n");
        fclose(file);
        return 1;
    }
    if (fwrite(&r, sizeof(RobotArm), 1, file) != 1) {
        fprintf(stderr, "Error: fwrite failed\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("Record %ld updated\n", index);
    return 0;
}
