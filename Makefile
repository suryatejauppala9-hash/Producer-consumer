# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -pthread

# Directories
THREADS_DIR = multithreaded
PROCESSES_DIR = multiprocess

# Sources
THREADS_SRC = $(THREADS_DIR)/main.c $(THREADS_DIR)/queue.c
PROCESSES_SRC = $(PROCESSES_DIR)/main.c $(PROCESSES_DIR)/buff.c

# Targets
THREADS_TARGET = $(THREADS_DIR)/prod_cons_threads
PROCESSES_TARGET = $(PROCESSES_DIR)/prod_cons_processes

# Submission ZIP name
ZIP_NAME = producer_consumer.zip

.PHONY: all threads processes clean zip run-threads run-processes

# Default: compile both implementations
all: threads processes

# Compile multithreaded version
threads: $(THREADS_TARGET)

$(THREADS_TARGET): $(THREADS_SRC)
	$(CC) $(CFLAGS) $^ -o $@

# Compile multiprocess version
processes: $(PROCESSES_TARGET)

$(PROCESSES_TARGET): $(PROCESSES_SRC)
	$(CC) $(CFLAGS) $^ -o $@

# Run multithreaded program
run-threads: threads
	./$(THREADS_TARGET)

# Run multiprocess program
run-processes: processes
	./$(PROCESSES_TARGET)

# Clean compiled binaries and archives
clean:
	rm -f $(THREADS_TARGET) $(PROCESSES_TARGET) $(ZIP_NAME)
	@echo "Cleaned up binaries and old ZIP files."

# Package everything into a clean ZIP archive for submission
zip: clean
	@echo "Creating submission archive $(ZIP_NAME)..."
	zip -r $(ZIP_NAME) $(THREADS_DIR) $(PROCESSES_DIR) Makefile README.md
