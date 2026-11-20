NAME = miniRT

OBJ_DIR = obj
BONUS_OBJ_DIR = obj_bonus

LIBFT_DIR = lib/libft
MLX_DIR = mlx
GC_DIR = lib/garbage_collector

MLX_CDN_URL = https://cdn.intra.42.fr/document/document/51852/minilibx-linux.tgz
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz

LIBFT_LIB = $(LIBFT_DIR)/libft.a
LIBFT_FLAGS = -L$(LIBFT_DIR) -lft

GC_LIB = $(GC_DIR)/garbage_collector.a
GC_FLAGS = $(GC_DIR)/garbage_collector.a

MATH_DIR = math
MATH_LIB = $(MATH_DIR)/libmath3d.a
MATH_FLAGS = -L$(MATH_DIR) -lmath3d

CC = cc

# Do not drop -std=gnu17. MiniLibX predates C23, where "int (*)()" changed
# meaning from "any signature" to "int (*)(void)". Without it every
# mlx_hook() call fails under -Werror and the build breaks. Removing this
# has already broken the build twice.
CFLAGS = -Wall -Wextra -Werror -std=gnu17
INCLUDE_FLAGS = -I./includes -I./lib/libft -I./lib/garbage_collector -I./mlx \
                -I./math -I./engine -I./render -I./lexer -I./parser -I./events
CFLAGS += $(INCLUDE_FLAGS) -MMD -MP

RM = rm -f

# Bonus objects are built with the bonus type header forced in first.
# types_bonus.h defines TYPES_H, so the regular types.h is skipped.
BONUS_CFLAGS = $(CFLAGS) -include types_bonus.h -pthread -O2
LEXER_SRCS		=	lexer.c \
					tokenize.c

PARSER_SRCS		=	parser.c \
					dispatch.c \
					parse_scene.c \
					parse_objects.c \
					parse_utils.c \
					parse_values.c

ENGINE_SRCS		=	camera.c \
					generate_ray.c \
					cylinder_normal.c \
					intersect_sphere.c \
					intersect_plane.c \
					intersect_cylinder.c \
					intersect_cylinder_utils.c \
					cylinder_caps.c \
					intersect.c \
					ambient_lighting.c \
					diffuse_lighting.c \
					lighting.c \
					ray.c \
					shadow.c

RENDER_SRCS		=	render.c \
					window.c

EVENTS_SRCS		=	events.c

SRCS =	main.c \
		$(addprefix lexer/, $(LEXER_SRCS)) \
		$(addprefix parser/, $(PARSER_SRCS)) \
		$(addprefix engine/, $(ENGINE_SRCS)) \
		$(addprefix render/, $(RENDER_SRCS)) \
		$(addprefix events/, $(EVENTS_SRCS))

OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

BONUS_ENGINE_SRCS	=	camera_bonus.c \
						checker_bonus.c \
						intersect_bonus.c \
						lighting_bonus.c \
						specular_lighting_bonus.c \
						texture_bonus.c \
						quadrics_bonus.c \
						quadric_shapes_bonus.c \
						wrap_quadrics_bonus.c \
						shadow_bonus.c \
						object_bonus.c
BONUS_RENDER_SRCS	=	thread_bonus.c \
						render_bonus.c \
						view_bonus.c \
						help_bonus.c \
						font_bonus.c \
						selection_bonus.c
BONUS_EVENTS_SRCS	=	events_bonus.c \
						input_bonus.c \
						loop_bonus.c \
						camera_turn_bonus.c \
						object_move_bonus.c \
						keys_bonus.c
BONUS_PARSER_SRCS	=	dispatch_bonus.c \
						parse_objects_bonus.c \
						parse_quadrics_bonus.c
BONUS_SRCS =	main_bonus.c \
				$(addprefix lexer/, $(LEXER_SRCS)) \
				$(filter-out parser/dispatch.c parser/parse_objects.c, \
				$(addprefix parser/, $(PARSER_SRCS))) \
				$(addprefix parser/, $(BONUS_PARSER_SRCS)) \
				$(filter-out engine/lighting.c engine/intersect.c engine/shadow.c, \
				$(addprefix engine/, $(ENGINE_SRCS))) \
				$(addprefix engine/, $(BONUS_ENGINE_SRCS)) \
				$(addprefix render/, $(RENDER_SRCS)) \
				$(addprefix render/, $(BONUS_RENDER_SRCS)) \
				$(addprefix events/, $(BONUS_EVENTS_SRCS))

BONUS_OBJS = $(addprefix $(BONUS_OBJ_DIR)/, $(BONUS_SRCS:.c=.o))

