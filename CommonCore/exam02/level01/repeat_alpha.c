#include <unistd.h>
int	not_alphalower(char av)
{
	if (av >= 'a' && av <= 'z')
		return (0);
	return (1);
}
int	main(int ac, char **av)
{

	int	index;
	int	i;
	int	j;
	if (ac != 2)
	{
		write(1, "\n", 1);
		return (0);
	}

	char *arr= "abcdefghijklmnopqrstuvwxyz";

	i = 0;
	index = 0;
	while (av[1][i])
	{
		if (not_alphalower(av[1][i]))
			write(1, &av[1][i], 1);
		else
		{
			j = 0;
			while (arr[j])
			{
				if (av[1][i] == arr[j])
				{
					index = j;
					while (index >= 0)
					{
						write(1, &av[1][i], 1);
						index--;
					}
				}
				j++;
			}
		}
		i++;
	}
}
