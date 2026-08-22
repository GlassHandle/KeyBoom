#define _DEFAULT_SOURCE
#include<stdio.h>
#include<sys/wait.h>
#include <unistd.h>
#include<linux/input.h>
#include "input.h"
#include "main.h"
#include <signal.h>
#include<stdlib.h>
#include <SDL2/SDL.h>
void play_audio(const char *filename){
    SDL_AudioSpec spec;
    Uint8 *buffer;
    Uint32 length;
    if(!SDL_LoadWAV(filename,&spec,&buffer,&length)){
        fprintf(stderr,"SDL_LoadWAV failed: %s\n",SDL_GetError());
        return;
    }
    SDL_AudioDeviceID dev=SDL_OpenAudioDevice(NULL,0,&spec,NULL,0);
    if(!dev){
        SDL_FreeWAV(buffer);
        return;
    }
    SDL_QueueAudio(dev,buffer,length);
    SDL_PauseAudioDevice(dev,0);
    while(SDL_GetQueuedAudioSize(dev)>0)
        SDL_Delay(10);
    SDL_FreeWAV(buffer);
    SDL_CloseAudioDevice(dev);
}
void handle_sigint(int sig){
    (void)sig;
    exit(0);
}
int main(void){
    if(SDL_Init(SDL_INIT_AUDIO)<0){
        fprintf(stderr,"SDL_Init failed: %s\n",SDL_GetError());
        return 1;
    }
    signal(SIGINT,handle_sigint);
    int keyboard_fd=input_open_keyboard();
    if (keyboard_fd<0)
        return 1;
    struct input_event event;
    while(1){
        while(input_read_event(keyboard_fd,&event)==0){
            if(event.type==EV_KEY&&event.value==1){
                int a=fork();
                if (a==0){
                play_audio("shotgun.wav");
                return 0;
            }
            }
        }
    }
    input_close_keyboard(keyboard_fd);
    return 0;
}
