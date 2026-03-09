##
## EPITECH PROJECT, 2026
## G-OOP-400 NanoTekSpice
## File description:
## Makefile
##

CXX			= epiclang

CXXFLAGS	= -Wall -Wextra -Werror -I include -std=c23

SRC_DIR		= src

OBJ_DIR		= obj

NAME		= myftp

LDFLAGS		= -lcrypt

SRC			= $(SRC_DIR)/main.c \
			  $(SRC_DIR)/socket.c \
			  $(SRC_DIR)/parser.c \
			  $(SRC_DIR)/server.c \
			  $(SRC_DIR)/client.c \
			  $(SRC_DIR)/server_helper.c \
			  $(SRC_DIR)/login.c \
			  $(SRC_DIR)/password.c \
			  $(SRC_DIR)/path_commands.c \
			  $(SRC_DIR)/pwd.c \
			  $(SRC_DIR)/client_helper.c \
			  $(SRC_DIR)/help.c \
			  $(SRC_DIR)/noop.c \
			  $(SRC_DIR)/pasv.c \
			  $(SRC_DIR)/list.c \
			  $(SRC_DIR)/cmd.c \
			  $(SRC_DIR)/dele.c \
			  $(SRC_DIR)/stor.c \
			  $(SRC_DIR)/retr.c \
			  $(SRC_DIR)/inner_loop_retr_stor.c \
			  $(SRC_DIR)/port.c \

TESTS_DIR	= tests

TESTS_SRC 	=

OBJ			= $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	@echo "Compiling $(NAME)"
	@$(CXX) $(OBJ) -o $(NAME) $(LDFLAGS)
	@echo "Built $(NAME)"

debug: CXXFLAGS += -g
debug: $(NAME)_debug

$(NAME)_debug: clean $(OBJ)
	@echo "Compiling $(NAME)_debug"
	@$(CXX) $(OBJ) -o $(NAME)_debug $(LDFLAGS)
	@echo "Built $(NAME)_debug"


$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
#	@echo "clean"
	@rm -rf $(OBJ_DIR)

fclean: clean clean_tests
#	@echo "fclean"
	@rm -f $(NAME)
	@rm -f $(NAME)_debug

re: fclean all

test: tests_run

clean_tests:
	@rm -f unit_tests
	@rm -f *.gcda
	@rm -f *.gcno

unit_tests:
	$(CXX) $(filter-out $(SRC_DIR)/main.c,$(SRC)) $(TESTS_SRC) $(CXXFLAGS) \
-o unit_tests --coverage -lcriterion


tests_run: clean_tests unit_tests
	./unit_tests || true
	gcovr --exclude tests/
	gcovr --exclude tests/ --txt-metric=branch || true

bonus: fclean
	$(MAKE) -C bonus re

.PHONY: all clean fclean re test clean_tests unit_tests tests_run
