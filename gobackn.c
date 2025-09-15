#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_FRAMES 10
#define WINDOW_SIZE 4
#define LOSS_PROB 0.2

int is_lost() {
    return (rand() < LOSS_PROB * RAND_MAX);
}

int main() {
    int base = 0, next_seq = 0;
    int acked[TOTAL_FRAMES] = {0};
    srand(time(NULL));

    printf("Go-Back-N ARQ Simulation\n\n");
    while (base < TOTAL_FRAMES) {
        printf("Sending window: ");
        for (next_seq = base; next_seq < base + WINDOW_SIZE && next_seq < TOTAL_FRAMES; next_seq++) {
            if (!acked[next_seq])
                printf("[%d] ", next_seq);
        }
        printf("\n");

        int loss = 0;
        for (next_seq = base; next_seq < base + WINDOW_SIZE && next_seq < TOTAL_FRAMES; next_seq++) {
            if (!acked[next_seq]) {
                if (is_lost()) {
                    printf("  Frame %d lost or ACK lost!\n", next_seq);
                    loss = 1;
                    break;
                } else {
                    printf("  Frame %d received, ACK %d sent\n", next_seq, next_seq);
                    acked[next_seq] = 1;
                }
            }
        }
        while (base < TOTAL_FRAMES && acked[base]) base++;
        printf("Window base now: %d\n\n", base);
    }
    printf("All frames sent successfully!\n");
    return 0;
}

