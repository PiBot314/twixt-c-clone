# Define the C compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# Define the target executable name
TARGET = twixt

# Define all source files
SRCS = twixt.c tests.c board_fns.c boardless.c logic.c

# Automatically determine object files
OBJS = $(SRCS:.c=.o)

# The default target
all: $(TARGET)

# Rule to link the object files into the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Rule to compile the source files into object files
# Requires twixt.h as a dependency
%.o: %.c twixt.h
	$(CC) $(CFLAGS) -c $< -o $@

# Target to run the program
run: $(TARGET)
	./$(TARGET)

# Target to clean up generated files
clean:
	rm -f $(OBJS) $(TARGET)