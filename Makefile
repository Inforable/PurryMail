CC = gcc
CFLAGS = -Wall -Werror -std=c17

# Compile all C files in the src, src/* and src/*/* directories
build:
	$(CC) $(CFLAGS) $(wildcard src/*.c src/*/*.c src/*/*/*.c src/*/*/*/*.c) -o bin/main

# Run the compiled program
run:
	./bin/main

# Compile and run the program
all: build run

# Clean up the compiled program
clean:
	rm bin/main

# CC = gcc
# CFLAGS = -Wall -I$(SRC_DIR)

# # Directory structure
# SRC_DIR = src
# BIN_DIR = bin
# MODULES_DIR = $(SRC_DIR)/modules
# ADT_DIR = $(MODULES_DIR)/ADT
# FEATURES_DIR = $(SRC_DIR)/features

# # ADT Object files
# ADT_OBJ = \
# 	$(ADT_DIR)/Datetime/datetime.o \
# 	$(ADT_DIR)/Draft/draft.o \
# 	$(ADT_DIR)/Email/email.o \
# 	$(ADT_DIR)/Matrix/matrix.o \
# 	$(ADT_DIR)/MesinKarakter/mesinkarakter.o \
# 	$(ADT_DIR)/MesinKata/mesinkata.o \
# 	$(ADT_DIR)/Pengguna/listpengguna.o \
# 	$(ADT_DIR)/PriorityQueue/prioqueue.o \
# 	$(ADT_DIR)/Stack/stack.o \
# 	$(ADT_DIR)/Tree/tree.o \
# 	$(ADT_DIR)/User/user.o

# # Features Object files
# FEATURES_OBJ = \
# 	$(FEATURES_DIR)/inbox/inbox.o \
# 	$(FEATURES_DIR)/init/init.o \
# 	$(FEATURES_DIR)/notifikasi/notifikasi.o \
# 	$(FEATURES_DIR)/statusKepentingan/statusKepentingan.o

# # Main and driver object files
# MAIN_OBJ = $(SRC_DIR)/main.o

# # All objects
# ALL_OBJ = $(ADT_OBJ) $(FEATURES_OBJ)

# # Executables
# MAIN_EXEC = $(BIN_DIR)/main

# # Main targets
# all: $(MAIN_EXEC) $(INIT_DRIVER_EXEC)

# $(MAIN_EXEC): $(MAIN_OBJ) $(ALL_OBJ)
# 	@mkdir -p $(BIN_DIR)
# 	$(CC) $(MAIN_OBJ) $(ALL_OBJ) -o $@

# # Pattern rules for object files
# %.o: %.c
# 	$(CC) $(CFLAGS) -c $< -o $@

# # Clean target
# clean:
# 	rm -f $(ADT_OBJ) $(FEATURES_OBJ) $(MAIN_OBJ) $(INIT_DRIVER_OBJ)
# 	rm -f $(MAIN_EXEC) $(INIT_DRIVER_EXEC)
# 	rm -f *~ core $(BIN_DIR)/*

# # Dependencies
# # ADT Dependencies
# $(ADT_DIR)/Datetime/datetime.o: $(ADT_DIR)/Datetime/datetime.c $(ADT_DIR)/Datetime/datetime.h
# $(ADT_DIR)/Draft/draft.o: $(ADT_DIR)/Draft/draft.c $(ADT_DIR)/Draft/draft.h
# $(ADT_DIR)/Email/email.o: $(ADT_DIR)/Email/email.c $(ADT_DIR)/Email/email.h
# $(ADT_DIR)/Matrix/matrix.o: $(ADT_DIR)/Matrix/matrix.c $(ADT_DIR)/Matrix/matrix.h
# $(ADT_DIR)/MesinKarakter/mesinkarakter.o: $(ADT_DIR)/MesinKarakter/mesinkarakter.c $(ADT_DIR)/MesinKarakter/mesinkarakter.h
# $(ADT_DIR)/MesinKata/mesinkata.o: $(ADT_DIR)/MesinKata/mesinkata.c $(ADT_DIR)/MesinKata/mesinkata.h
# $(ADT_DIR)/Pengguna/listpengguna.o: $(ADT_DIR)/Pengguna/listpengguna.c $(ADT_DIR)/Pengguna/listpengguna.h
# $(ADT_DIR)/PriorityQueue/prioqueue.o: $(ADT_DIR)/PriorityQueue/prioqueue.c $(ADT_DIR)/PriorityQueue/prioqueue.h
# $(ADT_DIR)/Stack/stack.o: $(ADT_DIR)/Stack/stack.c $(ADT_DIR)/Stack/stack.h
# $(ADT_DIR)/Tree/tree.o: $(ADT_DIR)/Tree/tree.c $(ADT_DIR)/Tree/tree.h
# $(ADT_DIR)/User/user.o: $(ADT_DIR)/User/user.c $(ADT_DIR)/User/user.h

# # Features Dependencies
# $(FEATURES_DIR)/inbox/inbox.o: $(FEATURES_DIR)/inbox/inbox.c $(FEATURES_DIR)/inbox/inbox.h
# $(FEATURES_DIR)/init/init.o: $(FEATURES_DIR)/init/init.c $(FEATURES_DIR)/init/init.h
# $(FEATURES_DIR)/notifikasi/notifikasi.o: $(FEATURES_DIR)/notifikasi/notifikasi.c $(FEATURES_DIR)/notifikasi/notifikasi.h
# $(FEATURES_DIR)/statusKepentingan/statusKepentingan.o: $(FEATURES_DIR)/statusKepentingan/statusKepentingan.c $(FEATURES_DIR)/statusKepentingan/statusKepentingan.h

# # Main and Driver Dependencies
# $(MAIN_OBJ): $(SRC_DIR)/main.c

# # Debug target
# debug: CFLAGS += -g -DDEBUG
# debug: all

# # Install dependencies target (for Unix-based systems)
# install-deps:
# 	@echo "Installing required packages..."
# 	sudo apt-get update
# 	sudo apt-get install -y gcc make gdb valgrind

# .PHONY: all clean debug test install-deps