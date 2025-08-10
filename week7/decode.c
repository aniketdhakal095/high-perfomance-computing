#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

long encode(char *s)
{
    long a, b, c, x;
    a = s[0];
    b = s[1];
    c = s[2];
    x = ((((a * 69) + c) * 137) + b) * 39;
    x = x % 54321;
    return x;
}

int main()
{
    char s[4];
    long x, y;
    int found = 0;

    printf("Enter the code: ");
    scanf("%ld", &x);
    s[3] = '\0';

    #pragma omp parallel for collapse(3) num_threads(16)
    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < 26; j++) {
            for (int k = 0; k < 26; k++) {
                if (found) continue; // Skip if result is found

                s[0] = i + 'a';
                s[1] = j + 'a';
                s[2] = k + 'a';
                y = encode(s);

                if (x == y) {
                    #pragma omp critical
                    {
                        if (!found) { // Avoid race condition
                            found = 1;
                            printf("The letters for code %ld are %s\n", y, s);
                        }
                    }
                }
            }
        }
    }

    if (!found) {
        printf("No matching letters found for code %ld\n", x);
    }

    return 0;
}
