all: build run_all

build: part1 part2

part1: part1.cpp
	@g++ -std=c++23 -o part1 part1.cpp

part2: part2.cpp
	@g++ -std=c++23 -o part2 part2.cpp

run: ex_run1 ex_run2

run_all: ex_run1 run1 ex_run2 run2 

run1: part1 data.txt
	@./part1 data.txt

ex_run1: part1 example1.txt example2.txt example3.txt
	@./part1 example1.txt
	@./part1 example2.txt
	@./part1 example3.txt

run2: part2 data.txt
	@./part2 data.txt

ex_run2: part2 example4.txt example5.txt example6.txt example7.txt
	@./part2 example4.txt
	@./part2 example5.txt
	@./part2 example6.txt
	@./part2 example7.txt


clean:
	@rm -f part1
	@rm -f part2