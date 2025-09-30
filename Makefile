CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2 -Iinclude
LDFLAGS = -lm

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = .

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
TARGET = $(BIN_DIR)/visco

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Dependencies (manual for now)
$(OBJ_DIR)/main.o: $(INC_DIR)/errors.h $(INC_DIR)/prony.h $(INC_DIR)/solver.h $(INC_DIR)/loads.h $(INC_DIR)/io_csv.h $(INC_DIR)/config.h $(INC_DIR)/analysis_dma.h
$(OBJ_DIR)/errors.o: $(INC_DIR)/errors.h
$(OBJ_DIR)/prony.o: $(INC_DIR)/prony.h $(INC_DIR)/errors.h
$(OBJ_DIR)/solver.o: $(INC_DIR)/solver.h $(INC_DIR)/prony.h $(INC_DIR)/errors.h
$(OBJ_DIR)/loads.o: $(INC_DIR)/loads.h $(INC_DIR)/errors.h
$(OBJ_DIR)/io_csv.o: $(INC_DIR)/io_csv.h $(INC_DIR)/errors.h $(INC_DIR)/solver.h
$(OBJ_DIR)/config.o: $(INC_DIR)/config.h $(INC_DIR)/errors.h $(INC_DIR)/prony.h $(INC_DIR)/loads.h
$(OBJ_DIR)/analysis_dma.o: $(INC_DIR)/analysis_dma.h $(INC_DIR)/errors.h