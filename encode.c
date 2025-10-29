#include <stdio.h>
#include "encode.h"
#include "types.h"
#include"common.h"
#include <string.h>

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
    rewind(fptr_image);

    // Return image capacity
    return width * height * 3;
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
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
OperationType check_operation_type(char *argv[])
{
    if(!strcmp(argv[1],"-e"))
    {
        return e_encode;
    }
    else if(!strcmp(argv[1],"-d"))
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
    //if(!strcmp(argv[2],".bmp"))
    if(strstr(argv[2],".bmp")!=NULL)
    {
        encInfo-> src_image_fname=argv[2];
        if(strstr(argv[3],".txt")!=NULL)
        {
            encInfo->secret_fname=argv[3];
            char *arr=strstr(argv[3],".txt");
            strcpy(encInfo->extn_secret_file,arr);
            if(argv[4]!=NULL)
            {
                if(strstr(argv[4],".bmp")!=NULL)
                {
                    encInfo->stego_image_fname=argv[4];
                    return e_success ;
                }
                else
                {
                    return e_failure;
                }
                
            }
            else{
                encInfo->stego_image_fname="stego.bmp";
                return e_success;
            }
        }
    }
    else{
        return e_failure;
    }
}
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo)==e_success)
    {
        printf("Files opened successfully\n");
        if(check_capacity(encInfo)==e_success)
        {
            printf("Capacity checked successfully\n");
            if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
            {
                printf("Bmp header copied successfully\n");
                if(encode_magic_string(MAGIC_STRING,encInfo)==e_success)
                {
                    printf("Magic string encoded successfully\n");
                    if(encode_secret_file_extn_size(encInfo->extn_secret_file, encInfo)==e_success)
                    {
                        printf("secret file extn size encoded successfully\n");
                        if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo)==e_success)
                        {
                            printf("secret file encoded successfully\n");
                            if(encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_success)
                            {
                                printf("secret file size encoded successfully\n");
                                if(encode_secret_file_data(encInfo->secret_data,encInfo)==e_success)
                                {
                                    printf("secret file data encode successfully\n");
                                    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo-> fptr_stego_image)==e_success)
                                    {
                                        fclose(encInfo->fptr_src_image);
                                        fclose(encInfo->fptr_secret);
                                        fclose(encInfo->fptr_stego_image);
                                        printf("Done Encoding\n");
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity= get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    if(encInfo->image_capacity>=(54+(2+4+4+4+encInfo->size_secret_file)*8))
    {
        return e_success;
    }
    else{
        return e_failure;
    }
}
 uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size=ftell(fptr);
    rewind(fptr);
    return size;
}
Status copy_bmp_header( FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];
    fread(arr,1,54,fptr_src_image);
    fwrite(arr,1,54,fptr_dest_image);
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_data_to_image(MAGIC_STRING, strlen(magic_string),encInfo->fptr_src_image,encInfo->fptr_stego_image);

    return e_success;
}
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char Image_Buffer[8];
    for(int i=0;i<size;i++)
    {
        fread(Image_Buffer,1,8,fptr_src_image);
        encode_byte_to_lsb(data[i], Image_Buffer);
        fwrite(Image_Buffer,1,8,fptr_stego_image);
    }
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)
    {
        int bit=(data>>(7-i))&1;
       image_buffer[i]=(image_buffer[i]&~1) | bit;
    }
    return e_success;
}
Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    char Buffer[32];
    fread(Buffer,1,32,encInfo->fptr_src_image);
    
    encode_size_to_lsb(strlen(file_extn),Buffer);
    
    fwrite(Buffer,1,32,encInfo->fptr_stego_image);
    return e_success;
}
Status encode_size_to_lsb(int size,char* image_buffer)
{
    for(int i=0;i<32;i++)
    {
        
        int bit=(size>>(31-i))&1;
       image_buffer[i]=(image_buffer[i]&~1) | bit;
    }
    
    return e_success;
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
   encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image);
   return e_success;
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buf[32];
    
    fread(buf,1,32,encInfo->fptr_src_image);
    encode_size_to_lsb(file_size,buf);
    fwrite(buf,1,32,encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_data(const char *file_data,EncodeInfo *encInfo)
{
    // fread(encInfo->secret_data,1,1,encInfo->fptr_secret);
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        fread(encInfo->secret_data,1,1,encInfo->fptr_secret);
        encode_data_to_image(encInfo->secret_data, 1,encInfo->fptr_src_image,encInfo->fptr_stego_image);
    }
    return e_success;

}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char arr1[1];
    while(fread(arr1,1,1,fptr_src))
    {
        fwrite(arr1,1,1,fptr_dest);
    }
    return e_success;
}