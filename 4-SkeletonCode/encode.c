#include <stdio.h>
#include "encode.h"
#include <string.h>
#include "types.h"
#include "common.h"

/* Read and validate Encode args from argv */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    printf("------------------------------------------------------------\n");
    printf("    STEGANOGRAPHY - ENCODING PROCESS STARTED    \n");            // Added header
    printf("------------------------------------------------------------\n\n");
    
    // Checking minimum required arguments
    if (argv[2] == NULL || argv[3] == NULL)
    {
        printf("Error: Invalid arguments.\n");
        printf("Usage: ./a.out -e <.bmp file> <secret file> [output.bmp]\n");
        return e_failure;
    }
    
    // Validating the source BMP file
    if(strstr(argv[2], ".bmp") != NULL)
    {
        printf("Input Image File        : %s\n", argv[2]);
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("Error: Input image is not .bmp is not file\n");
        return e_failure;
    }
   
    // Validating the secret file extension (can be .txt, .c or .bmp)
    if(strstr(argv[3], ".txt") || strstr(argv[3], ".c") || strstr(argv[3], ".bmp"))  
    {
        encInfo->secret_fname = argv[3];
        printf("Secret File             : %s\n", argv[3]);
    }
    else
    {
        printf("Error: Invalid secret file formate.\n");
        return e_failure;
    }

    // Handling output file name — default is “stego.bmp”
    if(argv[4] == NULL)
    {
           encInfo->stego_image_fname = "stego.bmp";
           printf("Using default file name stego.bmp\n");
    }
    else if(strstr(argv[4], ".bmp") != NULL)
    {
        printf("Output File         : %s\n", argv[4]);
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        printf("Error: Invalid output file name (Output file must have .bmp extension.)\n");
        return e_failure;
    }
    printf("------------------------------------------------------------\n");
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)// Calling all the funntions
{
    printf("    FILE OPERATIONS\n");
    printf("------------------------------------------------------------\n");

    // Opening all files
    if(open_files(encInfo) != e_success)
    {
        printf("Error: Unable to open files.\n");
        return e_failure;
    }
    printf("Secret file opened successfully\n");

    // Checking image capacity to hide data
    if(check_capacity(encInfo) != e_success)
    {
        printf("Error: Image size is not sufficient for encoding.\n");
        return e_failure;
    }
    printf("Image capacity check done.\n");

    // Copying BMP header to new stego image
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("Error: Failed to copy BMP header.\n");
        return e_failure;
    }
    printf("BMP header copied successfully.\n");

    fseek(encInfo->fptr_src_image, 54, SEEK_SET);  // ensure encoding starts after header

    printf("\n------------------------------------------------------------\n");
    printf("    ENCODING STEPS\n");
    printf("------------------------------------------------------------\n");

    // Encoding magic string
    if(encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        printf("Error: Failed to encode magic string.\n");
        return e_failure;
    }
    printf("Magic string encoded.\n");
    
    // Getting file extension (example .txt)
    char *file_extn = strchr(encInfo->secret_fname, '.');
    if(file_extn == NULL)
    {
        printf("Error: No file extension found in secret file.\n");
        return e_failure;
    }

    // Encoding file extension size and name
    if(encode_secret_file_extn_size(file_extn, encInfo) != e_success)
    {
        printf("Error: Failed to encode secret file extension size.\n");
        return e_failure;
    }
    printf("Secret file extension size encoded.\n");

    if(encode_secret_file_extn(file_extn, encInfo) != e_success)
    {
        printf("Error: Failed to encode secret file extension.\n");
        return e_failure;
    }
    printf("Encoded secret file extension successfully.\n");

    printf("Secret file size to encode = %ld bytes\n", encInfo->size_secret_file);

    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        printf("Error: Failed to encode secret file size.\n");
        return e_failure;
    }
    printf("Secret file size encoded.\n");

    // Encoding actual data
    if(encode_secret_file_data(encInfo) != e_success)
    {
        printf("Error: Failed to encode secret file data.\n");
        return e_failure;
    }
    printf("Secret file data encoded.\n");

    // Copying remaining image data
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("Error: Failed to copy remaining image data.\n");
        return e_failure;
    }
    printf("Copied remaining image data successfully.\n");

    printf("------------------------------------------------------------\n");
    printf("ENCODING COMPLETED SUCCESSFULLY\n");
    printf("Stego image generated: %s\n", encInfo->stego_image_fname); 
    printf("------------------------------------------------------------\n");
    return e_success; 
} 

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");  // Opening image for reading

    // Do Error handling
    if(encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");  // Printing system error
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");  // Opening secret file

    // Do Error handling
    if(encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");  // Creating output image
    // Do Error handling
    if(encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    // No failure return e_success
    return e_success;
}

/* check capacity */
Status check_capacity(EncodeInfo *encInfo)
{
    // Getting the size of the image.
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    // Getting the size of the secret file.
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    // If image has enough space or not
    if(encInfo->image_capacity >= (54 + (strlen(MAGIC_STRING) + 4 + 4 + 4 + encInfo->size_secret_file)*8))
    {
        return e_success;
    }
    return e_failure; 
}

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);  // Moving pointer to end
    uint size = ftell(fptr);  // Get position = size
    rewind(fptr);  // Return to start
    return size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[54];   // Buffer for header

    fseek(fptr_src_image, 0, SEEK_SET);
    fread(buffer, 1, 54, fptr_src_image);  // Reads 54 bytes
    fwrite(buffer, 1, 54, fptr_stego_image);  // Write header to output

    fseek(fptr_stego_image, 54, SEEK_SET);

    int res = ftell(fptr_stego_image);

    if(res == 54)
    {
        return e_success;  // Done
    }
    else
    {
        return e_failure;
    }
}

