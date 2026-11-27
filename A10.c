#include <stdio.h>
#include <time.h>

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getFirstWeekday(int year) {
    struct tm date = {0};
    date.tm_year = year - 1900; // Years since 1900
    date.tm_mon = 0;            // January (0-11)
    date.tm_mday = 1;           // 1st day of the month
    mktime(&date);              // Populates date.tm_wday (0 = Sun ... 6 = Sat)
    return date.tm_wday;
}

int main() {
    int year;
    const char *months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    printf("Enter the year: ");
    scanf("%d", &year);

    if (isLeapYear(year)) {
        daysInMonth[1] = 29;
    }

    int startDay = getFirstWeekday(year);

    printf("\n============== CALENDAR - %d ==============\n", year);

    for (int m = 0; m < 12; m++) {
        printf("\n  ------------ %s ------------\n", months[m]);
        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

        // Print leading spaces before the 1st day
        for (int space = 0; space < startDay; space++) {
            printf("     ");
        }

        // Print all days of the month
        for (int day = 1; day <= daysInMonth[m]; day++) {
            printf("%5d", day);
            if ((startDay + day) % 7 == 0) {
                printf("\n");
            }
        }
        printf("\n");

        // Calculate starting weekday for the next month
        startDay = (startDay + daysInMonth[m]) % 7;
    }

    return 0;
}
