#ifndef _BMP_
#define _BMP_

#define BMP_VERIFY_BUFFER(x) (x == NULL ? BMP_INCORRECT_BUFFER : 0)

typedef struct _bmpheader
{
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} __attribute__((__packed__)) bmpheader, *pbmpheader;

typedef struct _bmpinfohdr
{
    unsigned int biSize;
    unsigned long biWidth;
    unsigned long biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    unsigned long biXPelsPerMeter;
    unsigned long biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} __attribute__((__packed__)) bmpinfohdr, *pbmpinfohdr;

typedef struct _bmprgb
{
    unsigned char rgbBlue;
    unsigned char rgbGreen;
    unsigned char rgbRed;
    unsigned char rgbReserved;
} bmprgb, *pbmprgb;

typedef enum _bmperror
{
    BMP_UNSUPPORTED_BITS = -1,
    BMP_NOT_A_BMP = -2,
    BMP_INCORRECT_BUFFER = -3,
    BMP_UNSUPPORTED_COMPRESSION = -4,
    BMP_FAILED_TO_DECOMPRESS = -5
} bmperror;

int bmp_read(unsigned char *buffer, pbmpheader bmphdr, pbmpinfohdr bmpinfhdr, pbmprgb pixels);

#endif