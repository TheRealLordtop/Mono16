#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "processor.h"
#include "disk.h"
#include "video.h"
#include "keyboard.h"

void* cpu_thread_run(void *arg) {
    cpu_run();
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

    mem_reset();
    cpu_reset();
    vdc_init(3, 1920, 1080);

    dsk_init();

    pthread_create(&cpu_thread, NULL, cpu_thread_run, NULL); 
    pthread_create(&dsk_thread, NULL, dsk_thread_run, NULL); 
    pthread_create(&kbd_thread, NULL, kbd_thread_run, NULL); 

    vdc_run();

    pthread_join(kbd_thread, NULL); 
    pthread_join(dsk_thread, NULL); 
    pthread_join(cpu_thread, NULL);

    dsk_off();


    return 0;
}

