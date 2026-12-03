#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define BASE_YEAR 1900
#define MONTH_WIDTH 28 // 7 length-4 cells
#define LINE_COUNT 8 // title + weekday header + 6 weeks
#define LINE_BUFFER_SIZE 40

static const char * MONTH_NAMES[] = {
    "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

/* Printing output */
void make_month_lines(int year, int month, const struct tm *now, 
    char lines[LINE_COUNT][LINE_BUFFER_SIZE]);
void print_month(int year, int month, const struct tm *now);
void print_year(int year, const struct tm *now);
void print_calendar_line(
    int year, int month, const struct tm *now,
    int line, const char *text
);

/* Utility functions for getting info about month */
int get_first_of_month_wday(int year, int month);
int get_days_in_month(int year, int month);
bool is_current_date(int year, int month, int day, 
    const struct tm *now);

/* Extract date info */
int get_year(const struct tm *date);
int get_month(const struct tm *date);
int get_day(const struct tm *date);

/* Convert date info back to tm format*/
int get_year_tm(int year);
int get_month_tm(int month);

int main(int argc, char *argv[]) {
    int year = 0, month = 0;

    time_t now_t = time(NULL);
    struct tm *now = localtime(&now_t);

    // Extract year and month in standard form
    switch (argc) {
        case 1: // cal
            year = get_year(now);
            month = get_month(now);
            break;
        case 2: // cal 2026
            year = atoi(argv[1]);
            break;
        case 3: // cal 2026 12
            year = atoi(argv[1]);
            month = atoi(argv[2]);
            break;
        default:
            printf("Usage: %s <year> <month>\n", argv[0]);
            return 1;
    }

    if (month != 0) {
        print_month(year, month, now);
    } else {
        print_year(year, now);
    }
}

// Functions for printing output
void make_month_lines(
    int year, int month, const struct tm *now,
    char lines[LINE_COUNT][LINE_BUFFER_SIZE]
) {
    for (int i = 0; i < LINE_COUNT; i++) {
        lines[i][0] = '\0';
    }

    // month name padded
    int padding = (MONTH_WIDTH - (int) strlen(MONTH_NAMES[month])) / 2;
    snprintf(lines[0], MONTH_WIDTH + 1, "%*s%s", 
        padding, "", 
        MONTH_NAMES[month]
    );

    snprintf(lines[1], MONTH_WIDTH + 1, "Sun Mon Tue Wed Thu Fri Sat");

    int first_day_wday = get_first_of_month_wday(year, month);
    int last_day = get_days_in_month(year, month);

    for (int day = 1; day <= last_day; day++) {
        int cell = first_day_wday + day - 1;
        int week = cell / 7;
        int column = cell % 7;
        int line_index = 2 + week; // offset for month and days lines
        int position = column * 4;

        char value[32];

        // highlight current date
        snprintf(value, sizeof(value), "%3d ", day);

        // Pad to the cell's position, then append the day.
        int length = (int) strlen(lines[line_index]);
        while (length < position) {
            lines[line_index][length] = ' ';
            length++;
        }
        lines[line_index][length] = '\0';
        strncat(lines[line_index], value, MONTH_WIDTH - strlen(lines[line_index]));
    }
}

void print_month(int year, int month, const struct tm *now) {
    char lines[LINE_COUNT][LINE_BUFFER_SIZE];
    make_month_lines(year, month, now, lines);

    for (int i = 0; i < LINE_COUNT; i++) {
        print_calendar_line(year, month, now, i, lines[i]);
        printf("\n");
    }
}

void print_year(int year, const struct tm *now) {
    char months[3][LINE_COUNT][LINE_BUFFER_SIZE];

    for (int first_month = 1; first_month <= 12; first_month += 3) {
        for (int i = 0; i < 3; i++) {
            make_month_lines(year, first_month + i, now, months[i]);
        }

        for (int line = 0; line < LINE_COUNT; line++) {
            for (int i = 0; i < 3; i++) {
                print_calendar_line(
                    year, first_month + i, now, line, months[i][line]
                );
                printf("  ");
            }
            printf("\n");
        }
    }
}

void print_calendar_line(
    int year, int month, const struct tm *now,
    int line, const char *text
) {
    if (line < 2) {
        printf("%-*s", MONTH_WIDTH, text);
        return;
    }

    int first_day_wday = get_first_of_month_wday(year, month);
    int last_day = get_days_in_month(year, month);
    int week = line - 2;

    for (int column = 0; column < 7; column++) {
        int day = week * 7 + column - first_day_wday + 1;

        if (day < 1 || day > last_day) {
            printf("    ");
        } else if (is_current_date(year, month, day, now)) {
            printf("\033[7m%3d\033[0m ", day);
        } else {
            printf("%3d ", day);
        }
    }

    // Pad the month column so adjacent months stay aligned.
    printf("%*s", MONTH_WIDTH - 28, "");
}

//============= Utility Functions ==================
/**
 * Get zero-indexed day of week for the first day 
 * of a given month and year.
 */
int get_first_of_month_wday(int year, int month) {
    struct tm date = {0};

    date.tm_year = get_year_tm(year);
    date.tm_mon = get_month_tm(month);
    date.tm_mday = 1;
    mktime(&date);
    
    return date.tm_wday;
}

int get_days_in_month(int year, int month) {
    struct tm date = {0};

    date.tm_year = get_year_tm(year);
    date.tm_mon = get_month_tm(month) + 1;
    date.tm_mday = 0; // resets date to last day of prev month
    mktime(&date);
    
    return date.tm_mday;
}

bool is_current_date(
    int year, int month, int day, 
    const struct tm *now
) {
        return now->tm_year == get_year_tm(year)
            && now->tm_mon == get_month_tm(month)
            && now->tm_mday == day;
}

//=========== Extract info from tm =================
int get_year(const struct tm *date) { return BASE_YEAR + date->tm_year; }

/* month is 0 indexed */
int get_month(const struct tm *date) { return date->tm_mon + 1; }

int get_day(const struct tm *date) { return date->tm_mday; }

//========== Convert dates back to tm form ============
int get_year_tm(int year) { return year - BASE_YEAR; }

int get_month_tm(int month) { return month - 1; }
