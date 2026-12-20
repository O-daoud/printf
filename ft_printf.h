/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 12:15:19 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 20:59:48 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include "libft/libft.h"
# include <stdarg.h>

unsigned long	ft_putnbr_bs(unsigned long nbr, char *base);
int				ft_printf(const char *format, ...);
int				ft_putptr(void *ptr);

#endif