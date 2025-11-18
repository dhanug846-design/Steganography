#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"
#include "decode.h"
#include "common.h"

/*Read and validate the decoding argivements*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    printf("------------------------------------------------------------\n");
    printf("    STEGANOGRAPHY - DECODING PROCESS STARTED\n"); // Displaying process start heading           
    printf("------------------------------------------------------------\n");

    printf("SELECTED DECODING\n");

    // Checking if the user provided the minimum required arguments
    if (argv[2] == NULL)
    {
        printf("Invalid, please pass the valid arguments (file names)\nstego.bmp is compulsory\n");
        return e_failure;
    }
    // checking .bmp file is present or not
    if (strstr(argv[2], ".bmp") != NULL)
    {
        printf("Stego Image File        : %s\n", argv[2]);  // To display file name
        decInfo->stego_image_fname = argv[2];  // To store filename in structure
    }
    else
    {
        printf("Error: provided file is not .bmp file.\n");
        return e_failure;
    }

    /*checking output.txt/.c/.sh file is present or not if not create by default*/
    if (argv[3] == NULL)
    {
        decInfo->out_fname = "deafult.txt";  // To set default name
        printf("Output file name is not provided.\nUsing deafult: deafualt.txt\n");
    }
    else if (strstr(argv[3], ".txt") || strstr(argv[3], ".c") || strstr(argv[3], ".sh"))
    {
        decInfo->out_fname = argv[3];  // To store provided name
        printf("Output File             : %s\n", argv[3]);  // To print file name 
    }
    else
    {
        printf("Invalid output file formate.\n");
        return e_failure;
    }
    FILE *fptr = fopen(decInfo->stego_image_fname, "rb");
    if (fptr == NULL)
    {
        printf("Error: Stego file is not present.\n");
        return e_failure;  
    }
    fclose(fptr);

    return e_success;
}

/*open the files stego.bmp output.txt*/
Status open_files_decoding(DecodeInfo *decInfo)
{
    printf("------------------------------------------------------------\n");
    printf("    FILE OPERATIONS\n");
    printf("------------------------------------------------------------\n");

    // Open Stego file in read mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if(decInfo->fptr_stego_image == NULL)
    {
        printf("Error: Unable to open stego image file.\n");
        return e_failure;
    }
    else
    {
        printf("Stego file is opened\n");  // File opened successfully
    }

    // Open output  file in write mode
    decInfo->fptr_out_image = fopen(decInfo->out_fname, "wb");

    if(decInfo->fptr_out_image == NULL)
    {
        printf("Error: Output file could not created.\n");
        return e_failure;
    }
    else
    {
        printf("Output file is created\n");
    }

    return e_success; // if all files are opend
}

