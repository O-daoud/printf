/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 23:40:18 by odaoud            #+#    #+#             */
/*   Updated: 2026/11/05 23:40:18 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printf_bonus.h"

int	init_data(st_data *data, char *format)
{
	data->str = format;
	data->buf_index = 0;
	data->char_written = 0;
	data->str_index = 0;
	data->sst_const.specifiers = "cspdiuxX";
	data->sst_const.flags = "+ -0#";
	data->sst_const.BUFFER_SIZE = 4096;
	data->buf = ft_calloc(data->sst_const.BUFFER_SIZE, 1);
	if (!data->buf)
		return (-1);
	return (1);
}

static void	parse_flag(st_data *data)
{
	while (in(data->sst_const.flags, data->str[data->str_index]))
	{
		if (data->str[data->str_index] == '0')
			data->format.zero = 1;
		else if (data->str[data->str_index == ' '])
			data->format.space = 1;
		else if (data->str[data->str_index == '+'])
			data->format.plus = 1;
		else if (data->str[data->str_index == '-'])
			data->format.minus = 1;
		else if (data->str[data->str_index == '#'])
			data->format.hash = 1;
		data->str_index++;
	}
}

static void	parse_precision_width(st_data *data, int *value)
{
	if (data->str[data->str_index] == '*')
	{
		*value = va_arg(data->ap, int);
		data->str_index++;
		return ;
	}
	*value = atoi(data->str, &data->str_index);
} 

int	prase_format(st_data *data)
{
	ft_memset(&data->format, 0, sizeof(data->format));
	data->format.precision = -1;

	parse_flag(&data);

	parse_precision_width(&data, &data->format.width);
	if (data->str[data->str_index] == '.' && data->str[++data->str_index])
		prase_precision_width(&data, &data->format.precision);
	if(!in(data->sst_const.specifiers, data->str[data->str_index]))
		return (-1);
	else
	{
		data->format.specifier = data->str[data->str_index];
		//may it will be better to incremant the data->str_index;
	}
	return (1);
}

int	printf (const char * format, ... )
{
	st_data	data;

	va_start(data.ap, format);
	if (init_data(&data, format) == -1)
		return (-1);
	while (data.str[data.str_index])
	{
		if (data.str[data.str_index] == '%' && data.str[++data.str_index])
		{	if (prase_format(&data) == -1)
				return (-1);
			render_format();
		}
		else
		{
			data.char_written += ft_putchar_fd(data.str[data.str_index], 0);
		}
		data.str_index++;
	}

	flush_buf(&data.buf);
	va_end(data.ap);
	free(data.buf);
	return (data.char_written);	
}