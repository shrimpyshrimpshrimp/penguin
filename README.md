# penguin

my first attempt at making video games. It's about penguins.

made with raylib.

compile like this:

Linux:
gcc main.c levels.c -o penguin -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

Mac:
gcc penguin.c levels.c -o penguin $(pkg-config --cflags --libs raylib)
