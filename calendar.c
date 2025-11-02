#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DAYS 7

struct Day {
    char* dayName;
    int date;
    char* activityDescription;
};

// Function to allocate memory for day names and descriptions
void create(struct Day* calendar) {
    for (int i = 0; i < MAX_DAYS; i++) {
        calendar[i].dayName = (char *)malloc(20 * sizeof(char));             // for day name
        calendar[i].activityDescription = (char *)malloc(100 * sizeof(char)); // for description
    }
}

// Function to read data into calendar
void read(struct Day* calendar) {
    for (int i = 0; i < MAX_DAYS; ++i) {
        printf("\nEnter details for day %d:\n", i + 1);

        printf("Enter day name: ");
        scanf("%19s", calendar[i].dayName);  // restrict to avoid buffer overflow

        printf("Enter date: ");
        scanf("%d", &calendar[i].date);

        if (calendar[i].date <= 0 || calendar[i].date > 31) {
            printf("Please enter a valid date! (1 to 31)\n");
            exit(1);
        }

        // clear input buffer (platform independent method)
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("Enter activity description: ");
        scanf("%99[^\n]", calendar[i].activityDescription); // read string with spaces
    }
}

// Function to display calendar
void display(struct Day* calendar) {
    printf("\nWeek's Activity Details Report:\n");
    printf("%-10s %-10s %-30s\n", "Day", "Date", "Activity Description");

    for (int i = 0; i < MAX_DAYS; ++i) {
        printf("%-10s %-10d %-30s\n", calendar[i].dayName, calendar[i].date,
               calendar[i].activityDescription);
    }
}

// Function to free allocated memory
void freeMemory(struct Day* calendar) {
    for (int i = 0; i < MAX_DAYS; ++i) {
        free(calendar[i].dayName);
        free(calendar[i].activityDescription);
    }
}

int main() {
    struct Day* calendar = (struct Day*)malloc(sizeof(struct Day) * MAX_DAYS);

    if (calendar == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    create(calendar);
    read(calendar);
    display(calendar);
    freeMemory(calendar);
    free(calendar);

    return 0;
}
