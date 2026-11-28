CXX        = g++
CXXFLAGS   = -Wall -Wextra -std=c++17 -Iinclude
LDFLAGS    = -lpthread
FUENTES    = $(wildcard src/*.cpp)
OBJETOS    = $(patsubst src/%.cpp,build/%.o,$(FUENTES))
EJECUTABLE = simulador

all: $(EJECUTABLE)

$(EJECUTABLE): $(OBJETOS)
	$(CXX) $(OBJETOS) -o $@ $(LDFLAGS)

build/%.o: src/%.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build $(EJECUTABLE)
