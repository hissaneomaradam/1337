#include <unistd.h>

int	lower(char c)
{
	char	*alph = "abcdefghijklmnopqrstuvwxyz";
	int	i;

	i = 0;
	while (alph[i])
	{
		if (alph[i] == c)
			return (alph[25 - i]);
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
			return (a[25 - i]);
		i++;
	}
	return (-1);
}

int	main(int ac, char **av)
{
	int	i;
	int	l;
	int	u;

	if (ac != 2)
	{
		write(1, "\n", 1);
		return(0);
	}
	i = 0;
	while (av[1][i])
	{
		u = upper(av[1][i]);
		l = lower(av[1][i]);
		if (u > l)
			av[1][i] = u;
		else if (l > u)
			av[1][i] = l;
		write(1, &av[1][i], 1);
		i++;
	}
	write(1, "\n", 1);
	return (0);
}
