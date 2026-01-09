CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -Isrc
LIBS = -L"C:/raylib/lib" -lraylib -lopengl32 -lgdi32 -lwinmm

SRC = src/main.c src/engine.c src/player.c src/map.c

REGIONS = us
TARGETS = $(patsubst %,build/%_pc/engine.exe,$(REGIONS))

all: $(TARGETS)

# build rule for each region
build/%_pc/engine.exe: $(SRC)
	rm -rf build/assets
	@mkdir -p build/$*_pc                  # create folder if missing
	$(CC) $(SRC) -o $@ $(CFLAGS) $(LIBS)
	# copy assets folder (MSYS-compatible)
	@cp -r assets build/$*_pc/assets

clean:
	rm -rf build
