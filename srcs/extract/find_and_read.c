/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_and_read.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:50:07 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 20:17:10 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <errno.h> 

uint8_t* read_file(const char* path, size_t* size_out) 
{
    long size;
    uint8_t* data;
	FILE* f = fopen(path, "rb");

	if (!f)
        return NULL;
	if (fseek(f, 0, SEEK_END) != 0)
	{
		fprintf(stderr, "Error in fseek\n");
		return NULL;
	}
	size = ftell(f);
	if (f == NULL)
	{
		fprintf(stderr, "Error in ftell\n");
		return NULL;
	}
	rewind(f);
	data = malloc(size);
	int read = fread(data, 1, size, f);
	fclose(f);
	if (errno == EIO)
	{
		fprintf(stderr, "Error IO in fread\n");
		return NULL;
	}
	else if (read == 0)
	{
		if (data != NULL)
			free(data);
		printf("Empty file\n");
		exit(0);
	}
	*size_out = size;
	return data;
}

int find_signatures(const uint8_t* data, size_t size, size_t* positions)
{
	int count;

	count = 0;
	for (size_t i = 0; i < size - 3; i++)
    {
		if (memcmp(data + i, SIG_15, 12) == 0 || memcmp(data + i, SIG_24, 12) == 0)
        {
			positions[count++] = i;
			if (count >= MAX_SIGNATURES)
                break;
		}
	}
	return count;
}
