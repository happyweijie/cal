#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BASE_YEAR 1900

static const char * MONTH_NAMES[] = {
    "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

/* Printing output */
void print_month(int year, int month, const struct tm *now);
void print_year(int year, const struct tm *now);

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

    if (month) {
        print_month(year, month, now);
    } else {
        print_year(year, now);
    }
}

// Functions for printing output
void print_month(int year, int month, const struct tm *now) {
    int first_day_wday = get_first_of_month_wday(year, month);
    int last_day = get_days_in_month(year, month);

    printf("Sun Mon Tue Wed Thu Fri Sat\n");
    for (int i = 0; i < first_day_wday; i++) {
        printf("    "); // each cell spans 4 cells
    }

    for (int day = 1; day <= last_day; day++) {
        // highlight current date
        if (is_current_date(year, month, day, now)) {
            printf("%s%3d%s ", "\033[7m", day, "\033[0m");
        } else {
            printf("%3d ", day);
        }

        // print newline once we get to saturdays
        // which are not last day of the month
        if (
            (first_day_wday + day) % 7 == 0
            && day != last_day
        ) {
            printf("\n");
        }
    }

    printf("\n");
}

void print_year(int year, const struct tm *now) {
    for (int month = 1; month <= 12; month++) {
        printf("----------- %s -----------\n", MONTH_NAMES[month]);
        print_month(year, month, now);
        printf("\n");
    }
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
