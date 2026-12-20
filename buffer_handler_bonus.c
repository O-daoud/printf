/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_handler_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:06:35 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:37:29 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	flush_buf(t_data *data)
{
	if (data->buf_index > 0)
		data->char_written += write(1, data->buf, data->buf_index);
	ft_memset(data->buf, 0, data->constants.buffer_size);
	data->buf_index = 0;
}

void	write_buf(t_data *data, char ch)
{
	if (data->buf_index == data->constants.buffer_size)
	{
		flush_buf(data);
	}
	data->buf[data->buf_index++] = ch;
}

void	putnchar_in_buf(t_data *data, int n, char ch)
{
	if (n <= 0)
		return ;
	while (n--)
		write_buf(data, ch);
}

void	putnstr_in_buf(t_data *data, int n, char *str)
{
	int	i;

	i = 0;
	if (n <= 0)
		return ;
	while (n-- && str[i])
		write_buf(data, str[i++]);
}

void	itoa_base_buf(t_data *data, t_un_int_handler int_handler)
{
	t_un_int_handler	temp_int_handler;

	if (data->format.is_negative && !data->format.flag)
	{
		data->format.flag = 1;
		int_handler.slong = -int_handler.slong;
		itoa_base_buf(data, int_handler);
	}
	else if (int_handler.ulong < (unsigned long)data->format.base)
	{
		if (data->format.is_upper)
			data->format.tmp_buf[data->format.tmp_index++]
				= data->constants.upper_symbols[int_handler.ulong];
		else
			data->format.tmp_buf[data->format.tmp_index++]
				= data->constants.lower_symbols[int_handler.ulong];
	}
	else
	{
		temp_int_handler.ulong = int_handler.ulong / data->format.base;
		itoa_base_buf(data, temp_int_handler);
		temp_int_handler.ulong = int_handler.ulong % data->format.base;
		itoa_base_buf(data, temp_int_handler);
	}
}
