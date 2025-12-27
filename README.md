# penguin

my first attempt at making video games. It's about penguins.

made with raylib.

compile like this:

Linux:
gcc penguin.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

Mac:
gcc penguin.c -o penguin $(pkg-config --cflags --libs raylib)