NAME            =   cub3D
BONUS_NAME      =   cub3D_bonus

CC              =   cc
CFLAGS          =   -Wall -Werror -Wextra -Ilibft -MMD -MP #-fsanitize=address -g3
LDFLAGS         =   -lmlx -lX11 -lXext -lm -Llibft -lft

MANDA_SRC_DIR   =   mandatory/src
BONUS_SRC_DIR   =   bonus/src

MANDA_BUILD_DIR =   mandatory/build
BONUS_BUILD_DIR =   bonus/build

MNDATORY_INC    =   mandatory/include
BONUS_INC       =   bonus/include

MANDATORY_FILES	=	main.c movement.c raycaster.c rotation.c \
                    events/key_press.c events/key_release.c \
                    math/deg_to_rad.c math/normalize_angle.c math/vec2.c \
                    parsing/check_surronded.c parsing/linked_list.c parsing/map_parsing.c \
                    parsing/parse_the_data.c parsing/parse_the_file.c parsing/parsing_utils.c parsing/utils.c \
                    renderer/draw_vertical_line.c renderer/draw.c renderer/init.c renderer/render.c \
                    utils/cleanup.c utils/error.c utils/ft_rgb.c utils/get_pixel_color.c utils/load_texture.c utils/plot_pixel.c

BONUS_FILES		=	parsing/parse_the_file.c parsing/parsing_utils.c parsing/utils.c \
                    parsing/door_list.c parsing/parse_the_data.c parsing/map_parsing.c \
                    parsing/linked_list.c rotation.c utils/cleanup.c utils/ft_rgb.c \
                    utils/get_pixel_color.c utils/plot_pixel.c utils/error.c \
                    utils/load_texture.c events/mouse.c events/key_release.c \
                    events/key_press.c main.c renderer/render.c \
                    renderer/render_weapon.c renderer/draw1.c parsing/check_surronded.c \
                    renderer/render_mini_map.c renderer/draw_vertical_line.c \
                    renderer/mini_map_utils.c renderer/draw.c renderer/render_doors.c \
                    renderer/init.c movement.c raycaster.c math/normalize_angle.c \
                    math/deg_to_rad.c math/vec2.c

MANDATORY_SRC   =   $(patsubst %, $(MANDA_SRC_DIR)/%, $(MANDATORY_FILES))
BONUS_SRC       =   $(patsubst %, $(BONUS_SRC_DIR)/%, $(BONUS_FILES))
MANDATORY_OBJ   =   $(MANDATORY_SRC:$(MANDA_SRC_DIR)/%.c=$(MANDA_BUILD_DIR)/%.o)
BONUS_OBJ       =   $(BONUS_SRC:$(BONUS_SRC_DIR)/%.c=$(BONUS_BUILD_DIR)/%.o)
MANDATORY_DEP   =   $(MANDATORY_OBJ:.o=.d)
BONUS_DEP       =   $(BONUS_OBJ:.o=.d)

RM              =   rm -rf

all: $(NAME)

$(MANDA_BUILD_DIR)/%.o: $(MANDA_SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(MNDATORY_INC) -c $< -o $@

$(BONUS_BUILD_DIR)/%.o: $(BONUS_SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(BONUS_INC) -c $< -o $@

$(NAME): $(MANDATORY_OBJ)
	@make -C libft all
	$(CC) $(CFLAGS) -I$(MNDATORY_INC) $(MANDATORY_OBJ) -o $(NAME) $(LDFLAGS)

-include $(MANDATORY_DEP)
-include $(BONUS_DEP)

clean:
	@make -C libft clean
	$(RM) $(MANDA_BUILD_DIR) $(BONUS_BUILD_DIR)

fclean: clean
	@make -C libft fclean
	$(RM) $(NAME) $(BONUS_NAME)

bonus: $(BONUS_OBJ)
	@make -C libft all
	$(CC) $(CFLAGS) -I$(BONUS_INC) $(BONUS_OBJ) -o $(BONUS_NAME) $(LDFLAGS)

re: fclean all
re_bonus: fclean bonus

.PHONY: all clean fclean re bonus
.SECONDARY: $(MANDATORY_OBJ) $(BONUS_OBJ)
