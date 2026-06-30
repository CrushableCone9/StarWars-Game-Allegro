#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "allegro.h"
#include "backchain.h"

const float FPS = 100;  
const int SCREEN_W = 960;
const int SCREEN_H = 540;
const int HERO_W = 30;
const int HERO_H = 40;
 
int main(int argc, char **argv){

	ALLEGRO_DISPLAY *display = NULL;
	ALLEGRO_EVENT_QUEUE *event_queue = NULL;
	ALLEGRO_TIMER *timer = NULL;
   
	//----------------------- rotinas de inicializacao ---------------------------------------
    
	//inicializa o Allegro
	if(inicializacao(&display, &event_queue, &timer) < 0) {
			return -1; 
		}


	//----------------------jogo-------------------

	//inicializa globais
	initGlobals();

	// música de fundo
	ALLEGRO_AUDIO_STREAM *musica = al_load_audio_stream("assets/03_Imperial_Attack.ogg", 4, 2048);

	if (!musica) {
	    printf("Erro ao carregar a música!\n");
	} else {
	    //loop infinito
	    al_set_audio_stream_playmode(musica, ALLEGRO_PLAYMODE_LOOP);
	    
	    al_attach_audio_stream_to_mixer(musica, al_get_default_mixer());
	}


	while (menu(event_queue, timer)) {
		chain(event_queue, timer);
	}

	//rotina de encerramento
	al_destroy_timer(timer);
	al_destroy_display(display);
	al_destroy_event_queue(event_queue);
	al_destroy_audio_stream(musica);

	return 0;
}