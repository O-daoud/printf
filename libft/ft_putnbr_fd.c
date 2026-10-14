/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 20:59:21 by odaoud            #+#    #+#             */
/*   Updated: 2026/10/04 20:51:42 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putnbr_fd(int n, int fd)
{
	long	number;
	int		count;

	if (fd < 0)
		return (0);
	number = n;
	count = 0;
	if (number < 0)
	{
		ft_putchar_fd('-', fd);
		count++;
		number = -number;
	}
	if (number >= 10)
		count += ft_putnbr_fd(number / 10, fd);
	ft_putchar_fd((number % 10) + '0', fd);
	count++;
	return (count);
}
