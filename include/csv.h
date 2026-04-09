/*
 * 42 Project, 2026
 * CSV tool - header
 * file description:
 * header vor csv tool project
 */

#ifndef CSV_H
#define CSV_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//CSV Structure
typedef struct s_cell	//Cell
{
	char		*value;
	struct s_cell	*next;
} t_cell;

typedef struct s_row	//Row
{
	t_cell		*cells;
	struct s_row	*next;
} t_row;

typedef struct s_csv	//Full CSV
{
	char 	**headers;
	int	col_count;
	t_row	*rows;
	int	row_count;
} t_csv;

//Load CSV
t_csv	*ft_csv_load(const char *filename);
void	ft_load_header(t_csv *csv, char *line);
void	ft_load_row(t_csv *csv, char *line, int col_count);
t_cell	*ft_load_cell(t_cell *firs_cell, char *value);

//Free CSV
void	ft_free_cells(t_cell *cells);
void	ft_free_rows(t_row *rows);
void	ft_free_csv(t_csv *csv);
void	ft_free_parameters(char **parameters);

//Show CSV
void	ft_csv_print_headers(t_csv *csv);
void	ft_csv_show(t_csv *csv);
void	ft_csv_interactive(t_csv *csv);

//Manipulate CSV
void	ft_csv_filter(t_csv *csv, int id, char *value);
void	ft_csv_sort(t_csv *csv, int id);

//Export CSV
void	ft_csv_export(t_csv *csv, char *file_name);

//Commands
void	ft_command_filter(t_csv *csv, char *col_index, char *value);
void	ft_command_sort(t_csv *csv, char *value);
void 	ft_command_export(t_csv *csv, char *file_name);
void	ft_command_help(void);

//Util functions
int	ft_count_cols(const char *line);
int	ft_count_parameters(const char *input);
int	ft_get_parameter_size(const char *input);
char	*ft_get_command(const char *input);
char	**ft_get_parameters(const char *input);
int	ft_is_number(const char *str);
char	*ft_str_to_lower(const char *str);

#endif
