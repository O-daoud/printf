/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 13:49:01 by odaoud            #+#    #+#             */
/*   Updated: 2026/10/14 21:55:40 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdio.h>

int	print(const char *format, va_list *list, int *index, int *count)
{
	(*index)++;
	if (format[*index] == 'c')
		*count += ft_putchar_fd((char)va_arg(*list, int), 1);
	else if (format[*index] == 's')
		*count += ft_putstr_fd(va_arg(*list, char *), 1);
	else if (format[*index] == 'i' || format[*index] == 'd')
		*count += ft_putnbr_fd(va_arg(*list, int), 1);
	else if (format[*index] == 'u')
		*count += ft_putnbr_bs(va_arg(*list, unsigned int), "0123456789");
	else if (format[*index] == 'X')
		*count += ft_putnbr_bs(va_arg(*list, unsigned int), "0123456789ABCDEF");
	else if (format[*index] == 'x')
		*count += ft_putnbr_bs(va_arg(*list, unsigned int), "0123456789abcdef");
	else if (format[*index] == 'p')
		*count += ft_putptr(va_arg(*list, void *));
	else if (format[*index] == '%')
		*count += ft_putchar_fd(format[*index], 1);
	else
		return (-1);
	return (0);
}



int	ft_printf(const char *format, ...)
{
	va_list	list;
	int		i;
	int		count;

	count = 0;
	i = 0;
	if (!format)
		return (-1);
	va_start(list, format);
	while (format[i] != '\0')
	{
		if (format[i] != '%')
			count += ft_putchar_fd(format[i], 1);
		else if (print(format, &list, &i, &count) == -1)
		{
			ft_putstr_fd("error: invalid conversion specifier", 2);
			va_end(list);
			return (-1);
		}
		i++;
	}
	va_end(list);
	return (count);
}

int main (void)
{
	printf("%#d\n", 17);

}