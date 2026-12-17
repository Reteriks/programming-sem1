#ifndef LAB08_CONFIG_H
#define LAB08_CONFIG_H

#define DB_FILENAME "arms.bin"
#define MAX_RECORDS 100
#define SAMPLE_COUNT 7
#define VENDOR_LEN 24
#define PAYLOAD_THRESHOLD 15.0f
#define PAYLOAD_MAX 500.0f
#define ANGLE_MIN -360.0f
#define ANGLE_MAX 360.0f

#ifdef LANG_EN
#define TXT_TABLE_HEADER \
    "No   Serial   Vendor           Angle Payload,kg  CalibErr"
#define TXT_MENU_TITLE "=== Robot arm database ==="
#define TXT_MENU_1 "1. Create sample database"
#define TXT_MENU_2 "2. Create database from keyboard"
#define TXT_MENU_3 "3. Show all records"
#define TXT_MENU_4 "4. Payload above threshold and calibration error share"
#define TXT_MENU_5 "5. Modify record"
#define TXT_MENU_6 "6. Average angle and closest manipulator"
#define TXT_MENU_0 "0. Exit"
#define TXT_CHOICE "Choice: "
#define TXT_SAVED "Saved %d records to %s"
#define TXT_EMPTY "Database is empty or missing"
#define TXT_INVALID "Invalid input"
#define TXT_FILTER_TITLE "Payload > %.1f kg:"
#define TXT_NONE "none"
#define TXT_SHARE "Calibration errors: %zu of %zu (%.2f%%)"
#define TXT_AVG "Average angle: %.2f"
#define TXT_CLOSEST "Closest to average:"
#define TXT_INDEX_PROMPT "Record index (0..%zu): "
#define TXT_CURRENT "Current record:"
#define TXT_NEW_VALUES "Enter new values"
#define TXT_UPDATED "Record %ld updated"
#define TXT_STATS "File operations: %u, open errors: %u"
#define PR_SERIAL "Serial number: "
#define PR_VENDOR "Vendor: "
#define PR_ANGLE "Rotation angle: "
#define PR_PAYLOAD "Payload, kg: "
#define PR_ERROR "Calibration error (0/1): "
#else
#define TXT_TABLE_HEADER \
    "№    Сер.№    Виробник         Кут,°    Вага,кг   Помилка"
#define TXT_MENU_TITLE "=== База роботизованих маніпуляторів ==="
#define TXT_MENU_1 "1. Створити базу зі зразковими даними"
#define TXT_MENU_2 "2. Створити базу з клавіатури"
#define TXT_MENU_3 "3. Показати всі записи"
#define TXT_MENU_4 "4. Вага вантажу понад поріг і частка помилок калібрування"
#define TXT_MENU_5 "5. Змінити запис"
#define TXT_MENU_6 "6. Середній кут та найближчий маніпулятор"
#define TXT_MENU_0 "0. Вихід"
#define TXT_CHOICE "Вибір: "
#define TXT_SAVED "Збережено записів: %d (файл %s)"
#define TXT_EMPTY "База порожня або відсутня"
#define TXT_INVALID "Некоректне введення"
#define TXT_FILTER_TITLE "Вага вантажу > %.1f кг:"
#define TXT_NONE "немає"
#define TXT_SHARE "Помилки калібрування: %zu з %zu (%.2f%%)"
#define TXT_AVG "Середній кут: %.2f"
#define TXT_CLOSEST "Найближчий до середнього:"
#define TXT_INDEX_PROMPT "Індекс запису (0..%zu): "
#define TXT_CURRENT "Поточний запис:"
#define TXT_NEW_VALUES "Введіть нові значення"
#define TXT_UPDATED "Запис %ld оновлено"
#define TXT_STATS "Файлових операцій: %u, помилок відкриття: %u"
#define PR_SERIAL "Серійний номер: "
#define PR_VENDOR "Вендор: "
#define PR_ANGLE "Кут повороту осі: "
#define PR_PAYLOAD "Вага вантажу, кг: "
#define PR_ERROR "Помилка калібрування (0/1): "
#endif

#ifdef DEBUG
#include <stdio.h>
#define LOG_DEBUG(...) \
    do { \
        fprintf(stderr, "[DEBUG %s:%d] ", __FILE__, __LINE__); \
        fprintf(stderr, __VA_ARGS__); \
        fputc('\n', stderr); \
    } while (0)
#else
#define LOG_DEBUG(...) ((void)0)
#endif

#endif
