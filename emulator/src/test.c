#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* foo1(void *arg) {
    while (1) {
        pthread_t thread = pthread_self();
        printf("Thread is %lu running\n", thread);
        usleep(500000);
    }
}

void* foo2(void *arg) {
    while (1) {
        pthread_t thread = pthread_self();
        printf("Thread is %lu running\n", thread);
        usleep(125000);
    }
}

int main() {
    pthread_t thread1;
    pthread_t thread2;

    pthread_create(&thread1, NULL, foo1, NULL);
    pthread_create(&thread2, NULL, foo2, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}
