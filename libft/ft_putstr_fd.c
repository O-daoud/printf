/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 20:56:54 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 20:59:20 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putstr_fd(char *s, int fd)
{
	int	len;

	if (fd < 0)
		return (0);
	if (!s)
	{
		len = write(1, "(null)", 6);
		return (len);
	}
	len = ft_strlen(s);
	write(fd, s, len);
	return (len);
}
