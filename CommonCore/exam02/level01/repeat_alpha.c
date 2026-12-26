#include <unistd.h>
int	lower(char c)
{
	char	*alph = "abcdefghijklmnopqrstuvwxyz";
	int	i;

	i = 0;
	while (alph[i])
	{
		if (alph[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

int	upper(char c)
{
	char	*a;
	int	i;

	a = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	i = 0;
	while (a[i])
	{
		if (a[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

int	main(int ac, char **av)
{

	int	i;
	int	count;
	int	countl;
	int	countu;
	if (ac != 2)
	{
		write(1, "\n", 1);
		return (0);
	}

	i = 0;
	count = 0;
	countu = 0;
	countl = 0;
	while (av[1][i])
	{
		if (upper(av[1][i]) < 0 && lower(av[1][i]) < 0)
			write(1, &av[1][i], 1);
		else
		{
			countl = lower(av[1][i]);
			countu = upper(av[1][i]);
			if (countl > countu)
				count = countl;
			else
				count = countu;
			while (count >= 0)
			{
				write(1, &av[1][i], 1);
				count--;
			}
			count = 0;
			countl = 0;
			countu = 0;
		}
		i++;
	}
	write(1, "\n", 1);
}
