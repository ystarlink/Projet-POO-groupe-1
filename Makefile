all: main

CXX = clang++
# SFML 3 exige le C++17 ; -Iinclude pour les .hpp ; -DUSE_SFML active VueSFML dans main.cpp
override CXXFLAGS += -std=c++17 -Iinclude -DUSE_SFML -g -Wmost -Werror
# les bibliotheques doivent etre placees APRES les sources
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-network -lsfml-system

SRCS = $(shell find . -name '.ccls-cache' -type d -prune -o -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')
HEADERS = $(shell find . -name '.ccls-cache' -type d -prune -o -type f \( -name '*.h' -o -name '*.hpp' \) -print)

main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o "$@" $(LDLIBS)

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) -o "$@" $(LDLIBS)

clean:
	rm -f main main.exe main-debug main-debug.exe
