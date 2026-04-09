/*
 * 42 Project, 2026
 * CSV Tool, filter
 * File description :
 * ft_command_filter :
 * 	- Check if the id is a number, then check if it's existing in the csv
 * 	- Execute ft_csv_filter
 *
 * ft_csv_filter :
 * 	- Browse the csv and check if the cell value (put to lower) of the right column matchs
 * 	- If this is matching, print the row
 */

#include "../include/csv.h"

void ft_command_filter(t_csv *csv, char *col_index, char *value)
{
	int index; 

	if (csv == NULL || col_index == NULL || value == NULL) return;

	if (!ft_is_number(col_index)) {
		printf("Error: first argument must be a number\n");
		return;
	}

	index = atoi(col_index);

	if (index < 1 || index > csv->col_count) {
		printf("Error: you must enter a valid ID of header\n");
		return;
	}

	ft_csv_filter(csv, index, value);
}

void ft_csv_filter(t_csv *csv, int id, char *value)
{
	t_row *current_row;
	t_cell *current_cell;
	char *cell_value;
	int i;
	int count = 0;

	if (csv->headers[id - 1]) 
		printf("Column '%s' filtred by '%s':\n", csv->headers[id - 1], value);

	current_row = csv->rows;
	while (current_row != NULL) {
		i = 1;
		current_cell = current_row->cells;
		while (i != id) {
			current_cell = current_cell->next;
			i++;
		}
		cell_value = ft_str_to_lower(current_cell->value);
		if (cell_value == NULL) return;
		if (strcmp(cell_value, value) == 0) {
			count++;
			current_cell = current_row->cells;
			while (current_cell != NULL) {
				if (strlen(current_cell->value) < 7)
					printf(" %s		|", current_cell->value);
				else
					printf(" %s	|", current_cell->value);
				current_cell = current_cell->next;
			}
			printf("\n");
		}
		current_row = current_row->next;
		free(cell_value);
	}

	printf("%d rows with the filtered value\n\n", count);
}
