#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "backchain.h"
#include "allegro.h"

void initTiro(Ship *s) {

	s->tiro.x = s->x;
	s->tiro.y = s->y;
	s->tiro.raio = 1;
	s->tiro.cor = SECOND_COLOR;
	s->tiro.timer = TEMPO_TIRO;
	s->tiro.modo = TIRO_INATIVO;

}

void initHero(Hero *s) {

	s->score = 0;
	s->ship.cor = al_map_rgb(100 + rand()%156, 100 + rand()%156, 100 + rand()%156);
	s->ship.x = SCREEN_W/2;
	s->ship.y = SCREEN_H - HERO_H - 10;
	s->ship.vel = 2;
	s->dir_x = 0;
	s->dir_y = 0;
	initTiro(&s->ship);

}

void drawScenario(Hero s) {

	char score_txt[5];

	al_clear_to_color(BKG_COLOR);


}

void drawHero(Hero s, ALLEGRO_BITMAP *bmp) {

	#define spawnpoint s.ship.x - HERO_W/2, s.ship.y + HERO_H

    if (bmp) {
    	//al_draw_scaled_bitmap(bitmap, sx, sy, sw, sh, dx, dy, dw, dh, flags);
        al_draw_scaled_bitmap(bmp, 0, 0, al_get_bitmap_width(bmp), al_get_bitmap_height(bmp), 
        	s.ship.x - (HERO_W / 2),
            s.ship.y - (HERO_H / 2),
        	HERO_W + 50, HERO_H + 50, 0);
    } else { //fallback
        al_draw_filled_triangle(s.ship.x, s.ship.y, spawnpoint, s.ship.x + HERO_W/2, s.ship.y + HERO_H, s.ship.cor);
    }

    char score_txt[5];
    sprintf(score_txt, "%d", (int)s.score);
    al_draw_text(FONT_32, THIRD_COLOR, 100, 20, 0, score_txt);    

    al_draw_circle(s.ship.tiro.x, s.ship.tiro.y, s.ship.tiro.raio, s.ship.tiro.cor, BORDA_TIRO);
}

void updateHero(Hero *s) {


	s->ship.x += s->dir_x * s->ship.vel;

	s->ship.y += s->dir_y * s->ship.vel;

	//limites de tela
	
	if (s->ship.y > SCREEN_H - 35){
		s->ship.y = SCREEN_H - 35;
	}else if (s->ship.y < 15){
		s->ship.y = 15;
	}
	if (s->ship.x > SCREEN_W - 15){
		s->ship.x = SCREEN_W - 15;
	}else if (s->ship.x < 15){
		s->ship.x = 15;
	}

	if(s->ship.tiro.modo != TIRO_ATIVO) {
		s->ship.tiro.x = s->ship.x;
		s->ship.tiro.y = s->ship.y;
	}
	else {
		if(s->ship.tiro.timer > 0)
			s->ship.tiro.timer -= 1.0/FPS;
		else
			initTiro(&s->ship);
	}

}
//ENEMY

void initEnemy(Enemy *e) {

	e->raio = 20 * (1 + rand()%3);
	e->ship.cor = al_map_rgb(100 + rand()%156, 100 + rand()%156, 100 + rand()%156);
	e->ship.x = rand()%SCREEN_W;
	e->ship.y = -20 * (1 + rand()%60);
	e->ship.vel = 2.0f + ((float)(rand() % 11) / 10.0f);
	e->active = 1;

}

void drawEnemy(Enemy e, ALLEGRO_BITMAP *bmp) {

// Só desenha se o inimigo estiver vivo/ativo
    if (e.active) {
        if (bmp) {
            al_draw_scaled_bitmap(
                bmp,
                0, 0, al_get_bitmap_width(bmp), al_get_bitmap_height(bmp), 
                e.ship.x - e.raio, e.ship.y - e.raio, 
                e.raio * 2.5, e.raio * 2.5, 
                0                                                          
            );
        } else {
            al_draw_filled_circle(e.ship.x, e.ship.y, e.raio, e.ship.cor);
        }
    }
}

