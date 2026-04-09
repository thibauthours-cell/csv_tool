/*
 * 42 Project, 2026
 * CSV tool - main
 * file description
 *
 */

#include "../include/csv.h"

int main(int argc, char **argv)
{
	t_csv *csv;

	if (argc < 2)
	{
		printf("Usage: %s <csv_file>\n", argv[0]);
		return (1);
	}

	printf("loading csv\n");
	csv = ft_csv_load(argv[1]);
	
	if (csv == NULL)
		return (1);

	//Launch interactive loop
	ft_csv_interactive(csv);

	ft_free_csv(csv);
	return (0);
}
