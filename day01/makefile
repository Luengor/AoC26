main: main.cpp
	clang++ -O2 -march=native -std=c++23 main.cpp -o main

run: main.cpp input
	./main < input | tee output

.PHONY: test
test: main
	./main < test.in > mani
	diff mani test.out

.PHONY: clean
clean:
	rm -f main mani output

