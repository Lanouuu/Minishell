/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/27 10:42:43 by jaung             #+#    #+#             */
/*   Updated: 2023/12/01 14:04:08 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

int	ft_putstr(char *s)
{
	int	i;

	i = 0;
	if (s == NULL)
		return (write (1, "(null)", 6));
	while (s[i])
	{
		write (1, &s[i], 1);
		i++;
	}
	return (i);
}

int	ft_putnbr(long nbr, int base, char option)
{
	int		count;
	char	*base10_16;
	char	*base10_16up;

	base10_16 = "0123456789abcdef";
	base10_16up = "0123456789ABCDEF";
	count = 0;
	if (nbr < 0)
	{
		write (1, "-", 1);
		return (ft_putnbr(-nbr, base, option) + 1);
	}
	else if (nbr < base && option != 'X')
		return (ft_putchar_fd(base10_16[nbr], 1));
	else if (nbr < base && option == 'X')
		return (ft_putchar_fd(base10_16up[nbr], 1));
	else
	{
		count += ft_putnbr(nbr / base, base, option);
		return (count += ft_putnbr(nbr % base, base, option));
	}
}

int	ft_printf_address(uintptr_t n, int a)
{
	unsigned long int	m;
	char				*base16;
	int					count;

	base16 = "0123456789abcdef";
	count = 0;
	if ((void *)n == NULL)
		return (ft_putstr("(nil)"));
	if (a++ == 0)
		count += ft_putstr("0x");
	if (n >= 16)
		count += ft_printf_address(n / 16, a);
	m = n % 16;
	return (count += write (1, &base16[m], 1));
}

int	ft_option(char option, va_list ap)
{
	int	count;

	count = 0;
	if (option == 'c')
		count += ft_putchar_fd(va_arg(ap, int), 1);
	else if (option == 's')
		count += ft_putstr(va_arg(ap, char *));
	else if (option == 'p')
		count += ft_printf_address((uintptr_t)va_arg(ap, void *), 0);
	else if (option == 'd' || option == 'i')
		count += ft_putnbr(va_arg(ap, int), 10, option);
	else if (option == 'u')
		count += ft_putnbr(va_arg(ap, unsigned int), 10, option);
	else if (option == 'x' || option == 'X')
		count += ft_putnbr(va_arg(ap, unsigned int), 16, option);
	else
		count += write (1, "%", 1);
	return (count);
}

int	ft_printf(const char *format, ...)
{
	int		count;
	va_list	ap;

	count = 0;
	va_start(ap, format);
	if (!format)
		return (-1);
	while (*format)
	{
		if (*format == '%')
			count += ft_option(*++format, ap);
		else
			count += write(1, format, 1);
		format++;
	}
	va_end(ap);
	return (count);
}
