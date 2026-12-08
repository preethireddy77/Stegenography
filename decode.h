#ifndef DECODE_H
#define DECODE_H
#include <cstdio.h>

#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *stego_image_fname;
    FILE *fptr_src_image;  
    uint image_capacity;   

    /* Secret File Info */
    char *secret_fname;       
    FILE *fptr_secret;     
    char extn_secret_file[5]; 
    long extn_size;  
    long size_secret_file;   

} DecodeInfo;

/* Encoding function prototype */

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *encInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *encInfo);

/* Get File pointers for i/p and o/p files */
Status Open_Files(DecodeInfo *encInfo);

/* check capacity */
Status Check_Capacity(DecodeInfo *encInfo);

/* Get image size */
uint Get_image_size_for_bmp(FILE *fptr_image);

/* Get file size */
uint Get_file_size(FILE *fptr);

/* Copy bmp image header */
Status Copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Store Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *encInfo);

/*Encode extension size*/
Status decode_secret_file_extn_size(DecodeInfo *encInfo);

/* Encode secret file extenstion */
Status decode_secret_file_extn(const char *file_extn, DecodeInfo *encInfo);

/* Encode secret file size */
Status decode_secret_file_size(long file_size, DecodeInfo *encInfo);

/* Encode secret file data*/
Status decode_secret_file_data(DecodeInfo *encInfo);

/* Encode a byte into LSB of image data array */
Status decode_byte_from_lsb(char *data, char *image_buffer);

// Encode a size to lsb
Status decode_size_from_lsb(long *size,char *imageBuffer);

/* Copy remaining image bytes from src to stego image after encoding */
Status Copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif
