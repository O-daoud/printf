/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_handler_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:02:40 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:37:30 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	render_format(t_data *data)
{
	t_un_int_handler	int_handler;

	int_handler.ulong = 0;
	if (data->format.specifier == '%')
		print_char(data, '%');
	else if (data->format.specifier == 'c')
		print_char(data, va_arg(data->ap, int));
	else if (data->format.specifier == 's')
		print_string(data, va_arg(data->ap, char *));
	else if (in("idxXpu", data->format.specifier))
	{
		if (in("id", data->format.specifier))
		{
			int_handler.slong = (long)va_arg(data->ap, int);
			data->format.signed_value = 1;
			if (int_handler.slong < 0)
				data->format.is_negative = 1;
		}
		else if (data->format.specifier == 'p')
			int_handler.ulong = (unsigned long)va_arg(data->ap, void *);
		else if (in("uxX", data->format.specifier))
			int_handler.ulong = (unsigned long)va_arg(data->ap, unsigned int);
		print_int(data, int_handler);
	}
}
