#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc,char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    uint img_size;
    if(argc<2)
    {
        printf("Please enter valid Arguments\n");
        printf("For Encoding:");
        printf("./a.out -e beautiful.bmp secret.txt stego.bmp\n");
        printf("For Decoding:");
        printf("./a.out -d stego.bmp\n");
        return 1;
    }
    else 
    {
            int result=check_operation_type(argv);
            if(result==e_encode)
            {
                if(read_and_validate_encode_args(argv,&encInfo)==e_success)
                {
                    printf("Doing encoding\n");
                    do_encoding(&encInfo);
                }
                else{
                    printf("Failed to encoding\n");
                }
            }
            
            else if(result==e_decode)
            {
                if(read_and_validate_decode_args(argv,&decInfo)==d_success)
                {
                    do_decoding(&decInfo);
                }
            }
            else{
                printf("enter valid option\n");
            }
    }

    // Fill with sample filenames
    /*encInfo.src_image_fname = "beautiful.bmp";
    encInfo.secret_fname = "secret.txt";
    encInfo.stego_image_fname = "stego_img.bmp";

    // Test open_files
    if (open_files(&encInfo) == e_failure)
    {
    	printf("ERROR: %s function failed\n", "open_files" );
    	return 1;
    }
    else
    {
    	printf("SUCCESS: %s function completed\n", "open_files" );
    }

    // Test get_image_size_for_bmp
    img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    printf("INFO: Image size = %u\n", img_size);

    return 0;
    */
   
}
