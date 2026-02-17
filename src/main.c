#include "ft_nm.h"

int	main(int argc, char **argv)
{
	int	i;
	int	has_error;
	int	print_name;

	has_error = 0;
	if (argc == 1)
		return (ft_nm_run("a.out", 0));
	i = 1;
	while (i < argc)
	{
		print_name = (argc > 2);
		if (ft_nm_run(argv[i], print_name) != FT_NM_OK)
			has_error = 1;
		i++;
	}
	return (has_error);
}
