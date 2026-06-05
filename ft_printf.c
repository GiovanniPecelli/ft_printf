/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/29 11:30:30 by marvin            #+#    #+#             */
/*   Updated: 2026/05/29 11:30:30 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *s)
{
	int	i;

	if (!s)
		return (write(1, "(null)", 6));
	i = 0;
	while (s[i])
	{
		write(1, &s[i], 1);
		i++;
	}
	return (i);
}

int	ft_formatter(char type, va_list args)
{
	int		count;
	char	c;

	count = 0;
	if (type == 'c')
	{
		c = va_arg(args, int);
		count += write (1, &c, 1);
	}
	else if (type == 's')
		count += ft_putstr(va_arg(args, char *));
	else if (type == 'x' || type == 'X')
		count += ft_puthexadecimal(va_arg(args, unsigned int), type);
	else if (type == 'd' || type == 'i')
		count += ft_putnbr(va_arg(args, int));
	else if (type == 'u')
		count += ft_putunsigned(va_arg(args, unsigned int));
	else if (type == 'p')
		count += ft_putptr(va_arg(args, void *));
	else if (type == '%')
		count += write(1, "%", 1);
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		count;

	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			count += ft_formatter(format[i + 1], args);
			i += 2;
		}
		else
		{
			count += write(1, &format[i], 1);
			i++;
		}
	}
	va_end(args);
	return (count);
}
