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
    int sent[TOTAL_FRAMES] = {0};
    int acked[TOTAL_FRAMES] = {0};
    int next_send = 0, completed = 0;
    srand(time(NULL));

    printf("Selective Repeat ARQ Simulation\n\n");
    while (completed < TOTAL_FRAMES) {
        printf("Sending window: ");
        for (int i = 0; i < TOTAL_FRAMES; i++) {
            if (!acked[i] && i < next_send + WINDOW_SIZE && !sent[i]) {
                printf("[%d] ", i);
                sent[i] = 1;
            }
        }
        printf("\n");

        for (int i = 0; i < TOTAL_FRAMES; i++) {
            if (sent[i] && !acked[i]) {
                if (is_lost()) {
                    printf("  Frame %d lost or ACK lost! (Will retransmit)\n", i);
                    sent[i] = 0;
                } else {
                    printf("  Frame %d received, ACK %d sent\n", i, i);
                    acked[i] = 1;
                    completed++;
                }
            }
        }

        while (next_send < TOTAL_FRAMES && acked[next_send]) next_send++;
        printf("Window base now: %d\n\n", next_send);
    }
    printf("All frames sent successfully!\n");
    return 0;
}

