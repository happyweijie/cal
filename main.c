#include <stdio.h>
#include <time.h>

#define BASE_YEAR 1900

/* Extract date info */
int get_year(const struct tm *date);
int get_month(const struct tm *date);
int get_day(const struct tm *date);

/* Convert date info back to tm format*/
int get_year_tm(int year);
int get_month_tm(int month);

int main(void) {
    time_t now_t = time(NULL); 
    struct tm *now = localtime(&now_t);
    
    printf("Date: %d-%02d-%02d\n",
           get_year(now),
           get_month(now),
           get_day(now));

    return 0;
}

int get_year(const struct tm *date) { return BASE_YEAR + date->tm_year; }

/* month is 0 indexed */
int get_month(const struct tm *date) { return date->tm_mon + 1; }

int get_day(const struct tm *date) { return date->tm_mday; }

int get_year_tm(int year) { return year - BASE_YEAR; }

int get_month_tm(int month) { return month - 1; }
