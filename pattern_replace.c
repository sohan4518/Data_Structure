#include <stdio.h>
#include <string.h>

// Global strings
char STR[100], PAT[100], REP[100], ans[100];

// Function to read input
void read() {
    // Clear input buffer manually
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    printf("\nEnter the MAIN string: \n");
    scanf(" %[^\n]", STR);

    printf("\nEnter the PATTERN string: \n");
    scanf(" %s", PAT);

    printf("\nEnter the REPLACE string: \n");
    scanf(" %s", REP);
}

// Function to compute and replace pattern
void compute() {
    int i = 0, j = 0, c = 0, m = 0, k;
    int flag = 0;

    while (STR[c] != '\0') {
        // Check for match
        if (STR[m] == PAT[i]) {
            i++;
            m++;
            if (PAT[i] == '\0') {
                // Match found, copy replacement
                flag = 1;
                for (k = 0; REP[k] != '\0'; k++, j++) {
                    ans[j] = REP[k];
                }
                i = 0;
                c = m;
            }
        } else {
            // Mismatch, copy original character
            ans[j++] = STR[c++];
            m = c;
            i = 0;
        }
    }

    if (flag == 0) {
        printf("\nPattern not found!\n");
    } else {
        ans[j] = '\0'; // Null-terminate result
        printf("\nThe RESULTANT string is: %s\n", ans);
    }
}

// Main function
int main() {
    read();
    compute();
    return 0;
}
