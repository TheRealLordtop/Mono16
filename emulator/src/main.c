#include <pthread.h>
#include <stdio.h>
#include <time.h>

#include "cpu.h"
#include "dsk.h"
#include "gpu.h"
#include "kbd.h"

void* cpu_thread_run(void *arg) {
    printf("CPU_STATUS: %d", cpu_run());
}

void* kbd_thread_run(void *arg) {
    kbd_run();
}

void* dsk_thread_run(void *arg) {
    dsk_run();
}

int main(int argc, char **argv) {
    pthread_t cpu_thread, kbd_thread, dsk_thread;

    srand(time(NULL));

    printf("POWER ON\n");

    power_on();
    gpu_init(2);
    cpu_reset();
    dsk_init();

    pthread_create(&cpu_thread, NULL, cpu_thread_run, NULL); 
    pthread_create(&dsk_thread, NULL, dsk_thread_run, NULL); 
    pthread_create(&kbd_thread, NULL, kbd_thread_run, NULL); 

    gpu_run();

    pthread_join(kbd_thread, NULL); 
    pthread_join(dsk_thread, NULL); 
    pthread_join(cpu_thread, NULL);

    dsk_off();


    return 0;
}

