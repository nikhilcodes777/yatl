# Name of the final executable
pname = yatl

# Source files
SOURCES = main.c chunk.c memory.c debug.c value.c vm.c

# Object files (convert .c to .o)
OBJECTS = $(SOURCES:.c=.o)

# Compilation flags
CFLAGS = -Wall -Wextra

# Linking flags
LDFLAGS =

# Libraries
LIBS =

# Default target
default: $(pname)

# Link the object files into the final executable
$(pname): $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) -o $(pname) $(LIBS)

# Compile .c files to .o object files
%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

# Clean build files
clean:
	rm -f $(pname) $(OBJECTS)
