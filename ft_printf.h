/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 12:15:19 by odaoud            #+#    #+#             */
/*   Updated: 2026/10/14 14:42:26 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include <stdarg.h> 
# include "libft.h"

int	ft_putnbr_bs(unsigned int nbr, char *base);
int	ft_printf(const char *format, ...);
int	ft_putptr(void *ptr);

#endif