#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

#include<stdlib.h>
#include<string.h>

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image) // size of the image file
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    //printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr) // size of the secret file
{
    // Move file pointer to end of file
    fseek(fptr, 0, SEEK_END);

    // Get the current position of file pointer
    uint  file_size = ftell(fptr);

    // Move file pointer back to beginning of file
    rewind(fptr);

    return file_size;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo) // open files
{
    printf("INFO: Opening required files\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->src_image_fname);
    
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->secret_fname);

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->stego_image_fname);
    // No failure return e_success
    
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        printf("INFO: Done\n");
        printf("## Encoding Procedure Started ##\n");
        if(check_capacity(encInfo) == e_success)
        {
            printf("INFO: Done\n");
            if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                printf("INFO: Done\n");
                if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    printf("INFO: Done\n");
                    if(encode_file_extn_size(encInfo -> size_extn_secret_file, encInfo) == e_success)
                    {
                        printf("INFO: Done\n");
                        if(encode_secret_file_extn(encInfo -> extn_secret_file , encInfo) == e_success)
                        {
                            printf("INFO: Done\n");
                            if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                            {
                                printf("INFO: Done\n"); 
                                if(encode_secret_file_data(encInfo) == e_success)
                                {
                                    printf("INFO: Done\n");
                                    if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
                                    {
                                        printf("INFO: Done\n");
                                        
                                        fclose(encInfo -> fptr_src_image);  // close source image file
                                        fclose(encInfo -> fptr_secret);   // close secret file
                                        fclose(encInfo -> fptr_stego_image);   // close stego image file

                                        return e_success;
                                    }
                                    else
                                    {
                                        printf("Error : Copy remaining data failed\n");
                                        return e_failure;
                                    }
                                }
                                else
                                {
                                    printf("ERROR: Encoding secret file data failed\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("ERROR: Encoding secret file size failed\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("ERROR: Encoding secret file extension failed\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("ERROR: Encoding file extension size failed\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("ERROR: Encoding magic string failed\n");
                    return e_failure;
                }
            }
            else
            {
                printf("ERROR: Copying BMP header failed\n");
                return e_failure;
            }
        }
        else
        {
            printf("ERROR: Checking capacity failed\n");
            return e_failure;
        }
    }
    else
    {
        printf("ERROR: Opening files failed\n");
        return e_failure;
    }
}


Status check_capacity(EncodeInfo *encInfo) // check the capacity to hold or not
{
    printf("INFO: Checking for %s size\n", encInfo -> src_image_fname);  // source image file name
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);   // get image size
    encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);   // get secret file size

    if(encInfo -> size_secret_file == 0)  // check for empty file or not
    {
        printf("ERROR: %s is Empty\n", encInfo -> secret_fname);
        return e_failure;
    }
    printf("INFO: Done. Not Empty\n");
    printf("INFO: Checking for %s capacity to handle %s\n", encInfo -> src_image_fname, encInfo -> secret_fname);
    if(encInfo -> image_capacity >= ((strlen(MAGIC_STRING) + sizeof(int) + encInfo -> size_extn_secret_file + sizeof(int) + encInfo -> size_secret_file) * 8)) // check for capacity
    {
        printf("INFO: Done. Found OK\n");
        return e_success;
    }
    else
    {
        printf("ERROR: Image does not have enough capacity to hold secret data\n");
        return e_failure;
    }   
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image) //copy bmp header
{
    printf("INFO: Copying Image Header\n");
    char bmp_header[54];
    
    rewind(fptr_src_image);
    
    // Read 54 bytes from source image
    if(fread(bmp_header, sizeof(bmp_header), 1, fptr_src_image) != 1)
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }
    
    // Write those 54 bytes to destination image
    if(fwrite(bmp_header, sizeof(bmp_header), 1, fptr_dest_image) != 1)
    {
        printf("ERROR: fwrite failed\n");
        return e_failure;
    }
    
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer) //encode character data to lsb bit
{
    for(int i = 0; i < 8; i++)
    {
        // Clear the LSB of image byte and store data bit into it
        image_buffer[i] = ((image_buffer[i]) & (~1)) | ((data >> i) & 1);
    }
}

