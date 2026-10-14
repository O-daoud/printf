/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_base.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 19:42:06 by odaoud            #+#    #+#             */
/*   Updated: 2026/10/14 14:47:11 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr_bs(unsigned int nbr, char *base)
{
	unsigned int	nb;
	int				count;
	unsigned int	base_len;

	base_len = ft_strlen(base);
	nb = nbr;
	count = 0;
	if (nb >= base_len)
	{
		count += ft_putnbr_bs(nb / base_len, base);
		count += ft_putnbr_bs(nb % base_len, base);
	}
	else
	{
		ft_putchar_fd(base[nb], 1);
		count++;
	}
	return (count);
}
