CXX=g++
FLAGS=-std=c++17 -O2 -Wall -Wextra -Werror
mmu: src/main.cpp src/mmu.hpp
	$(CXX) $(FLAGS) src/main.cpp -o mmu
regression: tests/regression.cpp src/mmu.hpp
	$(CXX) $(FLAGS) tests/regression.cpp -o regression
test: mmu regression
	./regression
	python -m unittest discover -s tests -v