Status encode_int_to_lsb(int data, char *image_buffer) //encode integer data to lsb bit 
{
    for(int i = 0; i < 32; i++)
    {
        // Clear the LSB of image byte and store data bit into it
        image_buffer[i] = ((image_buffer[i]) & (~1)) | ((data >> i) & 1);
    }
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo) //encode magic string
{
    printf("INFO: Encoding Magic String Signature\n");
    
    // Encode magic string to image buffer
    if(encode_data_to_image(MAGIC_STRING, strlen(MAGIC_STRING), encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Encoding magic string failed\n");
        return e_failure;
    }
    
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image) // encode data to image 
{
    for(int i = 0; i < size; i++)
    {
        char image_buffer[8];
        // Read 8 bytes from source image to encode one byte
        if(fread(image_buffer, sizeof(image_buffer), 1, fptr_src_image) != 1)
        {
            printf("ERROR: fread failed\n");
            return e_failure;
        }

        // Encode one byte to image buffer
        encode_byte_to_lsb(data[i], image_buffer);

        // Write the modified image buffer to stego image
        if(fwrite(image_buffer, sizeof(image_buffer), 1, fptr_stego_image) != 1)
        {
            printf("ERROR: fwrite failed\n");
            return e_failure;   
        }
    } 
    return e_success;
}

Status encode_file_extn_size(int extn_size, EncodeInfo *encInfo) //encode secret file extension size 
{
    printf("INFO: Encoding File Extension Size\n");
    char image_buffer[32];
    // Read 32 bytes from source image to encode extn size
    if(fread(image_buffer, sizeof(image_buffer), 1, encInfo -> fptr_src_image) != 1)
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }
    // Encode extn size to image buffer
    encode_int_to_lsb(extn_size, image_buffer);
    // Write the modified image buffer to stego image
    if(fwrite(image_buffer, sizeof(image_buffer), 1, encInfo -> fptr_stego_image) != 1)
    {
        printf("ERROR: fwrite failed\n");
        return e_failure;   
    }
    return e_success;
}

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo) //encode secret file extension
{
    printf("INFO: Encoding Secret File Extension\n");
    
     // Encode secret file extension to image buffer
    if(encode_data_to_image(file_extn, encInfo -> size_extn_secret_file, encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Encoding secret file extension failed\n");
        return e_failure;
    }

    
}

Status encode_secret_file_size(int file_size, EncodeInfo *encInfo) // encode secret file size
{
    printf("INFO: Encoding %s File Size\n", encInfo -> secret_fname);
    char image_buffer[32];
    // Read 32 bytes from source image to encode file size
    if(fread(image_buffer, sizeof(image_buffer), 1, encInfo -> fptr_src_image) != 1)
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }

    // Encode file size to image buffer
    encode_int_to_lsb(file_size, image_buffer);

    // Write the modified image buffer to stego image
    if(fwrite(image_buffer, sizeof(image_buffer), 1, encInfo -> fptr_stego_image) != 1)
    {
        printf("ERROR: fwrite failed\n");
        return e_failure;   
    }

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo) // encode secret file data
{
    printf("INFO: Encoding %s File Data\n", encInfo -> secret_fname);
    char data[encInfo -> size_secret_file];
    if(fread(data, sizeof(data), 1, encInfo -> fptr_secret) != 1)
    {
        printf("ERROR: fread failed\n");
        return e_failure;
    }

    if(encode_data_to_image(data, encInfo -> size_secret_file, encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Encoding secret file extension failed\n");
        return e_failure;
    }

}


Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest) // copy remaining data
{
    printf("INFO: Copying Left Over Data\n");
    char buffer;
    while (fread(&buffer, 1, sizeof(buffer), fptr_src)) // read remaining data
    {
       fwrite(&buffer, 1, sizeof(buffer), fptr_dest); // write remaining data 
    }
    
    return e_success;   
}