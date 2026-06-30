#ifndef BACKCHAIN_H
#define BACKCHAIN_H

#include <allegro5/allegro.h>
#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

extern const float FPS;
extern const int SCREEN_W;
extern const int SCREEN_H;
extern const int HERO_W;
extern const int HERO_H;

#define NUM_ENEMIES 15
#define TIRO_INATIVO 0
#define TIRO_ATIVO 1
#define RAIO_TIRO 100
#define TEMPO_TIRO 2.0
#define TEMPO_COLLATERAL 1.0
#define BORDA_TIRO 4
#define SCORE_PENALTY 0.3
#define KILL_SCORE 75
#define SCORE_DECAY 0.5
#define NUM_ESTRELAS 50

extern const ALLEGRO_COLOR BKG_COLOR;
extern const ALLEGRO_FONT *FONT_32;
extern const ALLEGRO_COLOR FIRST_COLOR;
extern const ALLEGRO_COLOR SECOND_COLOR;
extern const ALLEGRO_COLOR THIRD_COLOR;

typedef struct Tiro {
	int x, y;
	float raio;
	int modo;
	float timer;
	ALLEGRO_COLOR cor;
} Tiro;

typedef struct Ship {
	int x, y;
	float vel;	
	ALLEGRO_COLOR cor;
	Tiro tiro;
} Ship;

typedef struct Hero {

	Ship ship;
	int dir_x;
	int dir_y;
	float score;
} Hero;


typedef struct Enemy {

	Ship ship;
	float raio;
	int active;
	float timer;

} Enemy;


void initTiro(Ship *s);

void initHero(Hero *s);

void drawScenario(Hero s);

void drawHero(Hero s, ALLEGRO_BITMAP *bmp);

void updateHero(Hero *s);

void initEnemy(Enemy *e);

void drawEnemy(Enemy e, ALLEGRO_BITMAP *bmp);

void updateEnemy(Enemy *e);

int checkShipCrash(Hero s, Enemy e);

int checkEnemyKill(Hero s, Enemy e);

int checkCollateralKill(Enemy c, Enemy e);

void applyCollateral(Enemy *c, Enemy *e);

int atualizarRecorde(int score);

void initEstrela (Ship *e);

void drawEstrela(Ship e);

void updateEstrela(Ship *e);

#endif