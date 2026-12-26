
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
	int	iup;
	int	ilo;
	int	index;
	int	i;

	if (ac != 2)
	{
		write(1, "\n", 1);
		return(0);
	}
	iup = 0;
	ilo = 0;
	index = 0;
	i = 0;
	while(av[1][i])
	{
		if (upper(av[1][i]) < 0 && lower(av[1][i]) < 0)
			write(1, &av[1][i], 1);
		else
		{
			if (av[1][i] == 'z' || av[1][i] == 'Z')
				av[1][i] -= 25;
			else
				av[1][i] += 1;
			write(1, &av[1][i], 1);
		}
		i++;
	}
	write(1, "\n", 1);
	return (0);
}
