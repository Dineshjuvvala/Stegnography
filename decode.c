#include <stdio.h>
#include "decode.h"
#include "types.h"
#include"common.h"
#include <string.h>
#include<stdlib.h>

D_Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2],".bmp")!=NULL)
    {
        decInfo->fptr_stego=fopen(argv[2],"r");
        if (decInfo->fptr_stego==NULL)
        {
            printf("File not opened\n");
            return d_failure;
        }
        

        decInfo->stego_name=argv[2];
        if(argv[3]!=NULL)
        {
            if(strstr(argv[3],".txt")!=NULL)
            {
                //strtok(argv[3],'.');
                strcpy(decInfo->filename,strtok(argv[3],"."));
                printf("%s",decInfo->filename);
                return d_success;
            }
            else{
                return d_failure;
            }
        }
        else{
            strcpy(decInfo->filename,"output");
            return d_success;
        }
    }
}

D_Status do_decoding(DecodeInfo *decInfo)
{
    fseek(decInfo->fptr_stego,54,SEEK_SET);
    char * str=malloc(1*sizeof(char));
    if(decode_magic_string(str,decInfo)==d_success)
    {
        printf("Magic String Decoded Successfully\n");
        if(decode_secret_file_extn_size(decInfo)==d_success)
        {
            printf("Secret file extn size decoded successfully\n");
            if(decode_secret_file_extn(str,decInfo)==d_success)
            {
                printf("Secret file extn decoded successfully\n");
             if(decode_secret_file_size(str,decInfo)==d_success)
             {
                printf("Secret file size decoded successfully\n");
                free(str);
                if(decode_secret_file_data(str,decInfo)==d_success)
                {
                    printf("Secret file data decoded successfully\n");
                    FILE *sptr=fopen(decInfo->filename,"w");
                    if(sptr==NULL)
                    {
                        printf("File not opened\n");
                        
                    }
                    for(int i=0;i<decInfo->output_size;i++)
                        {
                            fprintf(sptr,"%c",decInfo->output[i]);
                        }
                        fclose(sptr);
                        fclose(decInfo->fptr_stego);
                        printf("Done decoding\n");
                }
            }
        }

    }
}
}

D_Status decode_magic_string(char*str,DecodeInfo *decInfo)
{
    str=realloc(str,strlen(MAGIC_STRING)*sizeof(char));
    decode_data_from_image(strlen(MAGIC_STRING),str,decInfo->fptr_stego);
    strcpy(decInfo->decode_magic,str);
    if(!strcmp(decInfo->decode_magic,MAGIC_STRING))
    {
        
        return d_success;
    }
    else{
        return d_failure;
    }
}
D_Status decode_data_from_image(int size,char*str,FILE*fptr_stego)
{
    char Buffer[8];
    unsigned char ch=0;
    char *cptr=&ch;
    for(int i=0;i<size;i++)
    {
        fread(Buffer,1,8,fptr_stego);
        decode_byte_to_lsb(cptr,Buffer);
        str[i]=*cptr;
    }
    return d_success;
}
 D_Status decode_byte_to_lsb(char*data, char *Buffer)
 {
    unsigned char ch=0;
    for(int i=0;i<8;i++)
    {
        ch=ch | ((Buffer[i]&1)<<(7-i));
    }
    *data=ch;
    return d_success;
 }
 D_Status decode_secret_file_extn_size(DecodeInfo *decInfo)
 {
    char Buffer[32];
    int size=0;

    fread(Buffer,1,32,decInfo->fptr_stego);
    decode_size_to_lsb(&size,Buffer);
    decInfo->extn_size=size;
    return d_success;
 }
 D_Status decode_size_to_lsb(int*size,char* image_buffer)
 {
    int size1=0;
    for(int i=0;i<32;i++)
    {
        size1=size1|((image_buffer[i]&1)<<(31-i));
    }
    *size=size1;
    return d_success;
 }
 D_Status decode_secret_file_size(char*str, DecodeInfo *decInfo)
 {
    
    char buffer[32];
    fread(buffer,1,32,decInfo->fptr_stego);
    int size=0;
    decode_size_to_lsb(&size,buffer);
    decInfo->output_size=size;
    return d_success;

 }
 D_Status decode_secret_file_data(char*str,DecodeInfo *decInfo)
 {
    str=realloc(str,decInfo->extn_size*sizeof(char));
    decode_data_from_image(decInfo->output_size,str,decInfo->fptr_stego);
    strcpy(decInfo->output,str);
    return d_success;
 }
 D_Status decode_secret_file_extn( char *str, DecodeInfo *decInfo)
 {
    str=realloc(str,decInfo->extn_size*sizeof(char));
    decode_data_from_image(decInfo->extn_size,str,decInfo->fptr_stego);
    strcat(decInfo->filename,str);
    return d_success;
 }