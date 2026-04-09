/*
 * 42 Project, 20226
 * CSV Tool - load
 * file description:
 *
 */

#include "../include/csv.h"

t_csv *ft_csv_load(const char *filename)
{
	t_csv *csv;
	char line[250];

	if (filename == NULL) return NULL;
	FILE *file = fopen(filename, "r");
	if (!file)
	{
		perror("fopen");
		return NULL;
	}
	printf("File loaded\n");
	csv = (t_csv *)malloc(sizeof(t_csv));
	if (csv == NULL) return NULL;

	/*****Data harvesting*****/

	//header
	fgets(line, sizeof(line), file);
	line[strcspn(line, "\r\n")] = '\0';
	ft_load_header(csv, line);
	if (csv->col_count == 0 || csv->headers == NULL) {
		printf("Error: the file is probably empty\n");
		fclose(file);
		free(csv);
		return (NULL);
	}

	//rows
	csv->rows = NULL;
	while (fgets(line, sizeof(line), file)) {
		line[strcspn(line, "\r\n")] = '\0';
		ft_load_row(csv, line, csv->col_count);
	}
	if (csv->rows == NULL) {
		printf("Error: Failed when loading informations\n");
		free(csv); //HEERE FREE EVERYTHING///////////////
		fclose(file);
		return (NULL);	
	}
	else
		printf("Successfully loaded %d lines\n", csv->row_count);
	

	if (fclose(file) == EOF)
		perror("fclose");

	return(csv);
}

void  ft_load_header(t_csv *csv, char *line)
{
	int col_count;
	char *token;
	int i;

	col_count = ft_count_cols(line);
	csv->col_count = col_count;

	csv->headers = malloc(sizeof(char *) * (col_count + 1));
	if (csv->headers == NULL) return;

	token = strtok(line, ",");
	i = 0;
	while (token != NULL && i < col_count) {
		csv->headers[i] = strdup(token);
		i++;
		token = strtok(NULL, ",");
	}
	csv->headers[i] = NULL;

	if (csv->col_count == 0 || csv->headers == NULL) {
		printf("Error: couldn't find any header\n");
		free(csv->headers);
	}
}

//Add a new row
void ft_load_row(t_csv *csv, char *line, int col_count)
{
	t_cell	*cells = NULL;
	char	line_copy[250];
	char	*token;
	int	cell_count = 0;
	t_row	*new_row;
	t_row	*current_row;

	if (csv == NULL || line == NULL) return;

	strncpy(line_copy, line, sizeof(line_copy) - 1);
	line_copy[sizeof(line_copy) - 1] = '\0';

	//Creating cells
	token = strtok(line_copy, ",");
	while (token != NULL) {
		cells = ft_load_cell(cells, token);
		if (cells == NULL) return;
		cell_count++;
		token = strtok(NULL, ",");
	}

	//Checking correspondance with header
	if (col_count != csv->col_count) {
		printf("Error: Header indicating %d values but a line has %d\n", 
				csv->col_count, cell_count);
		ft_free_cells(cells);
		return;
	}
	
	//Creating the new row
	new_row = (t_row *)malloc(sizeof(t_row));
	if (new_row == NULL) {
		ft_free_cells(cells);
		return;
	}
	new_row->cells = cells;
	new_row->next = NULL;
	
	//Adding it to the tab
	if (csv->rows == NULL) {
		csv->rows = new_row;
		csv->row_count = 1;
		return;
	}
	else {
		current_row = csv->rows;
		while (current_row->next != NULL)
			current_row = current_row->next;
		current_row->next = new_row;
		csv->row_count++;
	}
}

//Add a new cell
t_cell * ft_load_cell(t_cell *first_cell, char *value)
{
	t_cell *new_cell;
	t_cell *current_cell;

	if (value == NULL) return NULL;

	//Creating new cell
	new_cell = (t_cell *)malloc(sizeof(t_cell));
	if (new_cell == NULL) return NULL;
	new_cell->value = strdup(value);
	new_cell->next = NULL;

	//Adding the cell to the end of the list
	if (first_cell == NULL) {
		return (new_cell);
	}
       	else {
		current_cell = first_cell;
		while (current_cell->next != NULL)
			current_cell = current_cell->next;
		current_cell->next = new_cell;
	}
	return (first_cell);
}
