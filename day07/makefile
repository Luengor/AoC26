main: main.cpp
	clang++ -g -O0 -std=c++23 -I Eigen main.cpp -o main

run: main input
	./main < input | tee output

.PHONY: test
test: main
	./main < test.in > mani
	diff mani test.out

.PHONY: clean
clean:
	rm -f main mani output

