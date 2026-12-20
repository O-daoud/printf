/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 13:49:01 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:17:01 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	white_space(const char *str, int i, int *count)
{
	while (str[i + 1] == ' ')
	{
		if (str[i] == '%')
			*count += ft_putchar_fd(' ', 1);
		i++;
	}
	return (i);
}

void	invalid_specifier(int *flag, char ch, int *count)
{
	if (ch == '\0')
	{
		if (*flag == 0)
			*count = -1;
		else
			*count += ft_putchar_fd('%', 1);
	}
	else
	{
		*flag = 1;
		*count += ft_putchar_fd('%', 1);
		*count += ft_putchar_fd(ch, 1);
	}
}

void	print(char chr, va_list *list, int *count, int *flag)
{
	if (chr == 'c')
		*count += ft_putchar_fd((char)va_arg(*list, int), 1);
	else if (chr == 's')
		*count += ft_putstr_fd(va_arg(*list, char *), 1);
	else if (chr == 'i' || chr == 'd')
		*count += ft_putnbr_fd(va_arg(*list, int), 1);
	else if (chr == 'u')
		*count += ft_putnbr_bs(va_arg(*list, unsigned int), "0123456789");
	else if (chr == 'X')
		*count += ft_putnbr_bs(va_arg(*list, unsigned int), "0123456789ABCDEF");
	else if (chr == 'x')
		*count += ft_putnbr_bs(va_arg(*list, unsigned int), "0123456789abcdef");
	else if (chr == 'p')
		*count += ft_putptr(va_arg(*list, void *));
	else if (chr == '%')
		*count += ft_putchar_fd(chr, 1);
	else
		invalid_specifier(flag, chr, count);
}

int	ft_printf(const char *format, ...)
{
	va_list	list;
	int		i;
	int		count;
	int		flag;

	flag = 0;
	count = 0;
	i = 0;
	if (!format)
		return (-1);
	va_start(list, format);
	while (format[i] != '\0')
	{
		if (format[i] != '%')
			count += ft_putchar_fd(format[i], 1);
		else
		{
			i = white_space(format, i, &count);
			print(format[i + 1], &list, &count, &flag);
			i++;
		}
		i++;
	}
	va_end(list);
	return (count);
}
