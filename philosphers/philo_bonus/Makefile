MAKEFLAGS += -s --no-print-directory

NAME			:= philo_bonus


SRC_DIR 		:= src
OBJ_DIR 		:= obj
INC_DIR 		:= include


HEADERS			:= $(INC_DIR)/philosophers_bonus.h
CC				:= clang
CFLAGS			:= -Wall -Werror -Wextra -MMD -MP -g

SRCS			:= \
					main \
					display/args \
					philosophers/death \
					philosophers/init \
					philosophers/start \
					philosophers/stop \
					philosophers/supervisor \
					thread/helpers \
					thread/philo \
					thread/print \
					thread/sleep \
					utils/ft_logger \
					utils/ft_memset \
					utils/ft_put_msg \
					utils/semaphore \
					utils/number \
					utils/thread \
					utils/time


SRCS_FULL 		:= $(addprefix $(SRC_DIR)/, $(addsuffix .c, $(SRCS)))

ALL_SRCS		:= $(SRCS_FULL)
ALL_OBJS	  	:= $(ALL_SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)



all: $(NAME) 



$(NAME): $(ALL_OBJS) $(HEADERS)
	@$(CC) $(CFLAGS) $(ALL_OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	echo "Compilation de $<"
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -I$(INC_DIR) -c $<  $(OPTFLAGS) -o $@

clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME)


re: fclean all

bonus:


.PHONY: all clean fclean re bonus