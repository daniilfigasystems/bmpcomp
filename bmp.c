#include <string.h>
#include <malloc.h>
#include <stdio.h>
#include "bmp.h"

void _bmpread1(unsigned char *buffer, pbmpheader bmphdr, pbmpinfohdr bmpinfhdr, pbmprgb pixels)
{
    pbmprgb palette = (pbmprgb)malloc(2 * sizeof(bmprgb));
    unsigned char *pixelsbuf = (unsigned char *)(buffer + bmphdr->bfOffBits);
    unsigned long offset = bmpinfhdr->biWidth - 1;

    memcpy(palette, buffer + sizeof(bmpheader) + sizeof(bmpinfohdr), 2 * sizeof(bmprgb));

    unsigned int row_padded = (((bmpinfhdr->biWidth + 7) / 8) + 3) & ~3;
    
    for (unsigned long y = 0; y < bmpinfhdr->biHeight; y++)
    {
        unsigned char *row = pixelsbuf + (bmpinfhdr->biHeight - 1 - y) * row_padded;
        unsigned long index = y * bmpinfhdr->biWidth;

        for (unsigned long x = 0; x < (bmpinfhdr->biWidth + 7) / 8; x++)
        {
            unsigned char palette_index = row[x];

            for (unsigned char bit = 7; bit > 0; bit--)
            {
                pixels[index].rgbRed = palette[(palette_index >> bit) & 0x01].rgbRed ;
                pixels[index].rgbGreen = palette[(palette_index >> bit) & 0x01].rgbGreen;
                pixels[index].rgbBlue = palette[(palette_index >> bit) & 0x01].rgbBlue;
                pixels[index].rgbReserved = 0;
                index++;
            }
        }
    }

    free(palette);
}

void _bmpread4(unsigned char *buffer, pbmpheader bmphdr, pbmpinfohdr bmpinfhdr, pbmprgb pixels)
{
    pbmprgb palette = (pbmprgb)malloc(16 * sizeof(bmprgb));
    unsigned char *pixelsbuf = (unsigned char *)(buffer + bmphdr->bfOffBits);
    unsigned long offset = bmpinfhdr->biWidth - 1;

    memcpy(palette, buffer + sizeof(bmpheader) + sizeof(bmpinfohdr), 16 * sizeof(bmprgb));

    unsigned int row_padded = (((bmpinfhdr->biWidth + 1) / 2) + 3) & ~3;
    
    for (unsigned long y = 0; y < bmpinfhdr->biHeight; y++)
    {
        unsigned char *row = pixelsbuf + (bmpinfhdr->biHeight - 1 - y) * row_padded;
        unsigned long index = y * bmpinfhdr->biWidth;

        for (unsigned long x = 0; x < (bmpinfhdr->biWidth + 1) / 2; x++)
        {
            unsigned char palette_index = row[x];
            pixels[index].rgbRed = palette[palette_index >> 4].rgbRed ;
            pixels[index].rgbGreen = palette[palette_index >> 4].rgbGreen;
            pixels[index].rgbBlue = palette[palette_index >> 4].rgbBlue;
            pixels[index].rgbReserved = 0;
            index++;
            pixels[index].rgbRed = palette[palette_index & 0x0f].rgbRed;
            pixels[index].rgbGreen = palette[palette_index & 0x0f].rgbGreen;
            pixels[index].rgbBlue = palette[palette_index & 0x0f].rgbBlue;
            pixels[index].rgbReserved = 0;
            index++;
        }
    }

    free(palette);
}

void _bmpread8(unsigned char *buffer, pbmpheader bmphdr, pbmpinfohdr bmpinfhdr, pbmprgb pixels)
{
    pbmprgb palette = (pbmprgb)malloc(256 * sizeof(bmprgb));
    unsigned char *pixelsbuf = (unsigned char *)(buffer + bmphdr->bfOffBits);
    unsigned long offset = bmpinfhdr->biWidth - 1;

    memcpy(palette, buffer + sizeof(bmpheader) + sizeof(bmpinfohdr), 256 * sizeof(bmprgb));

    unsigned int row_padded = (bmpinfhdr->biWidth + 3) & ~3;
    
    for (unsigned long y = 0; y < bmpinfhdr->biHeight; y++)
    {
        unsigned char *row = pixelsbuf + (bmpinfhdr->biHeight - 1 - y) * row_padded;

        for (unsigned long x = 0; x < bmpinfhdr->biWidth; x++)
        {
            unsigned long index = y * bmpinfhdr->biWidth + x;
            unsigned char palette_index = row[x];
            pixels[index].rgbRed = palette[palette_index].rgbRed;
            pixels[index].rgbGreen = palette[palette_index].rgbGreen;
            pixels[index].rgbBlue = palette[palette_index].rgbBlue;
            pixels[index].rgbReserved = 0;
        }
    }

    free(palette);
}

