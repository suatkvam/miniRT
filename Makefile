NAME = miniRT

OBJ_DIR = obj

LIBFT_DIR = lib/libft
MLX_DIR = lib/mlx
GC_DIR = lib/garbage_collector

MLX_CDN_URL = https://cdn.intra.42.fr/document/document/46469/minilibx-linux.tgz
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz

LIBFT_LIB = $(LIBFT_DIR)/libft.a
LIBFT_FLAGS = -L$(LIBFT_DIR) -lft

GC_LIB = $(GC_DIR)/garbage_collecter.a
GC_FLAGS = -L$(GC_DIR) -lgarbage_collecter

CC = cc
CFLAGS = -Wall -Wextra -Werror
INCLUDE_FLAGS = -I./includes -I./lib/libft -I./lib/garbage_collector -I./lib/mlx \
                -I./lexer -I./parser -I./math -I./engine -I./render
CFLAGS += $(INCLUDE_FLAGS)

RM = rm -f

LEXER_SRCS		=	lexer.c \
					tokenize.c
PARSER_SRCS		=	parser.c \
					dispatch.c \
					parse_scene.c \
					parse_objects.c \
					parse_utils.c
MATH_SRCS		=	vec3.c \
					vec3_utils.c \
					matrix.c \
					matrix2.c \
					ray.c
ENGINE_SRCS		=	engine.c \
					intersect.c \
					lighting.c \
					shadow.c
RENDER_SRCS		=	render.c \
					window.c

SRCS =	main.c \
		$(addprefix lexer/, $(LEXER_SRCS)) \
		$(addprefix parser/, $(PARSER_SRCS)) \
		$(addprefix math/, $(MATH_SRCS)) \
		$(addprefix engine/, $(ENGINE_SRCS)) \
		$(addprefix render/, $(RENDER_SRCS))

OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

BONUS_PARSER_SRCS	=	dispatch_bonus.c \
						parse_objects_bonus.c
BONUS_ENGINE_SRCS	=	intersect_bonus.c \
						lighting_bonus.c \
						texture_bonus.c
BONUS_RENDER_SRCS	=	thread_bonus.c

BONUS_SRCS =	main.c \
				$(addprefix lexer/, $(LEXER_SRCS)) \
				$(filter-out parser/dispatch.c parser/parse_objects.c, \
					$(addprefix parser/, $(PARSER_SRCS))) \
				$(addprefix parser/, $(BONUS_PARSER_SRCS)) \
				$(addprefix math/, $(MATH_SRCS)) \
				$(filter-out engine/intersect.c engine/lighting.c, \
					$(addprefix engine/, $(ENGINE_SRCS))) \
				$(addprefix engine/, $(BONUS_ENGINE_SRCS)) \
				$(filter-out render/render.c, \
					$(addprefix render/, $(RENDER_SRCS))) \
				$(addprefix render/, $(BONUS_RENDER_SRCS))

BONUS_OBJS = $(addprefix $(OBJ_DIR)/, $(BONUS_SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT_LIB) $(GC_LIB) $(MLX_LIB)
	@echo "Linking $(NAME)..."
	@$(CC) $(OBJS) $(LIBFT_FLAGS) $(GC_FLAGS) $(MLX_FLAGS) -o $(NAME)
	@echo "\033[32mSuccessfully built $(NAME)!\033[0m"

bonus: $(BONUS_OBJS) $(LIBFT_LIB) $(GC_LIB) $(MLX_LIB)
	@echo "Linking $(NAME) with bonus..."
	@$(CC) $(BONUS_OBJS) $(LIBFT_FLAGS) $(GC_FLAGS) $(MLX_FLAGS) -pthread -o $(NAME)
	@echo "\033[32mSuccessfully built $(NAME) with bonus!\033[0m"

$(OBJ_DIR)/%.o: %.c $(LIBFT_LIB) $(GC_LIB) $(MLX_LIB)
	@mkdir -p $(@D)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT_LIB):
	@echo "Building libft..."
	@make -s -C $(LIBFT_DIR)

$(GC_LIB):
	@echo "Building gc..."
	@make -s -C $(GC_DIR)

$(MLX_LIB):
	@if [ ! -d "$(MLX_DIR)" ]; then \
		echo "MiniLibX not found. Trying to download..."; \
		if curl -sL "$(MLX_CDN_URL)" -o minilibx-linux.tgz 2>/dev/null || \
		   wget -q "$(MLX_CDN_URL)" -O minilibx-linux.tgz 2>/dev/null; then \
			echo "Download succeeded. Extracting..."; \
			mkdir -p $(MLX_DIR); \
			tar -xzf minilibx-linux.tgz -C $(MLX_DIR) --strip-components=1; \
			$(RM) minilibx-linux.tgz; \
			echo "Extraction succeeded."; \
		else \
			echo ""; \
			echo "\033[31mDownload failed.\033[0m"; \
			echo ""; \
			echo "Please download manually:"; \
			echo "  $(MLX_CDN_URL)"; \
			echo "Place minilibx-linux.tgz in this directory and run make again."; \
			echo ""; \
			exit 1; \
		fi; \
	fi
	@echo "Building MiniLibX..."
	@make -s -C $(MLX_DIR)

clean:
	@if [ -d "$(LIBFT_DIR)" ]; then make -s -C $(LIBFT_DIR) clean; fi
	@if [ -d "$(GC_DIR)" ]; then make -s -C $(GC_DIR) clean; fi
	@if [ -d "$(MLX_DIR)" ]; then make -s -C $(MLX_DIR) clean; fi
	@$(RM) -r $(OBJ_DIR)
	@echo "Cleaned object files."

fclean: clean
	@if [ -d "$(LIBFT_DIR)" ]; then make -s -C $(LIBFT_DIR) fclean; fi
	@if [ -d "$(GC_DIR)" ]; then make -s -C $(GC_DIR) fclean; fi
	@$(RM) $(NAME)
	@echo "Removed binary: $(NAME)."

re: fclean all

distclean: fclean
	@$(RM) -r $(MLX_DIR)
	@echo "Removed MiniLibX directory."

.PHONY: all bonus clean fclean re distclean