void updateEnemy(Enemy *e) {

	//e->ship.x += 5 * e->ship.vel;

	e->ship.y += 1 * e->ship.vel;

	//limites de tela
	if (e->ship.x > SCREEN_W - 15){
		e->ship.x = SCREEN_W - 15;
	}else if (e->ship.x < 15){
		e->ship.x = 15;
	}

	//Respawn
	if (e->ship.y > SCREEN_H + 20){
		initEnemy(e);
	}

}

int checkShipCrash(Hero s, Enemy e) {
    
    // Checa se uma nave entrar no raio da outra
    if (e.active){
	    float deltaX = s.ship.x - e.ship.x;
	    float deltaY = s.ship.y - e.ship.y;

	    float distanciaQuadrada = (deltaX * deltaX) + (deltaY * deltaY);
	    
	    int s_raio = 1;
	    float somaRaios = s_raio + e.raio; 
	    float somaRaiosQuadrada = somaRaios * somaRaios;

	    if (distanciaQuadrada <= somaRaiosQuadrada) {
	        return 1; 
	    }
    }

    return 0;
}

int checkEnemyKill(Hero s, Enemy e) {
    
    // Checa se o enimigo entrar no raio do tiro
    if (s.ship.tiro.modo == TIRO_ATIVO && e.active){
	    float deltaX = s.ship.tiro.x - e.ship.x;
	    float deltaY = s.ship.tiro.y - e.ship.y;

	    float distanciaQuadrada = (deltaX * deltaX) + (deltaY * deltaY);
	    
	    float somaRaios = s.ship.tiro.raio + e.raio; 
	    float somaRaiosQuadrada = somaRaios * somaRaios;

	    if (distanciaQuadrada <= somaRaiosQuadrada) {
	        return 1; 
	    }
    }

    return 0;
}

int checkCollateralKill(Enemy c, Enemy e) {
    
    // Checa se um inimigo entrar no colateral de outra
    if (c.active == 0){
	    float deltaX = c.ship.x - e.ship.x;
	    float deltaY = c.ship.y - e.ship.y;

	    float distanciaQuadrada = (deltaX * deltaX) + (deltaY * deltaY);
	    
	    float somaRaios = c.raio + e.raio; 
	    float somaRaiosQuadrada = somaRaios * somaRaios;

	    if (distanciaQuadrada <= somaRaiosQuadrada) {
	        return 1; 
	    }
    }

    return 0;
}

void applyCollateral(Enemy *c, Enemy *e) {

    e->active = 0;
    e->timer = TEMPO_COLLATERAL;
   
}
	
// --- ARQUIVOS E SCORE --- 

int atualizarRecorde(int score) {
    int recorde = 0;

    FILE *arqLeitura = fopen("score.txt", "r");
    
    if (arqLeitura != NULL) {
        fscanf(arqLeitura, "%d", &recorde);
        fclose(arqLeitura);
    }

    if (score > recorde) {
        recorde = score;
        
        
	    FILE *arqEscrita = fopen("score.txt", "w");
	    if (arqEscrita != NULL) {
	        fprintf(arqEscrita, "%d", recorde);
	        fclose(arqEscrita);
	    }
    }

    return recorde;
}

//Estrelas

void initEstrela (Ship *e) {

	e->cor = al_map_rgb(216, 222, 236); //branco azulado
	e->x = rand()%SCREEN_W;
	e->y = -20 * (1 + rand()%60);
	e->vel = 1.0f + ((float)(rand() % 11) / 10.0f);
	
}

void drawEstrela(Ship e) {

    al_draw_filled_circle(e.x, e.y, 1, e.cor);

}

void updateEstrela(Ship *e) {

	e->y += 1 * e->vel;

	//limites de tela
	if (e->x > SCREEN_W - 15){
		e->x = SCREEN_W - 15;
	}else if (e->x < 15){
		e->x = 15;
	}

	//Respawn
	if (e->y > SCREEN_H + 20){
		initEstrela(e);
	}

}