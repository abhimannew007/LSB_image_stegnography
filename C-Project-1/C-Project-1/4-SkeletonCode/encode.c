#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include <string.h>
#include <stdlib.h>
#include <unistd.h>



Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    char *filename;
    if(argv[2]==NULL)
    {
        return 1;
    }
    if(argv[3]!=NULL)
    {

        if(strstr(argv[2],".") && strcmp(strstr(argv[2],"."),".bmp")==0)
            {
                encInfo->src_image_fname=argv[2];
            }
            else 
            {
                printf("INFO : source image should be in .bmp format\n");
                return e_failure;
            }
            
            char *ext = strstr(argv[3],".");
            if(ext) 
            strcpy(encInfo->secret_ext,ext);
            encInfo->secret_fname = argv[3];
            uint len;
            for(len=0;encInfo->secret_ext[len]!='\0';len++)
            {
                
            }
            encInfo->secret_ext_size=len;
            //printf("%d\n",encInfo->secret_ext_size);
           // printf("%s\n",encInfo->secret_ext);
    }
    else
    {
        return e_failure;
    }
        
        
      if(argv[4]!=NULL)
      {
          if(strstr(argv[4],".") && strcmp(strstr(argv[4],"."),".bmp")==0)
          {
              encInfo->stego_image_fname =argv[4];
          }
          else 
          {
              printf("INFO : Output image should be in .bmp format\n");
              return e_failure;
          }

      }
      else
      {
         printf("INFO: Output File not mentioned. Creating steged_img.bmp as default\nEnter the file name with extension\n");
         char *ch;
         scanf(" %s",ch);
         encInfo->stego_image_fname=ch;
         if(strstr(encInfo->stego_image_fname,".") && strcmp(strstr(encInfo->stego_image_fname,"."),".bmp")==0)
          {
              return e_success;
          }
          else 
          {
              printf("INFO : Output image should be in .bmp format\n");
              return e_failure;
          }


      }

    return e_success;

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
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    //printf("height = %u\n", height);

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
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    else{

        printf("\nINFO: Opened beautiful .bmp\n");
        
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    else
    {
        encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
       // printf("^^^%d\n",encInfo->size_secret_file);
        printf("\nINFO: Opened secret. txt\n");
        
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    else
    {
        printf("\nINFO: Opened steged_img .bmp\n");
        
    }

    // No failure return e_success
    return e_success;
}
uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    uint size=ftell(fptr);
    rewind(fptr);
    return size;
}
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);

    encInfo->bits_per_pixel = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->image_capacity = 54+(encInfo->size_secret_file*8)+(8*8)+(2*8);

    if(encInfo->image_capacity > encInfo->bits_per_pixel)
    {
        return e_failure;
    }

     return e_success;

}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    unsigned char header[54];
    fread( header,1,54,fptr_src_image);
    fwrite(header,1,54,fptr_dest_image);

     return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=7;i>=0;i--)
    {
        int bit =(data & (1<<i))>>i;
        image_buffer[i]=image_buffer[i] & (~1);
        image_buffer[i]=image_buffer[i] | bit;

        //printf
    }
    return e_success;
}  


Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];
    

    for (int i = 0; i < size; i++)
    {
        if (fread(buffer, 8, 1, fptr_src_image) != 1)
        {
            perror("\nINFO : Error reading image data\n");
            return e_failure;
        }

        if (encode_byte_to_lsb(data[i], buffer) == e_failure)
            return e_failure;

        if (fwrite(buffer, 8, 1, fptr_stego_image) != 1)
        {
            perror("\nINFO : Error writing encoded data to stego image\n");
            return e_failure;
        }
    }
    return e_success;
    
}

Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
     if(encode_data_to_image(MAGIC_STRING,2,encInfo->fptr_src_image,encInfo->fptr_stego_image))
     {
        printf("\nINFO : Error occured in encode data to image \n");
        return e_failure;
     }
     return e_success;
}

Status encode_size_to_lsb(uint data, char *image_buffer)
{
      for(int i=31;i>=0;i--)
    {
        image_buffer[i] &= 0xFE;
        image_buffer[i] |= ((data >> i) & 1);
    }
    return e_success;
}

