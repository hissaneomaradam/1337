#include <unistd.h>

int	main(int ac, char **av)
{
	av++;
	int	i;
	if (ac != 2)
	{
		write (1, "\n", 1);
		return (0);
	}
	else
	{
		i = 0;
		while ((*av)[i])
		{
			if (((*av)[i] >= 9 && (*av)[i] <= 13) || (*av)[i] == ' ')
				i++;
			else
			{
				write(1, &(*av)[i], 1);
				i++;
			}
		}
		write(1, "\n", 1);
	}
	return (0);
}
