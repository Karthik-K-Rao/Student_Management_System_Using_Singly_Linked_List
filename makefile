CC = gcc

TARGET = student

SOURCES = stud_main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

%.o: %.c header.h
	$(CC) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