Status encode_extension_file_size(uint file_size, EncodeInfo *encInfo)
{
    
    char buffer[32];

    fread(buffer,32,1,encInfo->fptr_src_image);
    // encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    // printf("^^^%d\n",encInfo->size_secret_file);

    if(encode_size_to_lsb(file_size,buffer))
    {
        printf("\nINFO : Error occured encoding size to lsb failed\n");
        return e_failure;
    }

    fwrite(buffer,32,1,encInfo->fptr_stego_image);


return e_success;

}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char image_buffer[8];
    char ch;
    for(int i=0;i<encInfo->secret_ext_size;i++)
    {
       ch=file_extn[i];
       fread(image_buffer,8,1,encInfo->fptr_src_image);
       if(encode_byte_to_lsb(ch,image_buffer))
       {
           printf("\nINFO : Error occured in conversion of extension byte to LSB\n");
           return e_failure;
       }
       fwrite(image_buffer,8,1,encInfo->fptr_stego_image);

    }
    return e_success;
}

Status encode_secret_file_size(uint file_size, EncodeInfo *encInfo)
{
     char buffer[32];

        fread(buffer,32,1,encInfo->fptr_src_image);
        // encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
        // printf("^^^%d\n",encInfo->size_secret_file);

        if(encode_size_to_lsb(file_size,buffer))
        {
            printf("\nINFO : Error occured encoding size to lsb failed\n");
            return e_failure;
        }

        fwrite(buffer,32,1,encInfo->fptr_stego_image);


    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{

    for(int i=0;i<encInfo->size_secret_file;i++)
    {
       fread(encInfo->secret_data,1,1,encInfo->fptr_secret);
       
       if(encode_data_to_image(encInfo->secret_data, 1,encInfo->fptr_src_image,encInfo->fptr_stego_image))
       {
          printf("\nINFO : Error occured in encode data to image \n");
          return e_failure;
       }
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;

    while(fread(&ch,1,1,fptr_src)!=0)
    {
        fwrite(&ch,1,1,fptr_dest);
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    sleep(1);
    printf("\nINFO: ## Encoding Procedure Started ##\n");
    if(open_files(encInfo))
    {
           return e_failure;
    }
    else{
        sleep(1);
        printf("\nINFO: Opening required files\n");
    }

    if(check_capacity(encInfo))
    {
        sleep(1);
        printf("\nINFO : source file does not have suficient capacity\n");
          return e_failure;
    }
    else{
        sleep(1);
        printf("\nINFO : capacity checked successfully\n");
    }

    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image))
    {
        sleep(1);
        printf("\nINFO : Error occured in copying bmp header\n");
         return e_failure;
    }
    else{
        sleep(1);
        printf("\nINFO : copied bmp header successfully\n");
    }

    if(encode_magic_string( MAGIC_STRING,encInfo))
    {
        sleep(1);
        printf("\nINFO : encode magic string is failed \n");
        return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : encoded magic string successfully\n");
    }

    if(encode_extension_file_size(encInfo->secret_ext_size,encInfo))
    {
        sleep(1);
       printf("\nINFO : encode secret file extension size failed \n");
       return e_failure;
    }
    else
    {
        sleep(1);
        //printf("%d\n",encInfo->secret_ext_size);
        printf("\nINFO : encoded extension file size successfully\n");
    }

    if(encode_secret_file_extn(encInfo->secret_ext,encInfo))
    {
        sleep(1);
        printf("\nINFO : encode secret file extension failed \n");
        return e_failure;

    }
    else
    {
        sleep(1);
        printf("\nINFO : encoded secret file extention successfully\n");
    }
    if(encode_secret_file_size(encInfo->size_secret_file,encInfo))
    {
        sleep(1);
        printf("\nINFO :  encode secret file size failed \n");
        return e_failure;
    }
    else
    {
        sleep(1);
        //printf("%d\n",encInfo->size_secret_file);
        printf("\nINFO : encoded secret file size successfully\n");
    }

    if(encode_secret_file_data(encInfo))
    {
        sleep(1);
          printf("\nINFO : failed to encode secret file data \n");
          return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : encoded secret file data successfully\n");
    }
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image))
    {
        sleep(1);
       printf("\nINFO : Failed to copy remaing data from source file\n");
       return e_failure;
    }
    else
    {
        sleep(1);
        printf("\nINFO : encoded remaining file data successfully\n");
    }
    printf("\n***Encoding Completed***\n");
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_stego_image);
    fclose(encInfo->fptr_secret);



}
