
#ifndef PARSER_BONUS_H
#define PARSER_BONUS_H

#include "parser.h"

/*parse object bonus*/
t_object	*next_object(t_parser *parser, t_obj_type type);

/* bonus quadric parse*/
int parse_cone(t_parser *parser, t_line *line);
int parse_hyperboloid(t_parser *parser, t_line *line);
int parse_paraboloid(t_parser *parser, t_line *line);

#endif