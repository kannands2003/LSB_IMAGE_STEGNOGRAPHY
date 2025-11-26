#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *src_image_fname;
    FILE *fptr_src_image;

    /* Secret File Info */
    char dest_fname[50];
    FILE *fptr_dest;
    char extn_secret_file[MAX_FILE_SUFFIX];
    int size_extn_secret_file;
    int size_secret_file;

} DecodeInfo;




/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_image_files(DecodeInfo *decInfo);

// Read and validate Decode args from argv
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

// Skip bmp header
Status skip_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

// Decode magic string
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_file_extn_size(int *extn_size, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(int *file_size, DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);


//decode a byte into LSB of image data array
Status decode_byte_from_lsb(char *data, char *image_buffer);

//decode an integer into LSB of image data array
Status decode_int_from_lsb(int *data, char *image_buffer);


#endif
