/*
NAME: DHANUNJAY G
BATCH: 25021G
DATE: 12-11-2025
DESCRIPTION: This project hides a secret text message or file inside an image without changing how the image looks.
            -> It uses the Least Significant Bit (LSB) method, where small changes are made in the pixel data of a .bmp image to store the secret information.

            We use:
            -> C language for coding
            -> .bmp image file as the cover image
            -> Text file (.txt) as the secret message
            -> The output image is called stego.bmp, which looks the same as the original but contains hidden data.
            -> The program is implemented using file handling, structures, functions, pointers, and bitwise operations in C.
*/

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    // Check if user has provided minimum arguments
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("For Encoding : ./a.out -e <.bmp> <secret.txt> [stego.bmp]\n");
        printf("For Decoding : ./a.out -d <stego.bmp> [output.txt]\n"); 
        return e_failure;
    }

    // Check if the first argument is "-e"
    if (strcmp(argv[1], "-e") == 0)
    {
        EncodeInfo encInfo;
        //  Validate and read command-line arguments for encoding
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            if (do_encoding(&encInfo) == e_success)
                printf("Encoding completed successfully.\n");
            else
                printf("Encoding failed.\n");
        }
        else
            printf("Invalid encode arguments.\n");
    }

    // Check if the first argument is "-d"
    else if (strcmp(argv[1], "-d") == 0)
    {
        DecodeInfo decInfo;
        // Validate and read command-line arguments for decoding
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if (do_decoding(&decInfo) == e_success)
                printf("Decoding completed successfully.\n");
            else
                printf("Decoding failed.\n");
        }
        else
            printf("Invalid decode arguments.\n");
    }

    // If the first argument is neither "-e" nor "-d"
    else
    {
        printf("Invalid option! Use -e for encode or -d for decode.\n");
    }

    return 0;
}

OperationType check_operation_type(char *argv[])
{
    // Compare input argument with "-e" to check for encoding
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    // Compare input argument with "-d" to check for decoding
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}