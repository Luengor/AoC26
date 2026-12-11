main: main.cpp
	clang++ -g -std=c++23 main.cpp -o main -Iglm

run: main input
	./main < input | tee output

.PHONY: test
test: main
	./main < test.in > mani
	diff mani test.out

.PHONY: clean
clean:
	rm -f main mani output

