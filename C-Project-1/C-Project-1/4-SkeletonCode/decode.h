#ifndef DECODE_H
#define DECODE_H

#include "types.h"
#include <stdio.h>

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    char *out_stego_image_fname;
    FILE *fptr_out_stego_image;

    char *out_secret_fname;
    FILE *fptr_out_secret;
    uint size_out_secret_file;
    const char *out_secret_ext;
    uint out_secret_ext_size;
    char out_file[50];
    char extn_secret_file[MAX_FILE_SUFFIX];

} DecodeInfo;



Status read_and_validate_decode_args(int argc,char *argv[], DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

Status open_staged_files(DecodeInfo *decInfo);

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

Status decode_extension_file_size( DecodeInfo *decInfo);

Status decode_secret_file_extn(DecodeInfo *decInfo);

Status create_and_open_out_file(DecodeInfo *decInfo);

Status decode_secret_file_size( DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);

Status decode_image_to_date(char *data, int size, FILE *fptr_out_stego_image);

char decode_lsb_to_byte(char *image_buffer);

uint decode_lsb_to_size(char *image_buffer);

#endif