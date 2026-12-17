#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "robot_arm.h"
#include "storage.h"
#include "analysis.h"

static void print_menu(void)
{
    printf("\n%s\n", TXT_MENU_TITLE);
    puts(TXT_MENU_1);
    puts(TXT_MENU_2);
    puts(TXT_MENU_3);
    puts(TXT_MENU_4);
    puts(TXT_MENU_5);
    puts(TXT_MENU_6);
    puts(TXT_MENU_0);
    printf("%s", TXT_CHOICE);
}

static void create_sample(void)
{
    RobotArm db[SAMPLE_COUNT];
    robot_arm_set(&db[0], 50001, "FANUC", 45.0f, 25.0f, 0);
    robot_arm_set(&db[1], 50002, "KUKA", 120.5f, 12.0f, 1);
    robot_arm_set(&db[2], 50003, "ABB", -30.0f, 18.5f, 0);
    robot_arm_set(&db[3], 50004, "Yaskawa", 90.0f, 16.0f, 1);
    robot_arm_set(&db[4], 50005, "Kawasaki", 10.0f, 8.5f, 0);
    robot_arm_set(&db[5], 50006, "Universal", 180.0f, 5.0f, 0);
    robot_arm_set(&db[6], 50007, "Comau", -75.5f, 30.0f, 1);
    if (storage_save(DB_FILENAME, db, SAMPLE_COUNT)) {
        printf(TXT_SAVED "\n", SAMPLE_COUNT, DB_FILENAME);
    }
}

static void create_manual(void)
{
    int n;
    RobotArm db[MAX_RECORDS];
    printf("N (1..%d): ", MAX_RECORDS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_RECORDS) {
        puts(TXT_INVALID);
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("#%d\n", i);
        if (!robot_arm_input(&db[i])) {
            puts(TXT_INVALID);
            return;
        }
    }
    if (storage_save(DB_FILENAME, db, (size_t)n)) {
        printf(TXT_SAVED "\n", n, DB_FILENAME);
    }
}

static void show_all(void)
{
    size_t count;
    RobotArm *db = storage_load(DB_FILENAME, &count);
    if (db == NULL) {
        puts(TXT_EMPTY);
        return;
    }
    robot_arm_print_header();
    for (size_t i = 0; i < count; i++) {
        robot_arm_print_row(i, &db[i]);
    }
    free(db);
    db = NULL;
}

static void filter_and_share(void)
{
    size_t count;
    RobotArm *db = storage_load(DB_FILENAME, &count);
    if (db == NULL) {
        puts(TXT_EMPTY);
        return;
    }
    printf(TXT_FILTER_TITLE "\n", PAYLOAD_THRESHOLD);
    if (analysis_filter_payload(db, count, PAYLOAD_THRESHOLD) == 0) {
        puts(TXT_NONE);
    }
    size_t errors = analysis_count_errors(db, count);
    printf("\n" TXT_SHARE "\n", errors, count, 100.0 * (double)errors / (double)count);
    free(db);
    db = NULL;
}

static void average_and_closest(void)
{
    size_t count;
    RobotArm *db = storage_load(DB_FILENAME, &count);
    if (db == NULL) {
        puts(TXT_EMPTY);
        return;
    }
    float avg = analysis_average_angle(db, count);
    size_t best = analysis_closest_to_average(db, count, avg);
    printf(TXT_AVG "\n%s\n", avg, TXT_CLOSEST);
    robot_arm_print_header();
    robot_arm_print_row(best, &db[best]);
    free(db);
    db = NULL;
}

static void modify_record(void)
{
    size_t count = storage_count(DB_FILENAME);
    if (count == 0) {
        puts(TXT_EMPTY);
        return;
    }
    long index;
    printf(TXT_INDEX_PROMPT, count - 1);
    if (scanf("%ld", &index) != 1 || index < 0 || (size_t)index >= count) {
        puts(TXT_INVALID);
        return;
    }
    RobotArm r;
    if (!storage_read_record(DB_FILENAME, (size_t)index, &r)) {
        puts(TXT_INVALID);
        return;
    }
    puts(TXT_CURRENT);
    robot_arm_print_header();
    robot_arm_print_row((size_t)index, &r);
    puts(TXT_NEW_VALUES);
    if (!robot_arm_input(&r)) {
        puts(TXT_INVALID);
        return;
    }
    if (storage_update_record(DB_FILENAME, (size_t)index, &r)) {
        printf(TXT_UPDATED "\n", index);
    }
}

int main(void)
{
    int choice = -1;
    while (choice != 0) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            break;
        }
        switch (choice) {
        case 1:
            create_sample();
            break;
        case 2:
            create_manual();
            break;
        case 3:
            show_all();
            break;
        case 4:
            filter_and_share();
            break;
        case 5:
            modify_record();
            break;
        case 6:
            average_and_closest();
            break;
        case 0:
            break;
        default:
            puts(TXT_INVALID);
        }
    }
    printf(TXT_STATS "\n", g_io_ops, storage_error_count());
    return 0;
}
