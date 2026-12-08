#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"


Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
     if(argv[2]==NULL)
{
    return e_failure;
    }
    if(strstr(argv[2],".bmp")!=NULL)
    {
     decInfo->stego_image_fname=argv[2];
    }
    else
      {
        return e_failure;
     }

    if(argv[3]!=NULL)
    {
    decInfo->secret_fname=argv[3];
    }
    else
  {
        decInfo->secret_fname="decoded";
     }

    return e_success;
}

Status Open_Files(DecodeInfo *decInfo)
{
    // // Src Image file
    decInfo->fptr_src_image = fopen(decInfo->stego_image_fname, "rb");
    // Do Error handling
    if (decInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

        return e_failure;
    }
    return e_success;
}
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data=0;
    // write logic to encode the char
    for(int i=0;i<8;i++){
        *data=(*data<<1)|(image_buffer[i]&1);
    }
    return e_success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    // char buffer[8];
    char buffer[8];
    char ch;
    //step 1 -> read 8 bytes from source file
    for(int i=0;i<strlen(magic_string);i++){
     fread(buffer,8,1,decInfo->fptr_src_image);
    //step 2 -> call encode_byte_to_lsb(magic_string[i], buffer)
     decode_byte_from_lsb(&ch,buffer);
    //step 3 -> write the buffer into dest file
    if(ch!=magic_string[i]){
        return e_failure;
    }
    }
    // repeat this for strlen(magic_string) times from step 1
     return e_success;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    
    // char buffer[32];
     char buffer[32];
    //step 1 -> read 32 bytes from source file
     fread(buffer,32,1,decInfo->fptr_src_image);
    //step 2 -> call encode_size_to_lsb(size, buffer)
     decode_size_from_lsb(&decInfo->extn_size,buffer);
    //step 3 -> write the buffer into dest file
     return e_success;
}

Status decode_size_from_lsb(long *size,char *imageBuffer)
{
    *size=0;
    // write logic to encode the int
    for(int i=0;i<32;i++){
        *size=(*size<<1)|(imageBuffer[i]&1);
    }
    return e_success;
}

Status decode_secret_file_extn(const char *file_extn, DecodeInfo *decInfo)
{
    // char buffer[8];
     char buffer[8];
     for(int i=0;i<decInfo->extn_size;i++){
    //step 1 -> read 8 bytes from source file
     fread(buffer,8,1,decInfo->fptr_src_image);
    //step 2 -> call encode_byte_to_lsb(file_extn[i], buffer)
     decode_byte_from_lsb(&decInfo->extn_secret_file[i],buffer);
    //step 3 -> write the buffer into dest file
}
decInfo->extn_secret_file[decInfo->extn_size]='\0';
    // repeat this for strlen(file_extn) times from step 1  
    return e_success; 
}

Status decode_secret_file_size(long file_size, DecodeInfo *decInfo)
{
    // char buffer[32];
      char buffer[32];
    //step 1 -> read 32 bytes from source file
     fread(buffer,32,1,decInfo->fptr_src_image);
    //step 2 -> call encode_size_to_lsb(file_size, buffer)
     decode_size_from_lsb(&decInfo->size_secret_file,buffer);
    //step 3 -> write the buffer into dest file
     return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;
    //step 1 -> read secret data from file and store it into encInfo -> secret_data
    // char buffer[8];
      char buffer[8];
    //step 2 -> read 8 bytes from source file
    for(int i=0;i<decInfo -> size_secret_file;i++){
      fread(buffer,8,1,decInfo->fptr_src_image);
    //step 3 -> call encode_byte_to_lsb(encInfo -> secret_data[i], buffer)
      decode_byte_from_lsb(&ch,buffer);
    //step 4 -> write the buffer into dest file
      fwrite(&ch,1,1,decInfo->fptr_secret);
    }
    return e_success;
    // repeat this for strlen(encInfo -> size_secret_file) times from step 2
}
Status do_decoding(DecodeInfo *decInfo)
{
   //step 1 -> check open_files(encInfo) is returning e_success or not
            //no -> print error return e_failure
            //yes -> print success and goto next step
            if(!(Open_Files(decInfo)==e_success))
            {
                printf("file is not opening\n");
                return e_failure;
            }
            else{
                printf("file opened successfully\n");
            }
    fseek(decInfo->fptr_src_image,54,SEEK_SET);
    if(decode_magic_string(MAGIC_STRING,decInfo)==e_failure){
        printf("Magic string mismatch\n");
        return e_failure;
    }
    printf("magic string decoded successfully\n");
    decode_secret_file_extn_size(decInfo);
    decode_secret_file_extn(decInfo->extn_secret_file,decInfo);
    char output_fname[100];
    strcpy(output_fname, decInfo->secret_fname);
    strcat(output_fname, decInfo->extn_secret_file);
    decInfo->fptr_secret = fopen(output_fname, "wb");
    if(decInfo->fptr_secret == NULL)
    {
    printf("Unable to create output file\n");
    return e_failure;
    }
    decode_secret_file_size(decInfo->size_secret_file,decInfo);
    decode_secret_file_data(decInfo);
    fclose(decInfo->fptr_src_image);
    fclose(decInfo->fptr_secret);
    return e_success;
        }

