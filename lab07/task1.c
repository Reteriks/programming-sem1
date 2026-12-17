#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    char vendor[24];
    uint32_t serial;
    float angle;
    float payload;
    uint8_t calib_error;
} RobotArm;

static void fill(RobotArm *r, uint32_t serial, const char *vendor, float angle, float payload, uint8_t err)
{
    memset(r, 0, sizeof(*r));
    r->serial = serial;
    strncpy(r->vendor, vendor, sizeof(r->vendor) - 1);
    r->angle = angle;
    r->payload = payload;
    r->calib_error = err;
}

int main(void)
{
    RobotArm db[7];
    size_t count = sizeof(db) / sizeof(db[0]);

    fill(&db[0], 50001, "FANUC", 45.0f, 25.0f, 0);
    fill(&db[1], 50002, "KUKA", 120.5f, 12.0f, 1);
    fill(&db[2], 50003, "ABB", -30.0f, 18.5f, 0);
    fill(&db[3], 50004, "Yaskawa", 90.0f, 16.0f, 1);
    fill(&db[4], 50005, "Kawasaki", 10.0f, 8.5f, 0);
    fill(&db[5], 50006, "Universal", 180.0f, 5.0f, 0);
    fill(&db[6], 50007, "Comau", -75.5f, 30.0f, 1);

    printf("sizeof(RobotArm) = %zu bytes\n", sizeof(RobotArm));
    printf("Sum of fields    = %zu bytes\n",
           sizeof(((RobotArm *)0)->vendor) + sizeof(uint32_t) + 2 * sizeof(float) + sizeof(uint8_t));

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open database.bin for writing\n");
        return 1;
    }

    size_t written = fwrite(db, sizeof(RobotArm), count, file);
    if (written != count) {
        fprintf(stderr, "Error: written %zu of %zu records\n", written, count);
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("Written %zu records (%zu bytes) to database.bin\n", written, written * sizeof(RobotArm));
    return 0;
}
