all: day1 day2 day3 day4 day5 day6 day7 day8 day9 day10 day11 day12

day1:
	@printf 'day 1\n'
	@cd day_1 && make run && make clean

day2:
	@printf '\nday 2\n'
	@cd day_2 && make run && make clean

day3:
	@printf '\nday 3\n'
	@cd day_3 && make run && make clean

day4:
	@printf '\nday 4\n'
	@cd day_4 && make run && make clean

day5:
	@printf '\nday 5\n'
	@cd day_5 && make run && make clean

day6:
	@printf '\nday 6\n'
# Solved day 6 part 2 with pen and papper
	@cd day_6 && make ex_run1 && make clean

day7:
	@printf '\nday 7\n'
# Solved day 7 part 3 with z3 in python
	@cd day_7 && make ex_run1 && make clean

day8:
	@printf '\nday 8\n'
	@cd day_8 && make run && make clean

day9:
	@printf '\nday 9\n'
	@cd day_9 && make run && make clean

day10:
	@printf '\nday 10\n'
	@cd day_10 && make run && make clean

day11:
	@printf '\nday 11\n'
	@cd day_11 && make run && make clean

day12:
	@printf '\nday 12\n'
	@cd day_12 && make run && make clean
