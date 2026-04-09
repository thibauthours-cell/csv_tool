/*
 * 42 Project, 2026
 * CSV Tool - sort
 * file description :
 * ft_command_sort :
 * 	- Check if the argument is a number, then check if it corresponds to any header in the CSV
 * 	- Execute ft_csv_sort
 *
 * ft_csv_sort :
 * 	- Bubble sorting lexicographicaly a column
 * 	- At an ID given, compare a cell with it next cell
 * 	- If cell_1 < cell_2, exchanging their rows
 *
 */

#include "../include/csv.h"

void ft_command_sort(t_csv *csv, char *value)
{
	int id;
	
	if (csv == NULL || value == NULL) return;

	if (!ft_is_number(value)) {
		printf("Error: first argument must be a number\n");
		return;
	}

	id = atoi(value);
	if (id < 1 || id > csv->col_count) {
		printf("Error: you nust enter a valid ID of header\n");
		return;
	}

	ft_csv_sort(csv, id);
}

void ft_csv_sort(t_csv *csv, int id)
{
	t_row	*current_row;
	t_cell	*current_cell;
	t_cell	*next_cell;
	char	*temp_value;
	int	i = 1;

	printf("CSV sorted by col %d (%s)\n", id, csv->headers[id - 1]);

	current_row = csv->rows;
	while (current_row->next != NULL) {

		//Getting cells corresponding to ID
		current_cell = current_row->cells;
		next_cell = (current_row->next)->cells;
		i = 1;
		while (i != id) {
			current_cell = current_cell->next;
			next_cell = next_cell->next;
			i++;
		}

		//Exchange the values and restarting the loop if needed
		if (strcmp(current_cell->value, next_cell->value) > 0) {
			current_cell = current_row->cells;
			next_cell = (current_row->next)->cells;
			while (current_cell != NULL && next_cell != NULL) {
				temp_value = current_cell->value;
				current_cell->value = next_cell->value;
				next_cell->value = temp_value;

				current_cell = current_cell->next;
				next_cell = next_cell->next;
				i++;
			}

			current_row = csv->rows;
			continue;
		}

		current_row = current_row->next;
	}
}
