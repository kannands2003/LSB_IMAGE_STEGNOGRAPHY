#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"

#include<stdlib.h>
#include<string.h>

extern int flag; // flag to check output file mentioned or not in decoding

/* Function Definitions */

Status do_decoding(DecodeInfo *decInfo)
{
    printf("## Decoding Procedure Started ##\n");
    if(open_image_files(decInfo) == e_success)
    {
        if(skip_bmp_header(decInfo -> fptr_src_image, decInfo -> fptr_src_image) == e_success)
        {
            if(decode_magic_string(MAGIC_STRING, decInfo) == e_success)
            {
                printf("INFO: Done\n");
                if(decode_file_extn_size(&decInfo -> size_extn_secret_file, decInfo) == e_success)
                {
                    if(decode_secret_file_extn(decInfo -> extn_secret_file, decInfo) == e_success)
                    {
                        if(decode_secret_file_size(&decInfo -> size_secret_file, decInfo) == e_success)
                        {
                            if(decode_secret_file_data(decInfo) == e_success)
                            {
                                fclose(decInfo -> fptr_src_image);  // close source image file
                                return e_success;
                            }
                            else
                            {
                                printf("ERROR: Decoding secret file data failed\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("ERROR: Decoding secret file size failed\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("ERROR: Decoding secret file extension failed\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("ERROR: Decoding file extension size failed\n");
                    return e_failure;
                }
            }
            else
            {
                printf("ERROR: Decoding magic string failed\n");
                return e_failure;   
            }
        }
        else
        {
            printf("ERROR: Skipping BMP header failed\n");
            return e_failure;
        }
    }
    else
    {
        printf("ERROR: Opening files failed\n");
        return e_failure;
    }

}

Status open_image_files(DecodeInfo *decInfo) // open image file
{
    printf("INFO: Opening required files\n");
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname, "r"); // open source image file
    // Do Error handling
    if (decInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->src_image_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n",decInfo->src_image_fname);
    return e_success;
}

Status skip_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image) //skip the header
{
    fseek(fptr_src_image, 54, SEEK_SET);
    return e_success;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo) //decode magic string
{
    printf("INFO: Decoding Magic String Signature\n");
    for(int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        char buffer[8];
        fread(buffer, sizeof(buffer), 1, decInfo -> fptr_src_image);  // Read 8 bytes from stego image

        char data = 0;
        decode_byte_from_lsb(&data,buffer);  // Decode one byte from image buffer
        if(data != MAGIC_STRING[i])   // compare with magic string
        {
            printf("ERROR: Magic string not matched\n");
            return e_failure;
        }
    }
    return e_success;
}

Status decode_byte_from_lsb(char *data, char *image_buffer) 
{
    *data = 0;  // initialize data
    for(int i = 0; i < 8; i++)
    {
        *data |= (image_buffer[i] & 1) << i;  // extract LSB and store in data
    }
    return e_success;
}

Status decode_file_extn_size(int *extn_size, DecodeInfo *decInfo)
{
    char image_buffer[32];
    // Read 32 bytes from stego image to decode extn size
    if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1)
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }
    // Decode extn size from image buffer
    if(decode_int_from_lsb(extn_size, image_buffer) == e_success)
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Decoding extn size failed\n");
        return e_failure;
    }
}
Status decode_int_from_lsb(int *data, char *image_buffer)
{
    *data = 0;  // initialize data
    for(int i = 0; i < 32; i++)
    {
        *data |= (image_buffer[i] & 1) << i;  // extract LSB and store in data
    }
    return e_success;
}

Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo)
{
    printf("INFO: Decode secret file extension\n");
    for(int i = 0; i < decInfo -> size_extn_secret_file; i++)
    {
        char image_buffer[8];
        // Read 8 bytes from stego image to decode one byte
        if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1)
        {
            printf("ERROR: fread failed\n");
            return e_failure;
        }

        char data = 0;
        // Decode one byte from image buffer
        if(decode_byte_from_lsb(&data, image_buffer) == e_success)
        {
            file_extn[i] = data;  // store decoded byte in file_extn
        }
        else
        {
            printf("ERROR: Decoding secret file extension failed\n");
            return e_failure;
        }
    }
    file_extn[decInfo -> size_extn_secret_file] = '\0';  // null terminate the string

    // Prepare destination file name
    
    strcat(decInfo->dest_fname, file_extn);

    decInfo -> fptr_dest = fopen(decInfo -> dest_fname, "w");  // open destination file
    if(decInfo -> fptr_dest == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo -> dest_fname);

        return e_failure;
    }

    if(flag) // if output file not mentioned
    {
        printf("INFO: Output file not mentioned. Creating %s as default\n",decInfo -> dest_fname);
    }

    printf("INFO: Opened %s\n",decInfo -> dest_fname);
    printf("INFO: Done. Opened all required files\n");

    return e_success;
}

Status decode_secret_file_size(int *file_size, DecodeInfo *decInfo)
{
    printf("INFO: Decoding %s File size\n",decInfo -> dest_fname);
    char image_buffer[32];
    // Read 64 bytes from stego image to decode file size
    if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1)
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }
    // Decode file size from image buffer
    if(decode_int_from_lsb(file_size, image_buffer) == e_success)
    {
        printf("INFO: Done\n");
        return e_success;
    }
    else
    {
        printf("ERROR: Decoding secret file size failed\n");
        return e_failure;
    }
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    printf("INFO: Decoding %s File Data\n",decInfo -> dest_fname);
    // Read secret file data from stego image

    for(int i = 0; i < decInfo -> size_secret_file; i++)
    {
        char image_buffer[8];
        // Read 8 bytes from stego image to decode one byte
        if(fread(image_buffer, sizeof(image_buffer), 1, decInfo -> fptr_src_image) != 1)
        {
            printf("ERROR: fread failed\n");
            return e_failure;
        }

        char data = 0;
        // Decode one byte from image buffer
        if(decode_byte_from_lsb(&data, image_buffer) == e_success)
        {
            // Write the decoded byte to destination file
            fwrite(&data, sizeof(data), 1, decInfo -> fptr_dest);
        }
        else
        {
            printf("ERROR: Decoding secret file data failed\n");
            return e_failure;
        }
    }
    fclose(decInfo -> fptr_dest);  // close destination file
    printf("INFO: Done\n");
    return e_success;
}

