CC = gcc
CFLAGS = -Wall -Wextra

TARGET = student
HEADER = student.h

SOURCES = stud_main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJECTS) $(TARGET)
