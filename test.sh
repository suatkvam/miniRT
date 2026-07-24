#!/bin/sh
cc -Wall -Wextra -Werror -I./includes -I./math -o miniRT_test main.c math/vec_ops_1.c math/vec_ops2.c -lm && ./miniRT_test