MAND_STAMP = $(OBJ_DIR)/.linked
BONUS_STAMP = $(BONUS_OBJ_DIR)/.linked

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT_LIB) $(GC_LIB) $(MLX_LIB) $(MATH_LIB) $(MAND_STAMP)
	@echo "Linking $(NAME)..."
	@$(CC) $(OBJS) $(LIBFT_FLAGS) $(GC_FLAGS) $(MLX_FLAGS) $(MATH_FLAGS) -o $(NAME)
	@$(RM) $(BONUS_STAMP)
	@echo "\033[32mSuccessfully built $(NAME)!\033[0m"

$(MAND_STAMP):
	@mkdir -p $(@D)
	@touch $@

bonus: $(BONUS_STAMP)

$(BONUS_STAMP): $(BONUS_OBJS) $(LIBFT_LIB) $(GC_LIB) $(MLX_LIB) $(MATH_LIB)
	@echo "Linking $(NAME) with bonus..."
	@$(CC) $(BONUS_OBJS) $(LIBFT_FLAGS) $(GC_FLAGS) $(MATH_FLAGS) $(MLX_FLAGS) -pthread -o $(NAME)
	@$(RM) $(MAND_STAMP)
	@touch $@
	@echo "\033[32mSuccessfully built $(NAME) with bonus!\033[0m"

$(OBJ_DIR)/%.o: %.c $(LIBFT_LIB) $(GC_LIB) $(MATH_LIB) $(MLX_LIB)
	@mkdir -p $(@D)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

$(BONUS_OBJ_DIR)/%.o: %.c $(LIBFT_LIB) $(GC_LIB) $(MATH_LIB) $(MLX_LIB)
	@mkdir -p $(@D)
	@echo "Compiling (bonus) $<..."
	@$(CC) $(BONUS_CFLAGS) -c $< -o $@

$(LIBFT_LIB):
	@echo "Building libft..."
	@make -s -C $(LIBFT_DIR)

$(GC_LIB):
	@echo "Building gc..."
	@make -s -C $(GC_DIR)

$(MATH_LIB):
	@echo "Building mathlib..."
	@make -s -C $(MATH_DIR)

$(MLX_LIB):
	@if [ ! -f "$(MLX_DIR)/Makefile" ]; then \
		if [ ! -f minilibx-linux.tgz ]; then \
			echo "MiniLibX not found. Trying to download..."; \
			curl -fsSL "$(MLX_CDN_URL)" -o minilibx-linux.tgz 2>/dev/null || \
			wget -q "$(MLX_CDN_URL)" -O minilibx-linux.tgz 2>/dev/null || \
			$(RM) minilibx-linux.tgz; \
		fi; \
		if [ -f minilibx-linux.tgz ] && gzip -t minilibx-linux.tgz 2>/dev/null; then \
			mkdir -p $(MLX_DIR); \
			tar -xzf minilibx-linux.tgz -C $(MLX_DIR) --strip-components=1 \
				&& $(RM) minilibx-linux.tgz && echo "Extraction succeeded."; \
		fi; \
		if [ ! -f "$(MLX_DIR)/Makefile" ]; then \
			$(RM) minilibx-linux.tgz; \
			$(RM) -r $(MLX_DIR); \
			echo ""; \
			echo "\033[31mMiniLibX download failed.\033[0m"; \
			echo "Please download manually:"; \
			echo "  $(MLX_CDN_URL)"; \
			echo "Place minilibx-linux.tgz in this directory and run make again."; \
			echo ""; \
			exit 1; \
		fi; \
	fi
	@echo "Building MiniLibX..."
	@make -s -C $(MLX_DIR) CC="$(CC) -std=gnu17"

clean:
	@if [ -d "$(LIBFT_DIR)" ]; then make -s -C $(LIBFT_DIR) clean; fi
	@if [ -d "$(GC_DIR)" ]; then make -s -C $(GC_DIR) clean; fi
	@if [ -f "$(MLX_DIR)/Makefile" ]; then make -s -C $(MLX_DIR) clean >/dev/null 2>&1; fi
	@if [ -d "$(MATH_DIR)" ]; then make -s -C $(MATH_DIR) clean; fi
	@$(RM) -r $(OBJ_DIR) $(BONUS_OBJ_DIR)
	@echo "Cleaned object files."

fclean: clean
	@if [ -d "$(LIBFT_DIR)" ]; then make -s -C $(LIBFT_DIR) fclean; fi
	@if [ -d "$(GC_DIR)" ]; then make -s -C $(GC_DIR) fclean; fi
	@if [ -d "$(MATH_DIR)" ]; then make -s -C $(MATH_DIR) fclean; fi
	@$(RM) $(NAME) $(MAND_STAMP) $(BONUS_STAMP)
	@echo "Removed binary: $(NAME)."

re: fclean all

distclean: fclean
	@$(RM) -r $(MLX_DIR)
	@echo "Removed MiniLibX directory."

-include $(OBJS:.o=.d) $(BONUS_OBJS:.o=.d)

.PHONY: all bonus clean fclean re distclean