# Makefile, ECE252  
# Zoso Robati

CC = gcc       # compiler
CFLAGS = -Wall -g -std=c99 -Ilib -D_DEFAULT_SOURCE# compilation flags
LD = gcc       # linker
LDFLAGS = -g   # debugging symbols in build
LDLIBS = -lz   # link with libz


OBJ_DIR = obj
SRC_DIR = lib
LIB_UTIL = $(OBJ_DIR)/zutil.o $(OBJ_DIR)/crc.o $(OBJ_DIR)/lab_png.o
SRCS   = findpng.c catpng.c crc.c zutil.c lab_png.c
OBJS_FINDPNG   = $(OBJ_DIR)/findpng.o $(LIB_UTIL) 
OBJS_CATPNG   = $(OBJ_DIR)/catpng.o $(LIB_UTIL) 

TARGETS= findpng catpng

all: ${TARGETS}

findpng: $(OBJS_FINDPNG) 
	mkdir -p $(OBJ_DIR)
	$(LD) -o $@ $^ $(LDLIBS) $(LDFLAGS) 

$(OBJ_DIR)/findpng.o: findpng.c 
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

catpng: $(OBJS_CATPNG) 
	mkdir -p $(OBJ_DIR)
	$(LD) -o $@ $^ $(LDLIBS) $(LDFLAGS) 

$(OBJ_DIR)/catpng.o: catpng.c 
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c 
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.c 
	$(CC) $(CFLAGS) -c $< 

-include $(SRCS:.c=.d)

.PHONY: clean
clean:
	rm -f *.d *.o $(OBJ_DIR)/*.d $(OBJ_DIR)/*.o  $(TARGETS) 
