CC = gcc
CFLAGS = -Wall -I.

# Directories
SRC_DIR = src
MODULES_DIR = $(SRC_DIR)/modules
ADT_DIR = $(MODULES_DIR)/ADT
FEATURES_DIR = $(SRC_DIR)/features
BIN_DIR = bin

# ADT object files
ADT_OBJECTS = \
	$(ADT_DIR)/DateTime/datetime.o \
	$(ADT_DIR)/Draft/draft.o \
	$(ADT_DIR)/Email/email.o \
	$(ADT_DIR)/Matrix/matrix.o \
	$(ADT_DIR)/MesinKarakter/mesinkarakter.o \
	$(ADT_DIR)/MesinKata/mesinkata.o \
	$(ADT_DIR)/Pengguna/listpengguna.o \
	$(ADT_DIR)/PriorityQueue/prioqueue.o \
	$(ADT_DIR)/Stack/stack.o \
	$(ADT_DIR)/Tree/tree.o \
	$(ADT_DIR)/User/user.o

# Features object files
FEATURE_OBJECTS = \
	$(FEATURES_DIR)/inbox/inbox.o \
	$(FEATURES_DIR)/init/init.o \
	$(FEATURES_DIR)/notifikasi/notifikasi.o \
	$(FEATURES_DIR)/statusKepentingan/statusKepentingan.o

# Main program
MAIN_PROGRAM = main
MAIN_OBJ = $(SRC_DIR)/main.o

# Test drivers
INIT_DRIVER = initdriver
INIT_DRIVER_OBJ = $(FEATURES_DIR)/init/initdriver.o

# All object files
ALL_OBJECTS = $(ADT_OBJECTS) $(FEATURE_OBJECTS)

# Main targets
all: $(BIN_DIR)/$(MAIN_PROGRAM) $(BIN_DIR)/$(INIT_DRIVER)

$(BIN_DIR)/$(MAIN_PROGRAM): $(MAIN_OBJ) $(ALL_OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(MAIN_OBJ) $(ALL_OBJECTS) -o $@

$(BIN_DIR)/$(INIT_DRIVER): $(INIT_DRIVER_OBJ) $(ALL_OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(INIT_DRIVER_OBJ) $(ALL_OBJECTS) -o $@

# Pattern rule for object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean target
clean:
	rm -f $(ADT_OBJECTS) $(FEATURE_OBJECTS) $(MAIN_OBJ) $(INIT_DRIVER_OBJ)
	rm -f $(BIN_DIR)/$(MAIN_PROGRAM) $(BIN_DIR)/$(INIT_DRIVER)

# Phony targets
.PHONY: all clean

# Dependencies
$(MAIN_OBJ): $(SRC_DIR)/main.c $(MODULES_DIR)/boolean.h
	$(CC) $(CFLAGS) -c $< -o $@

$(INIT_DRIVER_OBJ): $(FEATURES_DIR)/init/initdriver.c $(FEATURES_DIR)/init/init.h $(MODULES_DIR)/boolean.h
	$(CC) $(CFLAGS) -c $< -o $@

# ADT Dependencies
$(ADT_DIR)/DateTime/datetime.o: $(ADT_DIR)/DateTime/datetime.c $(ADT_DIR)/DateTime/datetime.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/Draft/draft.o: $(ADT_DIR)/Draft/draft.c $(ADT_DIR)/Draft/draft.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/Email/email.o: $(ADT_DIR)/Email/email.c $(ADT_DIR)/Email/email.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/Matrix/matrix.o: $(ADT_DIR)/Matrix/matrix.c $(ADT_DIR)/Matrix/matrix.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/MesinKarakter/mesinkarakter.o: $(ADT_DIR)/MesinKarakter/mesinkarakter.c $(ADT_DIR)/MesinKarakter/mesinkarakter.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/MesinKata/mesinkata.o: $(ADT_DIR)/MesinKata/mesinkata.c $(ADT_DIR)/MesinKata/mesinkata.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/Pengguna/listpengguna.o: $(ADT_DIR)/Pengguna/listpengguna.c $(ADT_DIR)/Pengguna/listpengguna.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/PriorityQueue/prioqueue.o: $(ADT_DIR)/PriorityQueue/prioqueue.c $(ADT_DIR)/PriorityQueue/prioqueue.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/Stack/stack.o: $(ADT_DIR)/Stack/stack.c $(ADT_DIR)/Stack/stack.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/Tree/tree.o: $(ADT_DIR)/Tree/tree.c $(ADT_DIR)/Tree/tree.h $(MODULES_DIR)/boolean.h
$(ADT_DIR)/User/user.o: $(ADT_DIR)/User/user.c $(ADT_DIR)/User/user.h $(MODULES_DIR)/boolean.h

# Feature Dependencies
$(FEATURES_DIR)/inbox/inbox.o: $(FEATURES_DIR)/inbox/inbox.c $(FEATURES_DIR)/inbox/inbox.h $(MODULES_DIR)/boolean.h
$(FEATURES_DIR)/init/init.o: $(FEATURES_DIR)/init/init.c $(FEATURES_DIR)/init/init.h $(MODULES_DIR)/boolean.h
$(FEATURES_DIR)/notifikasi/notifikasi.o: $(FEATURES_DIR)/notifikasi/notifikasi.c $(FEATURES_DIR)/notifikasi/notifikasi.h $(MODULES_DIR)/boolean.h
$(FEATURES_DIR)/statusKepentingan/statusKepentingan.o: $(FEATURES_DIR)/statusKepentingan/statusKepentingan.c $(FEATURES_DIR)/statusKepentingan/statusKepentingan.h $(MODULES_DIR)/boolean.h