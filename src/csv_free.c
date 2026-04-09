/*
 * 42 Project, 2026
 * CSV Tool - free
 * file description:
 *
 */

#include "../include/csv.h"

void ft_free_cells(t_cell *cells)
{
	t_cell *current;
	t_cell *next;

	if (cells == NULL) return;

	current = cells;
	while (current != NULL) {
		next = current->next;
		free(current->value);
		free(current);
		current = next;
	}
}

void ft_free_rows(t_row *rows)
{
	t_row *current;
	t_row *next;

	if (rows == NULL) return;

	current = rows;
	while (current != NULL) {
		next = current->next;
		ft_free_cells(current->cells);
		free(current);
		current = next;
	}
}

void ft_free_csv(t_csv *csv)
{
	int i;

	if (csv == NULL) return;

	i = 0;
	while (i < csv->col_count) {
		free(csv->headers[i]);
		i++;
	}
	free(csv->headers);

	ft_free_rows(csv->rows);
	free(csv);
}

void ft_free_parameters(char **parameters)
{
	int i = 0;

	if (parameters == NULL) return;

	while (parameters[i] != NULL) {
		free(parameters[i]);
		i++;
	}
	free(parameters);
}
