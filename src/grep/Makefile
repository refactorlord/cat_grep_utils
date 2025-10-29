CC=gcc
FLAGS=-Wall -Werror -Wextra -std=c11
EXECUTABLE=s21_grep
SOURCE=s21_grep.c parser.c
OBJECTS=$(SOURCE:.c=.o)

all: $(SOURCE) $(EXECUTABLE) s21_grep

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(FLAGS) $(OBJECTS) -o $@

c.o:
	$(CC) $(FLAGS) $< -o $@

s21_grep: $(SOURCE)
	$(CC) $(FLAGS) $(SOURCE) -o $(EXECUTABLE)


linter:
	cp ../../materials/linters/.clang-format .
	clang-format -i *.c *.h
	clang-format -n *.c *.h
	rm -rf .clang-format

clean:
	rm -rf *.o s21_grep

rebuild: clean all