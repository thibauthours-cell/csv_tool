/*
 * 42 Project, 2026
 * CSV Tool - utils
 * file description:
 *
 */

#include "../include/csv.h"

//Count columns in a line
int ft_count_cols(const char *line)
{
	int count = 0;
	int i = 0;
	if (line == NULL) return (0);
	while (line[i] != '\0') {
		if (line[i] == ',')
			count++;
		i++;
	}
	if (line[i - 1] != ',')
		count++;
	return (count);
}

//Count how many parameters there is in a command line
int ft_count_parameters(const char *input)
{
	int	num = 0;
	int	i = 0;
	int	in_parameter = 0;

	if (input == NULL) return (0);

	while (input[i] != '\0') {
		if (input[i] == '<') {
			if (in_parameter) return (0);	//syntax error
			in_parameter = 1;
		}
		else if (input[i] == '>') {
			if (in_parameter) {
				num++;
				in_parameter = 0;
			}
			else return (0);	//syntax error
		}
		i++;
	}

	if (in_parameter)
		return (0);	//syntax error
	else
		return (num);
}

//Calculate parameter size
int ft_get_parameter_size(const char *input)
{
	int i = 0;
	while (input[i] != '\0') {
		if (input[i] == '>')
			return (i);
		i++;
	}
	return (0);
}

//Extract the command
char *ft_get_command(const char *input)
{
	int	i = 0;
	int	j = 0;
	char	*command;
	int	command_size = 0;

	if (input == NULL) return (NULL);

	//Calculating command size
	while (input[i] != '\0' && input[i] != '<') {
		i++;
		if (input[i] != ' ') command_size++;
	}

	//command malloc
	command = malloc(command_size + 1);
	if (command == NULL) {
		printf("Malloc error in ft_get_command\n");
		return (NULL);
	}

	//copying the command
	i = 0;
	while (input[i] != '\0') {
		if (input[i] == ' ') {
			i++;
			continue;
		}
		else if (input[i] == '<') {
			break;
		}
		command[j] = input[i];
		if (isupper(command[j]))
			command[j] = tolower(command[j]);
		i++; j++;
	}
	command[j] = '\0';
	return (command);
}

//Extract parameters
char **ft_get_parameters(const char *input)
{
	char	**params;
	int	param_count;
	int	param_size;
	int	i = 0;
	int	j = 0;
	int	k = 0;

	if (input == NULL) return (NULL);

	param_count = ft_count_parameters(input);
	if (param_count == 0) return (NULL);

	//Memory allocation for parameters tab
	params = malloc(sizeof(char *) * (param_count + 1));
	if (params == NULL) {
		printf("Malloc error in ft_get_parameters\n");
		return(NULL);
	}

	//Copying each parameters in a tab
	while (input[i] != '\0') {

		if (i > 0 && input[i - 1] == '<') {
			
			//Memory allocation for one parameter
			param_size = ft_get_parameter_size(&input[i]);
			params[j] = malloc(param_size + 10);
			if (params[j] == NULL) {
				printf("Malloc error in ft_get_parameter\n");
				free(params);
				return (NULL);
			}

			//Copying one parameter
			k = 0;
			while (input[i] != '>' && input[i] != '\0') {
				params[j][k] = input[i];
				if (isupper(params[j][k]))
					params[j][k] = tolower(params[j][k]);
				i++;
				k++;
			}
			params[j][k] = '\0';
			j++;
			continue; //skip second i++;
		}
		i++;
	}

	params[j] = NULL;
	return (params);
}

//Return 1 if a str is num
int ft_is_number(const char *str)
{
	int i = 0;
	while (str[i] != '\0') {
		if(!isdigit(str[i])) return (0);
		i++;
	}
	return (1);
}

//Return the str im lowercase
char *ft_str_to_lower(const char *str)
{
	char *low_str;
	int i = 0;
	
	if (str == NULL) return (NULL);

	low_str = malloc(strlen(str) + 1);
	if (low_str == NULL) {
		printf("Malloc error in ft_str_to_lower\n");
		return(NULL);
	}

	while (str[i] != '\0') {
		low_str[i] = str[i];
		if (isupper(low_str[i]))
			low_str[i] = tolower(low_str[i]);
		i++;
	}
	low_str[i] = '\0';
	return (low_str);
}
