all: main.o scene.o
	g++ main.o scene.o -o m -lsfml-graphics -lsfml-window -lsfml-system
	rm *.o
