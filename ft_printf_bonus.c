/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:06:07 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:11:34 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	init_data(t_data *data, const char *format)
{
	data->str = (char *)format;
	data->buf_index = 0;
	data->char_written = 0;
	data->str_index = 0;
	data->constants.specifiers = "cspdiuxX%";
	data->constants.flags = "+ -0#";
	data->constants.buffer_size = 4096;
	ft_memcpy(data->constants.lower_symbols, "0123456789abcdef", 16);
	ft_memcpy(data->constants.upper_symbols, "0123456789ABCDEF", 16);
	data->buf = ft_calloc(data->constants.buffer_size, 1);
	if (!data->buf)
		return (-1);
	return (1);
}

int	ft_printf(const char *format, ...)
{
	t_data	data;

	if (!format)
		return (-1);
	va_start(data.ap, format);
	if (init_data(&data, format) == -1)
		return (-1);
	while (data.str[data.str_index])
	{
		if (data.str[data.str_index] == '%' && data.str[data.str_index + 1])
		{
			data.str_index++;
			if (parse_format(&data) == -1)
				return (-1);
			render_format(&data);
		}
		else
			write_buf(&data, data.str[data.str_index]);
		data.str_index++;
	}
	flush_buf(&data);
	va_end(data.ap);
	free(data.buf);
	return (data.char_written);
}
