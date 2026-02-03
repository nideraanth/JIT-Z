# sorry if this makefile didn't meet your criteria
# because I took more time actually making the compiler instead of learning makefike

# tools
CC = gcc
LD = ld
CFLAGS = -Wall -Wextra -g

# dirs
BIN = bin
SRC = src

FILES = $(wildcard $(SRC)/*.c)
TARGET = $(BIN)/JIT-Z_C.o
FINAL = $(BIN)/JIT-Z_C

# note: SFH means self-hosting
NATIVE_FINAL = $(BIN)/self_hosting/JIT_Z_NTV
SFH_FINAL = $(BIN)/self_hosting/JIT-Z_SFH

$(TARGET): $(FILES)
	@# The @ symbol here hides the long gcc command
	@$(CC) $(CFLAGS) $(FILES) -o $(FINAL) > /dev/null
	
	@# This loop prints each file on a new line
	@$(foreach file, $(FILES), printf "CC %s \\n" $(file);)
	@echo -e "\n\nDone"

clean:
	@rm -f $(TARGET)
	@printf "rm -f %s \\n" $(TARGET);
run:
	./$(FINAL)
