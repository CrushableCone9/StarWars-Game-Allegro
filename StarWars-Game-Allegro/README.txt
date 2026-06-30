Vídeo apresentando o trabalho:

https://youtu.be/7V0ceKgN-GA

# Star Wars: Chain Reaction

Este é um jogo de nave 2D estilo "Space Shooter" desenvolvido em **C** utilizando a biblioteca **Allegro 5**.

## 🚀 Funcionalidades
* **Mecânica de Reação em Cadeia:** Destrua inimigos próximos para causar danos colaterais em outros inimigos.
* **Sistema de Pontuação:** Pontuação persistente salva em um arquivo externo (`score.txt`).
* **Inimigos Variados:** Diferentes naves imperiais (Caça Imperial, Classe Lambda, Star Destroyer) com velocidades dinâmicas.
* **Trilha Sonora:** Imersão sonora com a icónica Marcha Imperial.
* **Física Simples:** Detecção de colisão entre nave, tiros e inimigos.

## 🛠️ Tecnologias Utilizadas
* **Linguagem:** C
* **Biblioteca Gráfica:** Allegro 5 (com addons: `font`, `ttf`, `primitives`, `image`, `audio`, `acodec`)

## ⚙️ Como Compilar e Rodar

### Pré-requisitos
Você precisará ter o **Allegro 5** configurado no seu ambiente de desenvolvimento (ex: MinGW). 

### Compilação
Este projeto possui um `Makefile` configurado para facilitar a compilação. Certifique-se de estar na pasta do projeto via terminal e execute:

```bash
# Para compilar todos os arquivos e gerar o executável main.exe
make

# Para rodar o jogo (após compilar)
main.exe

# Para criar um backup da versão atual do código na pasta logs
make save