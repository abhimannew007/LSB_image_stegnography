#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include <stdlib.h>
#include <string.h>



//abhimannew k
// 24030_003
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
       // printf("999\n");
        return e_encode;
    }

    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }

    else
    {
          return e_unsupported;
    }
}

int main(int argc, char *argv[])
{
    

    int ret_val=check_operation_type(argv);
    //printf("%d",ret_val);
      
    if(ret_val==e_encode)
    {
        EncodeInfo encinfo;
        printf("***Selected Encoding**\n");

       if(read_and_validate_encode_args(argv,&encinfo)) 
       {
           printf("\nINFO : Read and validation failes\n");
           printf("\nINFO : Encoding failed \n");
            printf("\n***************\n");
           return 0;
       }
       if(do_encoding(&encinfo))
       {
            printf("\nINFO : Encoding failed \n");
            printf("\n***************\n");
            return e_success;
       }
       else
       {
            return e_success;
       }

    }
    
    if(ret_val==1)
    {
        //printf("666");
        DecodeInfo decinfo;
         if(read_and_validate_decode_args(argc,argv,&decinfo))
         {
            printf("INFO : Read and validation failes\n");
            printf("\nINFO : Decoding Failed \n");
            printf("\n***********\n");
           return 0;
         }
         if(do_decoding(&decinfo))
         {
            printf("\nINFO : Decoding Failed \n");
            printf("\n***********\n");
            return e_success;
         }
         else{
            return e_success;
         }
    }

    if(ret_val==2)
    {
        printf("INFO There is no such option present\n");
        printf("\n***********\n");
        return e_success;
    }

    
    // if (open_files(&encInfo) == e_failure)
    // {
    // 	printf("ERROR: %s function failed\n", "open_files" );
    // 	return 1;
    // }
    // else
    // {
    // 	printf("SUCCESS: %s function completed\n", "open_files" );
    // }

    // Test get_image_size_for_bmp
    // img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    // printf("INFO: Image size = %u\n", img_size);

    return 0;
}
