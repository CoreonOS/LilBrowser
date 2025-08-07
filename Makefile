gui:
	g++ src/gui.cpp -o gui -I/usr/include/SDL2 -lSDL2 -lSDL2_ttf 

main:
	g++ src/main.cpp src/gui.cpp -o main -I/usr/include/SDL2 -lSDL2 -lSDL2_ttf