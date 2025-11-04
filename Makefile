SRC_DIR = ./src/
INCLUDE_DIR = ./include/
OBJ_DIR = ./objects/

SRCS = $(notdir $(wildcard $(SRC_DIR)*.c))
OBJS = $(patsubst %.c, %.o, $(SRCS))

CC = gcc
INCLUDE_FLAGS = -I$(INCLUDE_DIR)
CC_FLAGS = -std=c99 -W -Wall -Werror


VPATH = $(SRC_DIR)

all: clean server client

%.o: %.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(INCLUDE_FLAGS) $(CC_FLAGS) -c $< -o $(addprefix $(OBJ_DIR), $@)

server: $(OBJS)
	@$(CC) $(OBJ_DIR)server.o $(OBJ_DIR)erproc.o -o $@ 

client: $(OBJS)
	@$(CC) $(OBJ_DIR)client.o $(OBJ_DIR)erproc.o -o $@ 

clean:
	@rm -rf $(OBJ_DIR)
	@rm -f server
	@rm -f client
