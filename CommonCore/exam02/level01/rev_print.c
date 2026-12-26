#include <unistd.h>
int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}
int	main(int ac, char **av)
{
	int	index;

	if (ac > 2)
	{
		write(1, "\n", 1);
		return (0);
	}
	index = ft_strlen(av[1]);
	while (index >= 0)
	{
		write(1, &av[1][index], 1);
		index--;
	}
	write(1, "\n", 1);
	return (0);
}
