#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"
#include <string.h>
#include <stdlib.h>
#include <unistd.h>


Status read_and_validate_decode_args(int argc,char *argv[], DecodeInfo *decInfo)
{
    //printf("%d",argc);

    if(argv[2]!=NULL)
    {
        char *ch;
        if(ch=strstr(argv[2],"."))
        {
            if(strcmp(ch,".bmp")==0)
            {
                decInfo->out_stego_image_fname=argv[2];
            }
            else
            {
                sleep(1);
                printf("INFO : Source file is not .bmp file\n");
                return e_failure;
            }
        }
        //printf("INFO : there is no out put file name\n Please enter a file name without extension\n ");
        // scanf(" %s",decInfo->out_secret_fname);
    }
    else
    {
        sleep(1);
        printf("\nINFO : There is no source file\n");
        return e_failure;
    }
    if(argv[3]!=NULL)
    {
        if(strstr(argv[3],"."))
        {
            sleep(1);
            printf("no  '.'  is allowed extension will be obtained from secret file");
            return e_failure;
        }
        else
        {
            decInfo->out_secret_fname=argv[3];
        }
    }
    else
    {
        char *ptr;
        sleep(1);
        printf("\nINFO : there is no out put file name\n Please enter a file name without extension\n ");
        scanf(" %s",ptr);
        decInfo->out_secret_fname=ptr;
        //printf("%s\n",decInfo->out_secret_fname);
    }
    return e_success;
}

Status open_staged_files(DecodeInfo *decInfo)
{
    decInfo->fptr_out_stego_image= fopen(decInfo->out_stego_image_fname, "rb");
    // Do Error handling
    if (decInfo->fptr_out_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "INFO: Unable to open file %s\n", decInfo->out_stego_image_fname);

    	return e_failure;
    }
    else{
        sleep(1);
        printf("\nINFO: Opened staged file\n");
        
    }
    return e_success;
}
char decode_lsb_to_byte( char *image_buffer)
{
    char ch;
    ch &= 0x00;
    for(int i=7;i>=0;i--)
    {
        
        image_buffer[i] &=0x01;
        ch |= (image_buffer[i]<<i);
    }
    return ch;
}
Status decode_image_to_data(char *data, int size, FILE *fptr_out_stego_image)
{
   // fseek(fptr_out_stego_image,54,SEEK_SET);
    char image_buffer[8];
    char ch;
    int i=0;
    for(i=0;i<size;i++)
    {
       
       fread(image_buffer,8,1,fptr_out_stego_image);
       ch=decode_lsb_to_byte(image_buffer);
       
       data[i]=ch;

    }
    data[i]='\0';
    return e_success;

    
    
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{
    char *image_buff;
    fseek(decInfo->fptr_out_stego_image,54,SEEK_SET);
    if(decode_image_to_data(image_buff,2,decInfo->fptr_out_stego_image))
    {
        sleep(1);
       printf("\nINFO : Error occured in decode image to data \n");
       return e_failure;
    }
    if(strcmp(magic_string,image_buff)==0)
    {
        sleep(1);
        printf("\nINFO : Magic string is present\n");
        return e_success;
    }
    else
    {
        sleep(1);
        printf("\nINFO : Magic string is not present\n");
        return e_failure;
    }
    
}

uint decode_lsb_to_size(char *image_buffer)
{
    uint data=0;
    for(int i=31;i>=0;i--)
    {
        image_buffer[i] &= 0x01;
        data |= image_buffer[i]<<i;
    }
    //printf("%d\n",data);
    return data;
}

Status decode_extension_file_size( DecodeInfo *decInfo)
{
    char buffer[32];
    
    fread(buffer,1,32,decInfo->fptr_out_stego_image);
    
    decInfo->out_secret_ext_size=decode_lsb_to_size(buffer);
    //printf("%d\n",decInfo->out_secret_ext_size);

    if(decInfo->out_secret_ext_size!=0)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }

}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    //const char ext[decInfo->out_secret_ext_size];
    char *image_buff;
    if(decode_image_to_data(image_buff,decInfo->out_secret_ext_size,decInfo->fptr_out_stego_image))
    {
          return e_failure;
    }
    else
    {
        decInfo->out_secret_ext=image_buff;
        //printf(" %s",decInfo->out_secret_ext);
        return e_success;
    }
    

}

Status create_and_open_out_file(DecodeInfo *decInfo)
{
    strcpy(decInfo-> out_file,decInfo->out_secret_fname);
    strcat(decInfo-> out_file,decInfo->out_secret_ext);

    //printf("%s",decInfo-> out_file);

    decInfo->fptr_out_secret = fopen(decInfo-> out_file, "wb");
    
    if (decInfo->fptr_out_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo-> out_file);

    	return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO: Opened secret.txt\n");
        return e_success;
    }
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    
    fread(buffer,1,32,decInfo->fptr_out_stego_image);

    decInfo->size_out_secret_file=decode_lsb_to_size(buffer);
    //printf("**%d\n",decInfo->size_out_secret_file);
    if(decInfo->size_out_secret_file==0)
    {
        sleep(1);
        printf("\nINFO : NO such size\n");
        return e_failure;
    }
    else
    {
       // printf("%d\n",decInfo->size_out_secret_file);
        return e_success;
    }
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char *image_buff;
    if(decode_image_to_data(image_buff,decInfo->size_out_secret_file,decInfo->fptr_out_stego_image))
    {
          return e_failure;
    }
    else
    {
        image_buff;
        //printf(" %s",image_buff);
        fwrite(image_buff,decInfo->size_out_secret_file,1,decInfo->fptr_out_secret);
        return e_success;
    }
}

Status do_decoding(DecodeInfo *decInfo)
{
    sleep(1);
    printf("\nINFO: ### Decoding Procedure Started ###\n");

    if(open_staged_files(decInfo))
    {
        //printf("INFO: Opening required files\n");
        return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : File opened successfully\n");
    }


    sleep(1);
    printf("\nINFO: Decoding Magic String Signature\n");

    if( decode_magic_string(MAGIC_STRING, decInfo))
    {
        sleep(1);
        printf("\nINFO : Decoding magic string failed\n");
        return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : Decoded magic string successfully\n");
    }
    

    if((decode_extension_file_size(decInfo)) == e_failure)
    {
        //printf("3434\n");
        sleep(1);
        printf("\nINFO : Decoding extention size failed\n");
        return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : Decoded extention size \n");
        //printf("ggg\n");
    }


    //printf("555");
    if(decode_secret_file_extn(decInfo))
    {
        sleep(1);
        printf("\nINFO : decode secret file extension failed\n");
        return e_failure;

    }
    else
    {
        sleep(1);
        printf("\nINFO : Decoded file extension\n");
    }


     //printf("ttt\n");
    if(create_and_open_out_file(decInfo))
    {
        sleep(1);
        printf("\nINFO : Create and open out file got failed\n");
         return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : Created and opened out file \n");
    }


    //printf("^^^\n");
    if(decode_secret_file_size(decInfo))
    {
        sleep(1);
       printf("\nINFO : Decode secret file size failed\n");
       return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : Decoded secret file size\n");
    }


    
    if(decode_secret_file_data(decInfo))
    {
        sleep(1);
        printf("\nINFO : Decode secret file failed\n");
       return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : Decoded secret file\n");
    }
    printf("\n***Decoding Completed***\n");
    fclose(decInfo->fptr_out_secret);
    fclose(decInfo->fptr_out_stego_image);
    return e_success;

}
