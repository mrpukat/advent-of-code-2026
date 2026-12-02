all: day1 day2

day1:
	@printf 'day 1\n'
	@cd day_1 && make run && make clean

day2:
	@printf '\nday 2\n'
	@cd day_2 && make run && make clean
