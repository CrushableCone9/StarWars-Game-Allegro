
#include "allegro.h"

ALLEGRO_COLOR BKG_COLOR;
ALLEGRO_FONT *FONT_32;
ALLEGRO_COLOR FIRST_COLOR;
ALLEGRO_COLOR SECOND_COLOR;
ALLEGRO_COLOR THIRD_COLOR;

void initGlobals() {
	BKG_COLOR = al_map_rgb(10, 10, 10);
	//carrega o arquivo arial.ttf da fonte Arial e define que sera usado o tamanho 32 (segundo parametro)
	FONT_32 = al_load_font("arial.ttf", 32, 1);   

    FIRST_COLOR  = al_map_rgb(0, 100, 217);   
    SECOND_COLOR  = al_map_rgb(17, 222, 249); 
    THIRD_COLOR = al_map_rgb(247, 229, 8);  
}

int inicializacao(ALLEGRO_DISPLAY **display, ALLEGRO_EVENT_QUEUE **event_queue, ALLEGRO_TIMER **timer) {

	if(!al_init()) {
		fprintf(stderr, "failed to initialize allegro!\n");
		return -1;
	}
	
    //inicializa o módulo de primitivas do Allegro
    if(!al_init_primitives_addon()){
		fprintf(stderr, "failed to initialize primitives!\n");
        return -1;
    }	
	
   
	//cria um temporizador que incrementa uma unidade a cada 1.0/FPS segundos
    *timer = al_create_timer(1.0 / FPS);
    if(!*timer) {
		fprintf(stderr, "failed to create timer!\n");
		return -1;
	}
 
	//cria uma tela com dimensoes de SCREEN_W, SCREEN_H pixels
	*display = al_create_display(SCREEN_W, SCREEN_H);
	if(!*display) {
		fprintf(stderr, "failed to create display!\n");
		al_destroy_timer(*timer);
		return -1;
	}

	//instala o teclado
	if(!al_install_keyboard()) {
		fprintf(stderr, "failed to install keyboard!\n");
		return -1;
	}

	//inicializa o modulo allegro que carrega as fontes
	al_init_font_addon();

	//inicializa o modulo allegro que entende arquivos tff de fontes
	if(!al_init_ttf_addon()) {
		fprintf(stderr, "failed to load tff font module!\n");
		return -1;
	}
	
	//carrega o arquivo arial.ttf da fonte Arial e define que sera usado o tamanho 32 (segundo parametro)
    ALLEGRO_FONT *size_32 = al_load_font("arial.ttf", 32, 1);   
	if(size_32 == NULL) {
		fprintf(stderr, "font file does not exist or cannot be accessed!\n");
	}

 	//cria a fila de eventos
	*event_queue = al_create_event_queue();
	if(!*event_queue) {
		fprintf(stderr, "failed to create event_queue!\n");
		al_destroy_display(*display);
		return -1;
	}

	//inicializa o modulo allegro que entende imagens
	if(!al_init_image_addon()) {
		fprintf(stderr, "failed to load image addon module!\n");
		return -1;
	}
	//sistema de áudio
	if (!al_install_audio()) {
	    fprintf(stderr, "Falha ao inicializar o áudio!\n");
	    return -1;
	}

	// Inicializa o codec para ler arquivos (ogg, wav, etc)
	if (!al_init_acodec_addon()) {
	    fprintf(stderr, "Falha ao inicializar os codecs de áudio!\n");
	    return -1;
	}

	// Reserva espaço para efeitos sonoros (se for usar)
	if (!al_reserve_samples(1)) {
	    fprintf(stderr, "Falha ao reservar samples!\n");
	    return -1;
	}


	//registra na fila os eventos de tela (ex: clicar no X na janela)
	al_register_event_source(*event_queue, al_get_display_event_source(*display));
	//registra na fila os eventos de tempo: quando o tempo altera de t para t+1
	al_register_event_source(*event_queue, al_get_timer_event_source(*timer));
	//registra na fila os eventos de teclado (ex: pressionar uma tecla)
	al_register_event_source(*event_queue, al_get_keyboard_event_source());

	return 0;

}