CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic

all: experimentos testes

experimentos: ordenacao.cpp experimentos.cpp ordenacao.hpp
	$(CXX) $(CXXFLAGS) ordenacao.cpp experimentos.cpp -o experimentos

testes: ordenacao.cpp testes.cpp ordenacao.hpp
	$(CXX) $(CXXFLAGS) ordenacao.cpp testes.cpp -o testes

run-tests: testes
	./testes

run-experiments: experimentos
	./experimentos

clean:
	rm -f experimentos testes

.PHONY: all run-tests run-experiments clean
