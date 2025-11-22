CXX = g++
CXXFLAGS = -std=c++17 -O2
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

all: dungeon_sfml

dungeon_sfml: src/main.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o dungeon_sfml $(LIBS)

clean:
	rm -f dungeon_sfml
