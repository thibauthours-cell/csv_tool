/*
 * 42 Project, 2026
 * CSV Tool - show
 * file description:
 *
 */

#include "../include/csv.h"

void ft_csv_print_headers(t_csv *csv)
{
	int i = 0;

	if (csv == NULL) return;

	if(csv->headers == NULL || csv->col_count == 0) {
		printf("This CSV has no header\n");
		return;
	}

	while (csv->headers[i] != NULL && i < csv->col_count) {
		printf("[%d] %s\n", i + 1, csv->headers[i]);
		i++;
	}
}

void ft_csv_show(t_csv *csv)
{
	t_row	*current_row;
	t_cell	*current_cell;
	int i = 0;

	if (csv == NULL || csv->headers == NULL || csv->col_count == 0
			|| csv->rows == NULL || csv->row_count == 0) {
		printf("Error with csv format\n");
		return;
	}
	
	//Printing headers
	while (csv->headers[i] != NULL && i < csv->col_count) {
		printf(" %s		|", csv->headers[i]);
		i++;
	}
	printf("\n");

	//Printing rows
	current_row = csv->rows;
	while (current_row != NULL) {
		current_cell = current_row->cells;
		while (current_cell != NULL) {
			if (strlen(current_cell->value) < 7)
				printf(" %s		|", current_cell->value);
			else
				printf(" %s	|", current_cell->value);
			current_cell = current_cell->next;
		}
		printf("\n");
		current_row = current_row->next;
	}
}

void ft_csv_interactive(t_csv *csv)
{
	char	*input = malloc(250);
	char	*command;
	char	**parameters;
	int	param_count;

	while (1) {
		command = NULL;
		parameters = NULL;

		printf("> ");
		if ((fgets(input, 250, stdin) == NULL)) {
			free(input);
			break;
		}

		//Delete \n
		input[strcspn(input, "\n")] = 0;

		//Quit
		if (strcmp(input, "quit") == 0 || strcmp(input, "exit") == 0) {
			printf("Goodbye !\n");
			free(input);
			break;
		}

		//Check is there is a valid input
		if (strlen(input) == 0) {
			continue;
		}

		//Extract the command
		command = ft_get_command(input);
		if (command == NULL || strlen(command) == 0) {
			continue;
		}

		//Extract parameters
		parameters = ft_get_parameters(input);
		param_count = ft_count_parameters(input);
	
		//Executing command
		if (strcmp(command, "headers") == 0) {
			ft_csv_print_headers(csv);
		}

		else if (strcmp(command, "show") == 0) {
			ft_csv_show(csv);
		}

		else if (strcmp(command, "filter") == 0 && param_count == 2) {
			ft_command_filter(csv, parameters[0], parameters[1]);
		}

		else if (strcmp(command, "sort") == 0 && param_count == 1) {
			ft_command_sort(csv, parameters[0]);
		}

		else if (strcmp(command, "export") == 0 && param_count == 1) {
			ft_command_export(csv, parameters[0]);
		}

		else if (strcmp(command, "help") == 0) {
			ft_command_help();
		}

		else {
			printf("Error: unrecognized command. 'help' to see available commands.\n");
		}


		free(command);
		ft_free_parameters(parameters);
	}
	
}

void ft_command_help(void)
{
	printf("Available commands:\n");
	printf("'headers': show each header and id\n");
	printf("'show': print the csv\n");
	printf("'filter <id> <value>': show each line where the column (id) is equal to the value\n");
	printf("'sort <id>': lexicographicaly sort the csv at the column given\n");
	printf("'export <file.csv>': export the csv\n");
}
