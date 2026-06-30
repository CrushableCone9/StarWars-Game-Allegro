
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <stdio.h>

extern const ALLEGRO_COLOR BKG_COLOR;
extern const ALLEGRO_FONT *FONT_32;
extern const ALLEGRO_COLOR FIRST_COLOR;
extern const ALLEGRO_COLOR SECOND_COLOR;
extern const ALLEGRO_COLOR THIRD_COLOR;

extern const float FPS;
extern const int SCREEN_W;
extern const int SCREEN_H;

typedef struct point {

	int x;
	int y;

} point;

typedef struct box {

	point SupEsq;
	point InfDir;

} box;

void dividir_box(box *out, const box base, int dir, int divisor, int iteracao){

    out->SupEsq = base.SupEsq;
    out->InfDir = base.InfDir;

    if (dir){ // Vertical 
        int width = (base.InfDir.x - base.SupEsq.x) / divisor;
        
        out->SupEsq.x = base.SupEsq.x + (iteracao - 1) * width;
        out->InfDir.x = base.SupEsq.x + iteracao * width;
        
    } else { // Horizontal
        int height = (base.InfDir.y - base.SupEsq.y) / divisor;

        out->SupEsq.y = base.SupEsq.y + (iteracao - 1) * height;
        out->InfDir.y = base.SupEsq.y + iteracao * height;
    }
}

#define std_thickness 2

void quickdraw_rec (box b){

	al_draw_rectangle((float)b.SupEsq.x, (float)b.SupEsq.y, (float)b.InfDir.x, (float)b.InfDir.y, FIRST_COLOR, std_thickness);

}

void writein(const char *texto, box b) {

    int centro_x = (b.SupEsq.x + b.InfDir.x) / 2;
    int centro_y = (b.SupEsq.y + b.InfDir.y) / 2;

    int altura_fonte = al_get_font_line_height(FONT_32);
    int y_ajustado = centro_y - (altura_fonte / 2);

    al_draw_text(FONT_32, SECOND_COLOR, (float)centro_x, (float)y_ajustado, ALLEGRO_ALIGN_CENTRE, texto);
}

void troca (int *a, int *b){
	int aux = *a;
	*a = *b;
	*b = aux;
}

box janela;

box centro_vertical;
box card1;
box card2;
box card3;

box direita_vertical;
box tutorial;
box tutorial_h_mid;
box tutorial_l_mid;
box setas[4];
box espaco;
 
int menu(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_TIMER *timer){

	janela.SupEsq.x = 0;
	janela.SupEsq.y = 0;
	janela.InfDir.x = SCREEN_W;
	janela.InfDir.y = SCREEN_H;

	int active_1 = 1;
	int active_2 = 0;

	int recorde = 0;
	FILE *arq = fopen("score.txt", "r");
    
    if (arq != NULL) {
        fscanf(arq, "%d", &recorde);
        fclose(arq);
    }

//----------------------- dividindo a tela ---------------------------------------

	dividir_box(&centro_vertical, janela, 1, 3, 2);
	dividir_box(&card1, centro_vertical, 0, 9, 4);
	dividir_box(&card2, centro_vertical, 0, 9, 6);
	dividir_box(&card3, centro_vertical, 0, 9, 8);

	dividir_box(&direita_vertical, janela, 1, 3, 3);
	dividir_box(&tutorial, direita_vertical, 0, 4, 1);
	dividir_box(&tutorial_h_mid, tutorial, 0, 4, 2);
	dividir_box(&setas[0], tutorial_h_mid, 1, 9, 3);
	dividir_box(&tutorial_l_mid, tutorial, 0, 4, 3);
	int i = 0;
	for (i = 1; i < 4; i++)
		dividir_box(&setas[i], tutorial_l_mid, 1, 9, i +1);
	dividir_box(&espaco, tutorial_l_mid, 1, 2, 2);

//----------------------- rodando o menu ---------------------------------------


	// Inicia o temporizador
	al_start_timer(timer);
	
	int executando = 1;
	while(executando) {
		ALLEGRO_EVENT ev;
		al_wait_for_event(event_queue, &ev);

		if(ev.type == ALLEGRO_EVENT_TIMER) {

			al_clear_to_color(al_map_rgb(0, 0, 0));

			char texto[100];
			int tempo = (int)(al_get_timer_count(timer) / (FPS / 2));

			quickdraw_rec (tutorial);
			for (i = 0; i < 4; i++){
				quickdraw_rec (setas[i]);
				switch (i){
					case 0: sprintf (texto, "W"); break;
					case 1: sprintf (texto, "A"); break;
					case 2: sprintf (texto, "S"); break;
					case 3: sprintf (texto, "D"); break;
				}
				writein (texto, setas[i]);
			}
			quickdraw_rec (espaco);
			sprintf (texto, "SPACE");
			writein (texto, espaco);

			sprintf (texto, "Recorde: %d pontos!!", recorde);
			writein (texto, card1);

			if (active_1){
				if (tempo % 2){
					quickdraw_rec (card2);
					sprintf (texto, "JOGAR");
					writein (texto, card2);
				}
			} else {
				quickdraw_rec(card2);
				sprintf (texto, "JOGAR");
				writein (texto, card2);
			}
			if (active_2){
				if (tempo % 2){
					quickdraw_rec (card3);
					sprintf (texto, "SAIR");
					writein (texto, card3);
				}
			} else { 
				quickdraw_rec(card3);
				sprintf (texto, "SAIR");
				writein (texto, card3);
			}
			al_flip_display();
		}
		
		else if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
			executando = 0;
		}
/*		//se o tipo de evento for um pressionar de uma tecla
		else if(ev.type == ALLEGRO_EVENT_KEY_DOWN) {

			switch(ev.keyboard.keycode) {

				case ALLEGRO_KEY_W:
					Hero.dir_y--;
				break;

				case ALLEGRO_KEY_S:
					Hero.dir_y++;
				break;
*/
		else if(ev.type == ALLEGRO_EVENT_KEY_UP) {

			switch(ev.keyboard.keycode) {

				case ALLEGRO_KEY_W:
					troca(&active_1, &active_2);
				break;

				case ALLEGRO_KEY_S:
					troca(&active_1, &active_2);
				break;

				case ALLEGRO_KEY_SPACE:
					if (active_1)
						return 1;
					if (active_2)
						return 0;
				break;
			}			

		}
	} 

	return 0;

}