void _bmpread16(unsigned char *buffer, pbmpheader bmphdr, pbmpinfohdr bmpinfhdr, pbmprgb pixels)
{
    unsigned char *pixelsbuf = (unsigned char *)(buffer + bmphdr->bfOffBits);
    unsigned long offset = bmpinfhdr->biWidth - 1;
    unsigned int row_padded = ((bmpinfhdr->biWidth * 2) + 3) & ~3;
    
    for (unsigned long y = 0; y < bmpinfhdr->biHeight; y++)
    {
        unsigned short *row = (unsigned short *)(pixelsbuf + (bmpinfhdr->biHeight - 1 - y) * row_padded);

        for (unsigned long x = 0; x < bmpinfhdr->biWidth; x++)
        {
            unsigned long index = y * bmpinfhdr->biWidth + x;
            unsigned short pixel = row[x];
            pixels[index].rgbRed = ((pixel & 0xf800) >> 11) * 8;
            pixels[index].rgbGreen = ((pixel & 0x07e0) >> 5) * 4;
            pixels[index].rgbBlue = (pixel & 0x001f) * 8;
            pixels[index].rgbReserved = 0;
        }
    }
}

void _bmpread24(unsigned char *buffer, pbmpheader bmphdr, pbmpinfohdr bmpinfhdr, pbmprgb pixels)
{
    unsigned char *pixelsbuf = (unsigned char *)(buffer + bmphdr->bfOffBits);
    unsigned long offset = bmpinfhdr->biWidth - 1;
    unsigned int row_padded = ((bmpinfhdr->biWidth * 3) + 3) & ~3;
    
    for (unsigned long y = 0; y < bmpinfhdr->biHeight; y++)
    {
        unsigned char *row = pixelsbuf + (bmpinfhdr->biHeight - 1 - y) * row_padded;
        pbmprgb dest_row = pixels + y * bmpinfhdr->biWidth;

        for (unsigned long x = 0; x < bmpinfhdr->biWidth; x++)
        {
            dest_row[x].rgbRed = row[x * 3 + 2];
            dest_row[x].rgbGreen = row[x * 3 + 1];
            dest_row[x].rgbBlue = row[x * 3];
            dest_row[x].rgbReserved = 0;
        }
    }
}

int bmp_read(unsigned char *buffer, pbmpheader bmphdr, pbmpinfohdr bmpinfhdr, pbmprgb pixels)
{
    if (buffer[0] != 'B' || buffer[1] != 'M')
        return BMP_NOT_A_BMP;
    
    memcpy(bmphdr, buffer, sizeof(bmpheader));
    memcpy(bmpinfhdr, buffer + sizeof(bmpheader), sizeof(bmpinfohdr));

    if (bmpinfhdr->biCompression != 0)
        return BMP_UNSUPPORTED_COMPRESSION;

    if (bmpinfhdr->biBitCount == 1)
        _bmpread1(buffer, bmphdr, bmpinfhdr, pixels);
    else if (bmpinfhdr->biBitCount == 4)
        _bmpread4(buffer, bmphdr, bmpinfhdr, pixels);
    else if (bmpinfhdr->biBitCount == 8)
        _bmpread8(buffer, bmphdr, bmpinfhdr, pixels);
    else if (bmpinfhdr->biBitCount == 16)
        _bmpread16(buffer, bmphdr, bmpinfhdr, pixels);
    else if (bmpinfhdr->biBitCount == 24)
        _bmpread24(buffer, bmphdr, bmpinfhdr, pixels);
    else return BMP_UNSUPPORTED_BITS;
}