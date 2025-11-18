#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* output file info */
    char *out_image_fname;
    FILE *fptr_out_image;
    uint bits_per_pixel;

    /* Secret File Info */
    char *out_fname;
    FILE *fptr_out;
    char extn_out_file[MAX_FILE_SUFFIX];
    char out_data[MAX_SECRET_BUF_SIZE];
    unsigned int size_secret_file;
    int size_secret_file_extn;
    unsigned int magic_string_size;

    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Magic string */
    unsigned char arr1[32];
    unsigned char image_data[8];
    unsigned char ch_buf[8];
    char *magic_string;

    char data[100];
    char decode_ch;

    char final_output[50];  // To store modified output filename

} DecodeInfo;

/* Decoding function prototypes */

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_files_decoding(DecodeInfo *decInfo);

/* magic string size decoding */
Status decode_magic_string_size(char *magic_string, DecodeInfo *decInfo);

/* decode Magic String */
Status decode_magic_string(char *magic_string, unsigned int, DecodeInfo *decInfo);

/* Encode secret file extenstion size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/*encode secret file extenstion .txt .c .mp3 .jpg*/
Status decode_secret_file_extn(int, DecodeInfo *decInfo);

/* Encode secret file size */
Status decode_secret_file_size(unsigned int file_size, DecodeInfo *decInfo);

/* Encode secret file data*/
Status decode_secret_file_data(unsigned int, DecodeInfo *decInfo);

/* Encode a byte into LSB of image data array */
char decode_byte_to_lsb(char *arr, DecodeInfo *decInfo); //(char data, char *image_buffer)

/* Encode a size to LSB of file size */
unsigned int decode_size_to_lsb(unsigned char *);

Status check_output_file_extension(DecodeInfo *decInfo);

#endif