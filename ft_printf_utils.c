/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/29 12:44:56 by marvin            #+#    #+#             */
/*   Updated: 2026/05/29 12:44:56 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr(int n)
{
	int		count;
	char	c;

	count = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		count += write(1, "-", 1);
		n = -n;
	}
	if (n >= 10)
		count += ft_putnbr(n / 10);
	c = (n % 10) + 48;
	count += write(1, &c, 1);
	return (count);
}

int	ft_putunsigned(unsigned int n)
{
	int		count;
	char	c;

	count = 0;
	if (n >= 10)
		count += ft_putunsigned(n / 10);
	c = (n % 10) + 48;
	count += write (1, &c, 1);
	return (count);
}

int	ft_puthexadecimal(unsigned int n, char type)
{
	int		count;
	char	*base_hexa;
	char	c;

	if (type == 'x')
		base_hexa = "0123456789abcdef";
	else
		base_hexa = "0123456789ABCDEF";
	count = 0;
	if (n >= 16)
		count += ft_puthexadecimal(n / 16, type);
	c = base_hexa[n % 16];
	count += write(1, &c, 1);
	return (count);
}

static int	ft_putptr_recur(unsigned long long int n)
{
	int		count;
	char	*base_hexa;
	char	c;

	count = 0;
	base_hexa = "0123456789abcdef";
	if (n >= 16)
		count += ft_putptr_recur(n / 16);
	c = base_hexa[n % 16];
	count += write (1, &c, 1);
	return (count);
}

int	ft_putptr(void *ptr)
{
	int						count;
	unsigned long long int	n;

	count = 0;
	if (ptr == NULL)
	{
		count += write(1, "(nil)", 5);
		return (count);
	}
	count += write (1, "0x", 2);
	n = (unsigned long long int)ptr;
	count += ft_putptr_recur(n);
	return (count);
}
