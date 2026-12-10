#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include"common.h"
Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo)
{
    if(argc<4)
    {
        printf("ERROR: Invalid sufficient argument\n");
        return e_failure;
    }
    if(strcmp(argv[1],"-d")!=0)
    {
        return e_failure;
    }
    char *ptr;
    //chaeck bmp extention
    ptr=strrchr(argv[2],'.');
    if(ptr==NULL || strcmp(ptr,".bmp")!=0)
    {
        printf("ERROR:Invalid BMP file\n");
        return e_failure;
    }
    decInfo->stego_fname = argv[2];
    
    ptr=strrchr(argv[3],'.');
    if(ptr==NULL || strcmp(ptr,".txt")!=0)
    {
        printf("ERROR: Invalid TXT file\n");
        return e_failure;
    }
    strcpy(decInfo->output_fname, argv[3]);
    
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    // Step 1: Open files
    if(open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }
    //step 2: skip BMP headder
    fseek(decInfo->stego_fptr, 54, SEEK_SET);
    printf("After BMP header: %ld\n", ftell(decInfo->stego_fptr));

    // Step 3: Decode magic string
    if(Decode_magic_string(MAGIC_STRING, decInfo) == e_failure)
    {
        return e_failure;
    }
    //printf("After magic string: %ld\n", ftell(decInfo->stego_fptr));
    printf("Magic string decoded successfully\n");

    // Step 4: Decode extension size
    if(decode_secret_file_extn_size(decInfo) == e_failure)
    {
        printf("Extension size decoded failed\n");
        return e_failure;
    }
    //printf("After extension size: %ld\n", ftell(decInfo->stego_fptr));
    

    // Step 5: Decode secret file extension
    if(decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("Secret file extension decodde failed\n");
        return e_failure;
    }
    //printf("After extension: %ld\n", ftell(decInfo->stego_fptr));
    // Step 6: Decode secret file size
    if(decode_secret_file_size(decInfo) == e_failure)
    {
        printf("Secret file size decodde failed\n");
        return e_failure;
    }
   // printf("After secret size: %ld\n", ftell(decInfo->stego_fptr));
    // Step 7: Decode secret file data
    if(decode_secret_file_data(decInfo) == e_failure)
    {
        printf("Secret file data decodded failed\n");
        return e_failure;
    }
    //printf("After secret data: %ld\n", ftell(decInfo->stego_fptr));
    // Step 8: Close files
    fclose(decInfo->stego_fptr);
    fclose(decInfo->output_fptr);

    printf("Decoding completed successfully\n");

    return e_success;
}
Status open_decode_files(DecodeInfo *decInfo)
{
    // Open stego image in read mode

    decInfo->stego_fptr=fopen(decInfo->stego_fname,"rb");
    if(decInfo->stego_fptr==NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_fname);
        return e_failure;
    }
    printf("Decode source image: %s  ->opened successfully\n", decInfo->stego_fname);
    // Open output file in write mode
    decInfo->output_fptr=fopen(decInfo->output_fname,"wb");
    if(decInfo->output_fptr==NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_fname);
        return e_failure;
    }
    printf("Output file: %s  ->opened successfully\n", decInfo->output_fname);
    return e_success;

}
Status Decode_magic_string(const char *magic_string,DecodeInfo *decInfo)
{
    int len;
    //decode magic string
    if(decode_size_from_lsb((char*)&len,sizeof(int),decInfo->stego_fptr)==e_failure)
    {
        return e_failure;
    }
    printf("Decoded magic string lenth: %d\n",len);
    //check magic tring lenth
    if(len!=strlen(magic_string))
    {
        printf("ERROR: Magic string lenth not matched\n");
        return e_failure;
    }
    printf("Decoded Magic string lenth matched\n");
    char buffer[len+1];
    for(int i=0;i<len;i++)
    {
       char image_buffer[8];
       if(fread(image_buffer,8,1,decInfo->stego_fptr)!=1)
       {
         return e_failure;
       }
       buffer[i]=decode_byte_from_lsb(image_buffer);
    }
    buffer[len]='\0';

    // Compare magic string
    if (strcmp(buffer, magic_string) == 0)
    {
        return e_success;
    }
    return e_failure;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    if(decode_size_from_lsb((char*)&decInfo->size_extn_secret_file,sizeof(int),decInfo->stego_fptr)==e_failure)
    {
        printf("2\n");
        return e_failure;
    }
    printf("Extension size = %d\n", decInfo->size_extn_secret_file);
    printf("Array capacity = %lu\n", sizeof(decInfo->exten_secret_file));
     if (decInfo->size_extn_secret_file <= 0 || decInfo->size_extn_secret_file >= sizeof(decInfo->exten_secret_file))
    {
        printf("1\n");
        return e_failure;
    }
    printf("Extension size decoded successfully\n");
    return e_success;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_buffer[8];
    for(int i=0;i<decInfo->size_extn_secret_file;i++)
    {
        if(fread(image_buffer,8,1,decInfo->stego_fptr)!=1)
        {
            return e_failure;
        }
        decInfo->exten_secret_file[i]=decode_byte_from_lsb(image_buffer);
    }
    decInfo->exten_secret_file[decInfo->size_extn_secret_file]='\0';
    printf("Secret extension: %s\n", decInfo->exten_secret_file);
    printf("Secret file extension decodde successfully\n");
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    if(decode_size_from_lsb((char*)&decInfo->size_secret_file,sizeof(long),decInfo->stego_fptr)==e_failure)
    {
        return e_failure;
    }
    printf("Secret file size: %ld bytes\n",decInfo->size_secret_file);
    printf("Secret file size decodde successfully\n");
    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char ch;
    for(int i=0;i<decInfo->size_secret_file;i++)
    {
        // Read 8 bytes from stego image
        if(fread(image_buffer,8,1,decInfo->stego_fptr)!=1)
        {
            return e_failure;
        }
        ch=0;
        // printf("Stego image position before data: %ld\n",ftell(decInfo->stego_fptr));
        // Extract 8 LSB bits and reconstruct character
        for(int j=0;j<8;j++)
        {
            ch=ch<<1;
            ch=ch|(image_buffer[j] & 1);
        }
        // printf("Decoded character: %c ASCII: %d\n", ch, (unsigned char)ch);
        // printf("Decoded ASCII: %u\n", (unsigned char)ch);
        if(fwrite(&ch,1,1,decInfo->output_fptr)!=1)
        {
            return e_failure;
        }  
    }
    printf("Secret file data decodded successfully\n");
    return e_success;
}
Status decode_size_from_lsb(char *data, int size, FILE *fptr_stego)
{
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        if(fread(image_buffer,8,1,fptr_stego)!=1)
        {
            return e_failure;
        }
        data[i]=decode_byte_from_lsb(image_buffer);
    }
    return e_success;
}
char decode_byte_from_lsb(char *image_buffer)
{
    char data=0;
    for(int i=0;i<8;i++)
    {
        data=(data<<1) | (image_buffer[i] & 1);
    }
    return data;
}

/*
Selected Decoding
Decoding arguments validated successfully
Decode source image: stego.bmp  ->opened successfully
Output file: decoded.txt  ->opened successfully
After BMP header: 54
Decoded magic string lenth: 2
Decoded Magic string lenth matched
Magic string decoded successfully
Extension size = 4
Array capacity = 5
Extension size decoded successfully
Secret extension: .txt
Secret file extension decodde successfully
Secret file size: 25 bytes
Secret file size decodde successfully
Secret file data decodded successfully
Decoding completed successfully
Decoding completed successfully


xxd decoded.txt
00000000: 4d79 2070 6173 7377 6f72 6420 6973 2053  My password is S
00000010: 4543 5245 5420 3b29 0a                   ECRET ;).
*/