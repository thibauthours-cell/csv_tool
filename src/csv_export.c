/*
 * 42 Project, 2026
 * CSV Tool - Export
 * file description :
 *
 */

#include "../include/csv.h"

void ft_command_export(t_csv *csv, char *file_name)
{
	if (csv == NULL || file_name == NULL) return;

	if (strlen(file_name) > 4 && file_name[strlen(file_name) - 1] == 'v' 
			&& file_name[strlen(file_name) - 2] == 's'  
			&& file_name[strlen(file_name) - 3] == 'c' 
			&& file_name[strlen(file_name) - 4] == '.') {
		ft_csv_export(csv, file_name);
	}
	else {
		printf("Error: this must be a .csv file\n");
	}
}

void ft_csv_export(t_csv *csv, char *file_name)
{
	int	i = 0;
	t_row	*current_row;
	t_cell	*current_cell;
	int	line_count = 0;

	FILE *file = fopen(file_name, "w");
	if (!file) {
		perror("fopen");
		return;
	}

	//headers
	while (csv->headers[i] != NULL) {
		fprintf(file, "%s", csv->headers[i]);
		if (csv->headers[i + 1] != NULL)
			fprintf(file, ",");
		i++;
	}
	fprintf(file, "\n");

	//lines
	current_row = csv->rows;
	while (current_row != NULL) {
		current_cell = current_row->cells;
		while (current_cell != NULL) {
			fprintf(file, "%s", current_cell->value);
			if (current_cell->next != NULL)
				fprintf(file, ",");
			current_cell = current_cell->next;
		}
		fprintf(file, "\n");
		line_count++;
		current_row = current_row->next;
	}

	printf("%d lines exported in %s\n", line_count, file_name);
	
	if (fclose(file) == EOF)
		perror("fclose");
}
