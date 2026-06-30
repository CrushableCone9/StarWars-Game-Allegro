
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <stdio.h>

#include "backchain.h"
 
int chain(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_TIMER *timer){

	int i;
	int j;

	ALLEGRO_BITMAP *hero_img = al_load_bitmap("assets/X-wing.png");

	ALLEGRO_BITMAP *enemy_imgs[3];
	enemy_imgs[0] = al_load_bitmap("assets/Caça_Imperial.png"); 
	enemy_imgs[1] = al_load_bitmap("assets/classe_lambda.png");   
	enemy_imgs[2] = al_load_bitmap("assets/Star_Destroyer.png"); 

	//Cria o heroi
	Hero Hero;
	initHero(&Hero);
	float recorde = 0;

	//cria os inimigos e as estrelas:
	Enemy Enemy[NUM_ENEMIES+1];
	Ship Estrela[NUM_ESTRELAS+1];

	for (i = 0; i <= NUM_ENEMIES; i++)
		initEnemy(&Enemy[i]);

	for (i = 0; i <= NUM_ESTRELAS; i++)
		initEstrela(&Estrela[i]);

	//inicia o temporizador
	al_start_timer(timer);
	
	int playing = 1;
	while(playing) {
		ALLEGRO_EVENT ev;
		//espera por um evento e o armazena na variavel de evento ev
		al_wait_for_event(event_queue, &ev);

		//se o tipo de evento for um evento do temporizador, ou seja, se o tempo passou de t para t+1
		if(ev.type == ALLEGRO_EVENT_TIMER) {

			Hero.score -= SCORE_DECAY; //Perde Score por frame

			drawScenario(Hero);
			updateHero(&Hero);
			drawHero(Hero, hero_img);

			for (i = 0; i < NUM_ESTRELAS; i++){
				updateEstrela(&Estrela[i]);
				drawEstrela(Estrela[i]);
			}
			for (i = 0; i < NUM_ENEMIES; i++) {
				if (Enemy[i].active) {
					updateEnemy(&Enemy[i]);

					int idx = (int)(Enemy[i].raio / 20) - 1;

					if (idx < 0) idx = 0;
					if (idx > 2) idx = 2;
						
					drawEnemy(Enemy[i], enemy_imgs[idx]);
				} 
				else if (Enemy[i].timer > 0) {
					Enemy[i].timer -= 1.0 / FPS; 
						
					al_draw_circle(Enemy[i].ship.x, Enemy[i].ship.y, Enemy[i].raio, al_map_rgb(255, 69, 0), 2);
						
					if (Enemy[i].timer <= 0) {
						initEnemy(&Enemy[i]); 
					}
				}
			}

			al_flip_display();

			// SESSÃO DE COLISÕES E REAÇÃO EM CADEIA
			for (i = 0; i < NUM_ENEMIES; i++) {
				
				if (Enemy[i].active){
					
					int kill = checkEnemyKill(Hero, Enemy[i]);
					int crash = checkShipCrash(Hero, Enemy[i]);

					if (crash) {
						playing = 0;
						recorde = atualizarRecorde ((int)Hero.score);
						break;
					}				

					if (kill) {
						Enemy[i].active = 0;
						Enemy[i].timer = TEMPO_COLLATERAL;
						Hero.score += KILL_SCORE * (Enemy[i].raio / 20);
						//Só entendi o nome do jogo agora
					}
				}

				else if (Enemy[i].active == 0 && Enemy[i].timer > 0) {
					for (j = 0; j < NUM_ENEMIES; j++) {
						if (i != j) {
							if (Enemy[j].active && checkCollateralKill(Enemy[i], Enemy[j])){
								applyCollateral(&Enemy[i], &Enemy[j]);
								Hero.score += KILL_SCORE;
							}
						}
					}
				}
			}

			if(!playing)
				al_rest(3);
		}
		//se o tipo de evento for o fechamento da tela (clique no x da janela)
		else if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
			playing = 0;
		}
		//se o tipo de evento for um pressionar de uma tecla
		else if(ev.type == ALLEGRO_EVENT_KEY_DOWN) {
			//imprime qual tecla foi
			//printf("\ncodigo tecla: %d", ev.keyboard.keycode);

			switch(ev.keyboard.keycode) {
			//se a tecla for o W
				case ALLEGRO_KEY_W:
					Hero.dir_y--;
				break;

				case ALLEGRO_KEY_S:
					Hero.dir_y++;
				break;

				case ALLEGRO_KEY_A:
					Hero.dir_x--;
				break;

				case ALLEGRO_KEY_D:
					Hero.dir_x++;
				break;	

				case ALLEGRO_KEY_SPACE:
					if(Hero.ship.tiro.modo == TIRO_INATIVO) {
						Hero.ship.tiro.modo = TIRO_ATIVO;
						Hero.ship.tiro.raio = RAIO_TIRO;
					}
				break;
			}
		}			

		else if(ev.type == ALLEGRO_EVENT_KEY_UP) {

			switch(ev.keyboard.keycode) {

				case ALLEGRO_KEY_W:
					Hero.dir_y++;
				break;

				case ALLEGRO_KEY_S:
					Hero.dir_y--;
				break;

				case ALLEGRO_KEY_A:
					Hero.dir_x++;
				break;

				case ALLEGRO_KEY_D:
					Hero.dir_x--;
				break;	
			}			

		}

	} //fim do while
     
	//procedimentos de fim de jogo (fecha a tela, limpa a memoria, etc)

		char my_text[100];
		al_clear_to_color(al_map_rgb(0,0,0));
	 	sprintf(my_text, "Pontuação: %d", (int)Hero.score);
		al_draw_text(FONT_32, THIRD_COLOR, SCREEN_W/3, SCREEN_H/2 + 50, 0, my_text);
	 	sprintf(my_text, "Recorde: %d", (int)recorde);
		al_draw_text(FONT_32, SECOND_COLOR, SCREEN_W/3, SCREEN_H/2, 0, my_text);


		al_flip_display();
		al_rest(3);	   

		if(hero_img) al_destroy_bitmap(hero_img);
		for (i = 0; i < 3; i++) {
			if(enemy_imgs[i]) al_destroy_bitmap(enemy_imgs[i]);
		}
	 
	return 0;
}