/* Store Magic String */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char image_buffer[8];  // Buffer of 8 bytes

    for(int i = 0; i < strlen(magic_string); i++)
    {
        fread(image_buffer, 8, 1, encInfo->fptr_src_image);   // Read 8 bytes from image
        encode_byte_to_lsb(magic_string[i], image_buffer);   // Encode char in LSB
        fwrite(image_buffer, 8, 1, encInfo->fptr_stego_image);   // Writing back encoded bytes
    }
    return e_success;  // Done
}

Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    char image_buffer[32];

    fread(image_buffer, 32, 1, encInfo->fptr_src_image);   // Read 8 bytes from image
    encode_int_to_lsb(strlen(file_extn), image_buffer);
    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);

    return e_success;
}

/* Encode secret file extenstion */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    for (int i = 0; i < strlen(file_extn); i++)
    {
        char image_buffer[8];  // Temporary buffer to store 8 bytes of image data

        fread(image_buffer, 1, 8, encInfo->fptr_src_image);  // Read 8 bytes from the source image file
        encode_byte_to_lsb(file_extn[i], image_buffer);  // Encode one character of the file extension into LSBs of 8 image bytes
        fwrite(image_buffer, 1, 8, encInfo->fptr_stego_image);  // Write the modified 8 bytes to the stego image
    }
    return e_success;
}

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];  // Temporary buffer to hold 32 bytes from the image
    fread(image_buffer, 32, 1, encInfo->fptr_src_image);  // Read 32 bytes
    encode_int_to_lsb((int)file_size, image_buffer);  // Encode the file size into the 32 LSBs of image bytes
    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);  // Writing the modified 32 bytes back to the stego image

    return e_success;
}

/* Encode secret file data*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch, buffer[8];  // 'ch' to store one character from secret file, 'buffer' to store 8 image bytes

    // Loop until the end of the secret file
    while(fread(&ch, 1, 1, encInfo->fptr_secret)) 
    {
        fread(buffer, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(ch, buffer);  // Encode that 1 character into 8 image bytes
        fwrite(buffer, 1, 8, encInfo->fptr_stego_image);
    }
    return e_success;
}

/* Encode function, which does the real encoding */
Status encode_int_to_lsb(int data, char *image_buffer)  // 32 byte
{
    char bit_data;  // Variable to hold each extracted bit from data

    for(int i = 31; i >= 0; i--)
    {
        bit_data = (( data >> i) & 1);  // Extracting the i-th bit from data

        image_buffer[31 - i] = image_buffer[31- i] & (~1);  // Clearing the LSB of the current image byte
        image_buffer[31 - i] = image_buffer[31 - i] | bit_data;  // Set the LSB with the extracted bit
    }
    return e_success;
}

/* Encode a byte into LSB of image data array */
Status encode_byte_to_lsb(char data, char *image_buffer)  // 8 byte
{
    char bit_data;  // Variable to hold each bit of the data byte

    for(int i = 7; i >= 0; i--)
    {
        bit_data = (( data >> i) & 1);  // Extracting the i-th bit 

        image_buffer[7 - i] = image_buffer[7 - i] & (~1);  // Clear the least significant bit of that image byte
        image_buffer[7 - i] = image_buffer[7 - i] | bit_data;  // Store the bit in the LSB of image byte
    }
    return e_success;
}

/* Copy remaining image bytes from src to stego image after encoding */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;  // Variable to store each byte from source image

     // Copy until end of file
    while ((ch = fgetc(fptr_src)) != EOF)  // Read each remaining byte from source image
    {
        fputc(ch, fptr_dest);  // Write the same byte to stego image
    }
    return e_success;
}