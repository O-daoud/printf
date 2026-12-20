/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 22:54:06 by odaoud            #+#    #+#             */
/*   Updated: 2026/09/23 22:55:47 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(char *nptr, int *index)
{
	int	result;

	result = 0;
	while (nptr[*index] >= '0' && nptr[*index] <= '9')
	{
		result = (result * 10) + (nptr[*index++] - '0');
		index++;
	}
	return (result);
}
