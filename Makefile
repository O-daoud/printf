NAME = libftprintf.a

CC = cc
CFLAGS = -Wall -Werror -Wextra -I. -Ilibft
AR = ar
ARFLAGS = rcs
RM = rm -f

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

MANDATORY_SRCS = ft_printf.c \
	ft_putnbr_base.c \
	ft_putptr.c

BONUS_SRCS = ft_printf_bonus.c \
	parsing_handler_bonus.c \
	printf_utils_bonus.c \
	buffer_handler_bonus.c \
	render_handler_bonus.c \
	render_char_bonus.c \
	render_string_bonus.c \
	render_int_numbers_bonus.c

MANDATORY_OBJS = $(MANDATORY_SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)
ALL_OBJS = $(MANDATORY_OBJS) $(BONUS_OBJS)

all: $(NAME)

$(NAME): $(LIBFT) $(MANDATORY_OBJS)
	cp $(LIBFT) $(NAME)
	$(AR) $(ARFLAGS) $(NAME) $(MANDATORY_OBJS)

bonus: $(LIBFT) $(BONUS_OBJS)
	$(RM) $(NAME)
	cp $(LIBFT) $(NAME)
	$(AR) $(ARFLAGS) $(NAME) $(BONUS_OBJS)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MANDATORY_OBJS): %.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

$(BONUS_OBJS): %.o: %.c ft_printf_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(RM) $(ALL_OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(RM) $(NAME)

re: fclean all

rebonus: fclean bonus

.PHONY: all bonus clean fclean re rebonus