/*Start doing decoding*/
Status do_decoding(DecodeInfo *decInfo)
{
    printf("\n------------------------------------------------------------\n");
    printf("    DECODING STEPS\n");
    printf("------------------------------------------------------------\n");

    if(open_files_decoding(decInfo) == e_success) // open files function call
    {
        if(decode_magic_string_size(decInfo->ch_buf, decInfo) == e_success) // decode magic string size function call
        {
            printf("Magic string size verified.\n");

            if(decode_magic_string(decInfo->ch_buf, decInfo->magic_string_size, decInfo) == e_success) // decode magic string function call
            {
                printf("Magic string verified.\n");

                if(decode_secret_file_extn_size(decInfo) == e_success) // decode secret file extension size function call
                {
                    printf("Secret file extension size decoded.\n");

                    if(decode_secret_file_extn(decInfo->size_secret_file_extn, decInfo) == e_success) // decode secret file extension function call
                    {
                        printf("Secret file extension decoded.\n");

                        if(check_output_file_extension(decInfo) == e_success)
                        {
                            printf("Output file extension verified.\n");

                            if(decode_secret_file_size(decInfo->size_secret_file, decInfo) == e_success) // decode secret file size function call
                            {
                                printf("Secret file size decoded.\n");

                                if(decode_secret_file_data(decInfo->size_secret_file, decInfo) == e_success) // Decode secret data function call
                                {
                                    printf("Secret file data decoded successfully.\n");
                                    printf("------------------------------------------------------------\n");
                                    printf("DECODING COMPLETED SUCCESSFULLY\n");
                                    printf("Output file generated: %s\n", decInfo->out_fname); 
                                    printf("------------------------------------------------------------\n");

                                    return e_success;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return e_failure;
}

/* Decode magic string size */
Status decode_magic_string_size(char *magic_string, DecodeInfo *decInfo)
{
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);  // To skip BMP header
    decInfo->magic_string_size = strlen(MAGIC_STRING);  // Counts magic string size
    return e_success;
}

Status decode_magic_string(char *magic_string, unsigned int size, DecodeInfo *decInfo)
{  
    for(int i = 0; i < size; i++)
    {
        fread(decInfo->ch_buf, 1, 8, decInfo->fptr_stego_image);  // To read 8 bytes from image
        decInfo->decode_ch = decode_byte_to_lsb(decInfo->ch_buf, decInfo);  // To decode single character
        decInfo->data[i] = decInfo->decode_ch;  // To store decoded char
    }
    decInfo->data[size] = '\0';

    return e_success;
}


/*decode size from lsb*/
unsigned int decode_size_to_lsb(unsigned char buffer[])
{
    unsigned int data = 0;  // Variable to store decoded number

    for(int i = 0; i < 32; i++)
    {
        data = (data << 1) | (buffer[i] & 1); // decode size from lsb
    }
    return data;  // Return final integer value
}

/*Decode byte from lsb */
char decode_byte_to_lsb(char *arr, DecodeInfo *decInfo)
{

    unsigned char data = 0; //  temp unsigned char

    for(int i = 0; i < 8; i++)
    {
        data = (data << 1) | (arr[i] & 1); // decode size from lsb
    }
    return data;  // To return decoded character
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    fread(decInfo->arr1, 1, 32, decInfo->fptr_stego_image); // read 32 byte from stego.bmp file
    decInfo->size_secret_file_extn = decode_size_to_lsb(decInfo->arr1);  // To decode integer size
    printf("Decoded size of secret file extension: %u\n", decInfo->size_secret_file_extn);  // To display result

    return e_success;
}
Status decode_secret_file_extn(int size, DecodeInfo *decInfo)
{
    for(int i = 0; i < size; i++)
    {
        fread(decInfo->ch_buf, 1, 8, decInfo->fptr_stego_image);
        decInfo->decode_ch = decode_byte_to_lsb(decInfo->ch_buf, decInfo);  // To decode one character
        decInfo->data[i] = decInfo->decode_ch;  // To store in buffer
    }
    return e_success;
}
Status decode_secret_file_size(unsigned int file_size, DecodeInfo *decInfo)
{
    fread(decInfo->arr1, 1, 32, decInfo->fptr_stego_image); // read 32 byte from stego.bmp file
    decInfo->size_secret_file = decode_size_to_lsb(decInfo->arr1);   // To decode integer
    printf("Decoded secret file size: %u\n", decInfo->size_secret_file);  // To print decoded size

    return e_success;
}

Status decode_secret_file_data(unsigned int size, DecodeInfo *decInfo)
{
    char ch;  // Temp variable for character
    
    for(int i = 0; i < size; i++)
    {
        fread(decInfo->ch_buf, 1, 8, decInfo->fptr_stego_image);
        ch = decode_byte_to_lsb(decInfo->ch_buf, decInfo);  // To decode one byte
        fputc(ch, decInfo->fptr_out_image);  // To write in output file

        decInfo->data[i] = ch;  // To store in buffer

    }
    decInfo->data[size] = '\0';  // To terminate

    return e_success;
}

/*checking extension*/
Status check_output_file_extension(DecodeInfo *decInfo)
{

    if(decInfo->out_fname == NULL)  // Check if output name exists r not
    {
        printf("Output filename is NULL.\n");  // Error r warning
        return e_failure;
    }

    char temp[50];  // Temporary buffer
    char *token;  // To splitting/dividing string

    strcpy(temp, decInfo->out_fname);  // To copy file name to temp

    token = strtok(temp, ".");  // To split name at '.'

    if(token == NULL)
    {
        strcpy(temp, decInfo->out_fname); 
    }
    sprintf(decInfo->final_output, "%s.txt", token);  // Append .txt extension

    if (decInfo->fptr_out_image)  // if output file already open
    {
        fclose(decInfo->fptr_out_image);  // .Close it
    }

    decInfo->fptr_out_image = fopen(decInfo->final_output, "wb");
    if (decInfo->fptr_out_image == NULL)
    {
        perror("fopen");
        printf("Error: Unable to create file %s\n", decInfo->final_output);
        return e_failure;
    }
    printf("Output filename changed automatically to: %s\n", decInfo->final_output);  // To notify user

    return e_success;  // Success
}
