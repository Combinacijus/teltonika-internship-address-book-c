#include <stdio.h>
#include <termios.h>
#include <unistd.h>

struct termios oldt, newt;

void initTermios() {
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // disable canonical mode & echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void resetTermios() {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

int getKey() {
    int c = getchar();
    if (c == 27) {               // ESC
        if (getchar() == 91) {   // [
            int arrow = getchar();
            return arrow;        // 65 = up, 66 = down
        }
    }
    return c;
}

int main() {
    const char *options[] = {"Option A", "Option B", "Option C"};
    int selected = 0;
    int count = 3;

    initTermios();
    printf("Use ↑ ↓ and Enter\n");

    while (1) {
        // redraw menu
        printf("\033[H\033[J"); // clear screen
        for (int i = 0; i < count; i++) {
            if (i == selected)
                printf("> %s\n", options[i]);
            else
                printf("  %s\n", options[i]);
        }

        int key = getKey();

        if (key == 65) {          // UP arrow
            selected--;
            if (selected < 0) selected = count - 1;
        }
        else if (key == 66) {     // DOWN arrow
            selected++;
            if (selected >= count) selected = 0;
        }
        else if (key == '\n') {   // Enter
            break;
        }
    }

    resetTermios();
    printf("You selected: %s\n", options[selected]);

    return 0;
}