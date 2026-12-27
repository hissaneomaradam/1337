#include <unistd.h>

int	ft_atoi(const char *str)
{
	int	res;
	int	sign;

	sign = 1;
	res = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		if (res >(2147483647 - (*str - '0')) / 10)
		{
			if (sign < 0)
				return (-1);
			return (0);
		}
		res = res * 10 + (*str - '0');
		str++;
	}
	return (res *sign);
}
void	ft_putnbr(int n)
{
	char	c;
	if (n == -2147483648)
	{
		write(1, "-2147483648", 11);
		return ;
	}
	if (n < 0)
	{
		write(1, "-", 1);
		n *= -1;
	}
	if (n >= 10)
	{
		ft_putnbr(n / 10);
		n %= 10;
	}
	c = n + '0';
	write (1, &c, 1);
}
int	main(int ac, char **av)
{
	int	first;
	int	op;
	int	second;
	int	res;

	if (ac != 4)
	{
		write(1, "\n", 1);
		return(0);
	}
	first = ft_atoi(av[1]);
	second = ft_atoi(av[3]);
	if (av[2][0] == '*')
		res = first * second;
	else if (av[2][0] == '-')
		res = first - second;
	else if (av[2][0] == '+')
		res = first + second;
	else if (av[2][0] == '/')
	{
		if(second == 0)
		{
			write(1, "error\n", 6);
			return (0);
		}
		res = first / second;
	}
	else
	{
		write(1, "error\n", 6);
		return (0);
	}
	ft_putnbr(res);
	return (0);
}
