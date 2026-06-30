#ifndef ALLEGRO_H
#define ALLEGRO_H

#include <allegro5/allegro.h>

#include <stdio.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

extern const float FPS;
extern const int SCREEN_W;
extern const int SCREEN_H;
extern const int HERO_W;
extern const int HERO_H;


// A função recebe o endereço de memória dos ponteiros da main para os conseguir modificar
int inicializacao(ALLEGRO_DISPLAY **display, ALLEGRO_EVENT_QUEUE **event_queue, ALLEGRO_TIMER **timer);

void initGlobals();

#endif