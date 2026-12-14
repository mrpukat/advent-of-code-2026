all: build run_all

build: solution

solution: solution.cpp
	@g++ -std=c++23 -o solution solution.cpp

run: ex_run

run_all: ex_run run

run: solution data.txt
	@./solution data.txt

ex_run: solution example.txt
	@./solution example.txt


clean:
	@rm -f solution