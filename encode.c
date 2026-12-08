
#include <cstdio>
#include <cstring>
#include "encode.h"
#include "types.h"
#include "common.h"

using namespace std;

// Get BMP image size
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    return width * height * 3;
}

// Get file size
uint get_file_size(FILE *fptr)
{
    long size;

    fseek(fptr, 0, SEEK_END);
    size = ftell(fptr);
    rewind(fptr);

    return size;
}

// Read and validate encoding arguments
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    if (strrchr(argv[3], '.') != NULL)
    {
        encInfo->secret_fname = argv[3];

        const char *ext = strrchr(argv[3], '.');
        strncpy(encInfo->extn_secret_file, ext, 4);
        encInfo->extn_secret_file[4] = '\0';
    }
    else
    {
        return e_failure;
    }

    if (argv[4] != NULL)
    {
        if (strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = (char *)"stego.bmp";
    }

    return e_success;
}

// Open files
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image =
        fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Unable to open image file\n");
        return e_failure;
    }

    encInfo->fptr_secret =
        fopen(encInfo->secret_fname, "rb");

    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Unable to open secret file\n");
        return e_failure;
    }

    encInfo->fptr_stego_image =
        fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Unable to create output file\n");
        return e_failure;
    }

    return e_success;
}

// Check capacity
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file =
        get_file_size(encInfo->fptr_secret);

    long required =
        16 + 32 +
        strlen(encInfo->extn_secret_file) * 8 +
        32 + encInfo->size_secret_file * 8;

    if (encInfo->image_capacity >= required)
        return e_success;

    return e_failure;
}

// Copy BMP header
Status copy_bmp_header(FILE *fptr_src_image,
                       FILE *fptr_dest_image)
{
    char buffer[54];

    rewind(fptr_src_image);

    if (fread(buffer, 1, 54, fptr_src_image) != 54)
        return e_failure;

    if (fwrite(buffer, 1, 54, fptr_dest_image) != 54)
        return e_failure;

    return e_success;
}

// Encode one byte into LSBs
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        image_buffer[i] =
            (image_buffer[i] & 0xFE) |
            ((data >> (7 - i)) & 1);
    }

    return e_success;
}

// Encode an integer size into LSBs
Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for (int i = 0; i < 32; i++)
    {
        imageBuffer[i] =
            (imageBuffer[i] & 0xFE) |
            ((static_cast<unsigned int>(size) >> (31 - i)) & 1);
    }

    return e_success;
}

// Encode magic string
Status encode_magic_string(const char *magic_string,
                           EncodeInfo *encInfo)
{
    char buffer[8];

    for (size_t i = 0; i < strlen(magic_string); i++)
    {
        if (fread(buffer, 1, 8,
                  encInfo->fptr_src_image) != 8)
            return e_failure;

        encode_byte_to_lsb(magic_string[i], buffer);

        if (fwrite(buffer, 1, 8,
                   encInfo->fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

// Encode extension size
Status encode_secret_file_extn_size(int size,
                                    EncodeInfo *encInfo)
{
    char buffer[32];

    if (fread(buffer, 1, 32,
              encInfo->fptr_src_image) != 32)
        return e_failure;

    encode_size_to_lsb(size, buffer);

    if (fwrite(buffer, 1, 32,
               encInfo->fptr_stego_image) != 32)
        return e_failure;

    return e_success;
}

// Encode secret file extension
Status encode_secret_file_extn(const char *file_extn,
                               EncodeInfo *encInfo)
{
    char buffer[8];

    for (size_t i = 0; i < strlen(file_extn); i++)
    {
        if (fread(buffer, 1, 8,
                  encInfo->fptr_src_image) != 8)
            return e_failure;

        encode_byte_to_lsb(file_extn[i], buffer);

        if (fwrite(buffer, 1, 8,
                   encInfo->fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

// Encode secret file size
Status encode_secret_file_size(long file_size,
                               EncodeInfo *encInfo)
{
    char buffer[32];

    if (fread(buffer, 1, 32,
              encInfo->fptr_src_image) != 32)
        return e_failure;

    encode_size_to_lsb(static_cast<int>(file_size), buffer);

    if (fwrite(buffer, 1, 32,
               encInfo->fptr_stego_image) != 32)
        return e_failure;

    return e_success;
}

// Encode secret file data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char buffer[8];

    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        if (fread(buffer, 1, 8,
                  encInfo->fptr_src_image) != 8)
            return e_failure;

        encode_byte_to_lsb(ch, buffer);

        if (fwrite(buffer, 1, 8,
                   encInfo->fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

// Copy remaining image data
Status copy_remaining_img_data(FILE *fptr_src,
                               FILE *fptr_dest)
{
    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
            return e_failure;
    }

    return e_success;
}

// Perform encoding
Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) != e_success)
    {
        printf("File opening failed\n");
        return e_failure;
    }

    printf("Files opened successfully\n");

    if (check_capacity(encInfo) != e_success)
    {
        printf("Insufficient image capacity\n");
        return e_failure;
    }

    printf("Image capacity is sufficient\n");

    if (copy_bmp_header(encInfo->fptr_src_image,
                        encInfo->fptr_stego_image) != e_success)
        return e_failure;

    if (encode_magic_string(MAGIC_STRING, encInfo) != e_success)
        return e_failure;

    if (encode_secret_file_extn_size(
            strlen(encInfo->extn_secret_file), encInfo) != e_success)
        return e_failure;

    if (encode_secret_file_extn(
            encInfo->extn_secret_file, encInfo) != e_success)
        return e_failure;

    if (encode_secret_file_size(
            encInfo->size_secret_file, encInfo) != e_success)
        return e_failure;

    if (encode_secret_file_data(encInfo) != e_success)
        return e_failure;

    if (copy_remaining_img_data(
            encInfo->fptr_src_image,
            encInfo->fptr_stego_image) != e_success)
        return e_failure;

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    printf("Encoding completed successfully\n");

    return e_success;
}
