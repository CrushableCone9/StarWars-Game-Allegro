ALLEGRO_VERSION=5.0.10
MINGW_VERSION=4.7.0
FOLDER=C:

FOLDER_NAME=\allegro-$(ALLEGRO_VERSION)-mingw-$(MINGW_VERSION)
PATH_ALLEGRO=$(FOLDER)$(FOLDER_NAME)
LIB_ALLEGRO=\lib\liballegro-$(ALLEGRO_VERSION)-monolith-mt.a
INCLUDE_ALLEGRO=\include

all: main.exe

main.exe: main.o menu.o chain.o allegro.o backchain.o
	gcc -o main.exe main.o menu.o chain.o allegro.o backchain.o $(PATH_ALLEGRO)$(LIB_ALLEGRO)


main.o: menu.c chain.c allegro.h
	gcc -I $(PATH_ALLEGRO)$(INCLUDE_ALLEGRO) -c main.c

menu.o: menu.c
	gcc -I $(PATH_ALLEGRO)$(INCLUDE_ALLEGRO) -c menu.c

chain.o: chain.c
	gcc -I $(PATH_ALLEGRO)$(INCLUDE_ALLEGRO) -c chain.c

allegro.o: allegro.c allegro.h
	gcc -I $(PATH_ALLEGRO)$(INCLUDE_ALLEGRO) -c allegro.c		

backchain.o: backchain.c backchain.h
	gcc -I $(PATH_ALLEGRO)$(INCLUDE_ALLEGRO) -c backchain.c		


	
	
clean:
	del main.exe
	del main.o
	del menu.o
	del chain.o 
	del allegro.o
	del backchain.o


# --- Regra de Backup ---
save:
	@if not exist logs mkdir logs
	@for /f "tokens=*" %%i in ('powershell -Command "Get-Date -Format 'yyyy-MM-dd_HHhmm_sss'"') do ( \
		mkdir "logs\save_%%i" & \
		copy *.c "logs\save_%%i" > nul & \
		copy *.h "logs\save_%%i" > nul \
	)
	@echo Backup concluido com sucesso!
