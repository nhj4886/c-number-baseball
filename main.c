#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Read one whole line, including the remainder of a long input. */
static int read_line(char line[32])
{
    int ch;
    char *end;

    if (fgets(line, 32, stdin) == NULL)
        return 0;
    end = strchr(line, '\n');
    if (end != NULL)
        *end = '\0';
    else {
        ch = getchar();
        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF)
                ch = getchar();
            line[0] = '\0';
        }
    }
    return 1;
}

static void make_answer(int answer[3])
{
    int used[10] = {0};
    int count = 0;

    /* Keep drawing until there are three distinct digits. */
    while (count < 3) {
        int digit = rand() % 9 + 1;
        if (!used[digit]) {
            used[digit] = 1;
            answer[count++] = digit;
        }
    }
}

static int parse_guess(const char *line, int guess[3])
{
    int used[10] = {0};

    if (strlen(line) != 3)
        return 0;
    for (int i = 0; i < 3; i++) {
        if (line[i] < '1' || line[i] > '9')
            return 0;
        guess[i] = line[i] - '0';
        if (used[guess[i]])
            return 0;
        used[guess[i]] = 1;
    }
    return 1;
}

/* Return 1 to go back to the menu, or 0 to quit the program. */
static int play_game(void)
{
    int answer[3], guess[3];
    int misses = 0;
    char line[32];

    make_answer(answer);
    puts("Guess three different digits from 1 to 9.");
    while (1) {
        int strikes = 0, balls = 0;

        printf("Guess (0 to quit): ");
        fflush(stdout);
        if (!read_line(line) || strcmp(line, "0") == 0)
            return 0;
        if (!parse_guess(line, guess)) {
            puts("Invalid input. Enter three different digits from 1 to 9.");
            continue;
        }

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (answer[i] == guess[j]) {
                    if (i == j)
                        strikes++;
                    else
                        balls++;
                }
            }
        }
        printf("%dS %dB\n", strikes, balls);
        if (strikes == 3) {
            puts("You win!");
            return 1;
        }
        /* Only 0S 0B counts as a miss. Misses accumulate within this round. */
        if (strikes == 0 && balls == 0) {
            misses++;
            printf("Misses: %d/3\n", misses);
            if (misses == 3) {
                printf("Computer wins! Answer: %d%d%d\n", answer[0], answer[1], answer[2]);
                return 1;
            }
        }
    }
}

int main(void)
{
    char line[32];

    srand((unsigned)time(NULL));
    puts("=== Number Baseball ===");
    while (1) {
        printf("1. Start  0. Quit: ");
        fflush(stdout);
        if (!read_line(line) || strcmp(line, "0") == 0)
            break;
        if (strcmp(line, "1") != 0) {
            puts("Choose 1 or 0.");
            continue;
        }
        if (!play_game())
            break;
    }
    puts("Game over.");
    return 0;
}
