#ifndef DECODE_H
#define DECODE_H


#include "types.h"
#include<stdio.h>
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    FILE *fptr_stego;
    uint extn_size;
    char* stego_name;

    FILE *fptr_output;
    char output[50];
    long output_size;
    char filename[10];
    char decode_magic[30];
    char output_file[100];
} DecodeInfo;


D_Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

D_Status do_decoding(DecodeInfo *decInfo);

D_Status decode_magic_string(char*str,DecodeInfo *decInfo);

D_Status decode_secret_file_extn(char *str, DecodeInfo *decInfo);

D_Status decode_secret_file_extn_size(DecodeInfo *decInfo);

D_Status decode_secret_file_size(char*str, DecodeInfo *decInfo);

D_Status decode_secret_file_data(char*str,DecodeInfo *decInfo);

D_Status decode_data_from_image(int size,char*str,FILE*fptr_stego);

D_Status decode_byte_to_lsb(char*data, char *Buffer);

D_Status decode_size_to_lsb(int*size,char* image_buffer);
#endif