/*
    NAME        : Kannan D S
    ROLL NO     : 2021_B_065
    DATE        : 17-11-2025
    TITLE       : LSB Image Steganography 
    DESCRIPTION : LSB image steganography is a technique used to hide secret data within a digital image in such a way that
                  the alteration is visually imperceptible to the human eye.It is one of the most common and fundamental methods
                  in the field of data hiding and information security. 

    Input command for encoding : ./a.out -e <.bmp_file> <.text_file> [output file]
    Input command for decoding : ./a.out -d <.bmp_file> [output file]

*/


#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include<string.h>
#include<stdlib.h>

int flag = 0;  // flag to check output file mentioned or not in decoding

int main(int argc, char *argv[])
{

    if(argc < 3)   // check for minimum arguments
    {
        printf("./a.out : Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
        printf("./a.out : Decoding: ./a.out -d <.bmp file> [output file]\n");
        return 0;
    }
    
    int ret = check_operation_type(argv);  // check for operation type
    if(ret == 0)  // encoding
    {
        if((argc == 4) || (argc == 5))
        {
            EncodeInfo encInfo;
            if(read_and_validate_encode_args(argv, &encInfo) == e_success)
            {
                if(do_encoding(&encInfo) == e_success)
                {
                    printf("## Encoding Done successfully ##\n");
                }
                else
                {
                    printf("ERROR: Encoding failed\n");
                    return 0;
                }
            }
            else
            {
                printf("ERROR: Read and validate encode args failed\n");
                return 0;
            }
        }
        else
        {
            printf("Not passed the proper input\n");
            return 0;
        }
    }
    else if(ret == 1)  // decoding
    {
        if((argc == 3) || (argc == 4))
        {
            DecodeInfo decInfo;
            if(read_and_validate_decode_args(argv, &decInfo) == e_success)
            {
                if(do_decoding(&decInfo) == e_success)
                {
                    printf("## Decoding Done successfully ##\n");
                }
                else
                {
                    printf("ERROR: Decoding failed\n");
                    return 0;
                }
            }
            else
            {
                printf("ERROR: Read and validate decode args failed\n");
                return 0;
            }
        }
        else
        {
            printf("Not passed the proper input\n");
            return 0;
        }

    }
    else
    {
        printf("ERROR: Operation type not supported\n");
    }


    return 0;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1] ,"-e") == 0)   // encoding
    {
        return e_encode;
    }
    else if(strcmp(argv[1] ,"-d") == 0)  // decoding
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(argv[2][0] == '.')  // check for only extension
    {
        printf("give correct source image file name\n");
        return e_failure;
    }
    char *ptr = strchr(argv[2], '.'); 
    if(ptr != NULL && strcmp(ptr, ".bmp") == 0) // check for bmp extension
    {
        encInfo -> src_image_fname = argv[2];  // source image file name
    }
    else
    {
        printf("give correct extension for source image file \n");
        return e_failure;
    }

    if(argv[3][0] == '.')  // check for only extension
    {
        printf("give correct secret file name\n");
        return e_failure;
    }

    char *pt = strchr(argv[3], '.'); 
    if(pt != NULL && ((strcmp(pt, ".txt") == 0) || (strcmp(pt, ".c") == 0) || (strcmp(pt, ".sh") == 0)))  // check for text file extension
    {
        encInfo -> size_extn_secret_file = strlen(pt);  // size of extension
        strcpy(encInfo -> extn_secret_file, pt);    // extension of secret file
        encInfo -> secret_fname = argv[3];     // secret file name
    }
    else
    {
        printf("give correct extension for secret file\n");
        return e_failure;
    }

    if(argv[4] == NULL)   // if output file not mentioned
    {
        printf("INFO: Output file not mentioned. Creating steged_img.bmp as default\n");
        encInfo -> stego_image_fname = "steged_img.bmp";
    }
    else
    {
        if(argv[2][0] == '.')  // check for only extension
        {
            printf("give correct output file name\n");
            return e_failure;
        }
        char *ptr = strchr(argv[4], '.'); 
        if(ptr != NULL && strcmp(ptr, ".bmp") == 0)   // check for bmp extension
        {
            encInfo -> stego_image_fname = argv[4];
        }
        else
        {
            printf("give correct extension for output image file \n");
            return e_failure;
        }

    }
    return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2][0] == '.')  // check for only extension
    {
        printf("give correct output file name\n");
        return e_failure;
    }
    
    char *ptr = strchr(argv[2], '.'); 
    if(ptr != NULL && strcmp(ptr, ".bmp") == 0)   // check for bmp extension
    {
        decInfo -> src_image_fname = argv[2];   // source image file name
    }
    else
    {
        printf("give correct extension for source image file \n");
        return e_failure;
    }
    if(argv[3] == NULL)  // if output file not mentioned
    {
        strcpy(decInfo->dest_fname , "decode_output");  // default output file name
        flag = 1;  // set flag
    }
    else
    {
        if(argv[3][0] == '.')  // check for only extension
        {
            strcpy(decInfo->dest_fname , "decode_output");  // default output file name
            flag = 1;  // set flag 
            return e_success;
        }

        char *pt = strchr(argv[3], '.');  // check for extension
        
        if(pt != NULL) 
        {
            *(pt) = '\0';   // remove extension for destination file name
        }
        strcpy(decInfo->dest_fname , argv[3]);  // destination file name
    }

    return e_success;
}