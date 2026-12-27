#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

char log_buffer[50];
int log_index = 0;

void *writer(void *arg) {
    char id = *(char*)arg;
    for (int i = 0; i < 1000; i++) {
        int pos = log_index;          /* read */
        usleep(100);                  /* pause so other threads can cut in */
        log_buffer[pos] = id;         /* write */
        log_index = pos + 1;          /* increment */
    }
    return NULL;
}

int main(void) {
    pthread_t t[3];
    char ids[3] = {'1', '2', '3'};

    for (int i = 0; i < 3; i++)
        pthread_create(&t[i], NULL, writer, &ids[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(t[i], NULL);

    printf("Log buffer: %s\n", log_buffer);
    printf("Final log index: %d\n", log_index);
}
