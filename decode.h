#ifndef DECODE_H
#define DECODE_H
#include<stdio.h>
#include"types.h"

typedef struct _decodeInfo
{
    /*stego bmp image*/
    char *stego_fname;
    FILE *stego_fptr;

    /*output image*/
    char output_fname[100];
    FILE *output_fptr;

    /*secret file information*/
    char exten_secret_file[5];
    int size_extn_secret_file;
    long size_secret_file;

} DecodeInfo;

Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

Status open_decode_files(DecodeInfo *decInfo);

Status Decode_magic_string(const char *magic_string,DecodeInfo *decInfo);

Status decode_size_from_lsb(char *data, int size, FILE *fptr_stego);

char decode_byte_from_lsb(char *image_buffer);

Status decode_secret_file_extn_size(DecodeInfo *decInfo);

Status decode_secret_file_extn(DecodeInfo *decInfo);

Status decode_secret_file_size(DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);

#endif