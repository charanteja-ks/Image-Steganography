#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include"common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
          return e_encode;  
    }
    else if( strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
Status read_and_validate_encode_args(int argc,char *argv[], EncodeInfo *encInfo)
{
    char *ptr;
    if(argc<5)
    {
        printf("ERROR: Invalid sufficient argument\n");
        return e_failure;
    }
    if(strcmp(argv[1],"-e")==0)
    {
        //check BMP extension
        ptr=strrchr(argv[2],'.');
        if(ptr==NULL || strcmp(ptr,".bmp")!=0)
        {
            printf("ERROR: Invalid 'BMP' file\n");
            return e_failure;
        }
        encInfo->src_image_fname=argv[2];
        
        //CHECK TXT EXTENTION
        
        ptr=strrchr(argv[3],'.');
        
        if(ptr==NULL||strcmp(ptr,".txt")!=0)
        {
            printf("ERROR: Invalid 'TXT' file\n");
            return e_failure;
        }
        encInfo->secret_fname=argv[3];
        strcpy(encInfo->extn_secret_file, ptr);

        //output file check .bmp extension
        ptr=strrchr(argv[4],'.');
        if(ptr==NULL||strcmp(ptr,".bmp")!=0)
        {
            printf("ERROR: Invalid 'BMP' file\n");
            return e_failure;
        }
        encInfo->stego_image_fname=argv[4];
        return e_success;

    }   
}
Status do_encoding(EncodeInfo *encInfo)
{
    //Open all files
    if(open_files(encInfo) == e_failure)
    {
        return e_failure;
    }
    //Check image capacity
    if(check_capacity(encInfo) == e_failure)
    {
        return e_failure;
    }
    //Reset source image position
    rewind(encInfo->fptr_src_image);
    // 3. Copy BMP header
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    // 4. Encode magic string
    if(encode_magic_string("#*", encInfo) == e_failure)
    {
        return e_failure;
    }
    // 5. Encode secret file extension
    if(encode_secret_file_extn_SIZE(strlen(encInfo->extn_secret_file),encInfo->extn_secret_file,encInfo) == e_failure)
    {
        return e_failure;
    }
    // 6. Encode secret file size
    if(encode_secret_file_size(encInfo->size_secret_file,encInfo) == e_failure)
    {
        printf("Secret file size encoding failed\n");
        return e_failure;
    }
    // 7. Encode secret file data
    if(encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Secret file data encoded failed\n");
        return e_failure;
    }
    
    // 8. Copy remaining image data
    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        printf("Remaining image data copying failed\n");
        return e_failure;
    }
    
    return e_success;
}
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
    printf("Opening source image: %s  ->successfully created\n", encInfo->src_image_fname);
    
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    printf("Opening secret file: %s  ->successfully created\n", encInfo->secret_fname);
    // Stego Image file
    
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    printf("Creating output file: %s  ->successfully created\n", encInfo->stego_image_fname);
    printf("Output file created successfully\n");
    // No failure return e_success
    return e_success;
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char headder[54];
    
    if(fread(headder,54,1,fptr_src_image)!=1)
    {   
        printf("Header reading failed\n");
        return e_failure;
    }
    printf("Header read successfully\n");
    //wirite the 54 bytes into destination image
    if(fwrite(headder,54,1,fptr_dest_image)!=1)
    {
        printf("Header writing failed\n");
        return e_failure;
    }
    printf("Headder copied succefully\n");
    //check file positions
    if(ftell(fptr_src_image)==ftell(fptr_dest_image))
    {
        printf("Header position verified successfully\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }

}
Status check_capacity(EncodeInfo *encInfo)
{
    //get iamage capacity
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    printf("Source image capacity: %u\n",encInfo->image_capacity);
    //get secret file size
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    printf("Secret file size: %ld\n",encInfo->size_secret_file);
    //calculate require capacity
    long required_capacity =(strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(long) + encInfo->size_secret_file) * 8;
        printf("required capacity: %ld\n",required_capacity);
    if(encInfo->image_capacity >= required_capacity)
    {
        printf("Image has sufficient capacity\n");
        return e_success;
    }
    else
    {
        printf("Image does not have sufficient capacity\n");
        return e_failure;
    }
}
//This function use to find the whether sorce file or secret file size by calling this function 
long get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size=ftell(fptr);
    return size;
}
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

    // Return image capacity
    return width * height * 3;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    int len=strlen(magic_string);
    //encoding magic string 
    printf("Secret file size(magicstring): %d bytes\n",len);
    encode_size_to_lsb((char*)&len,sizeof(len),encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("Secret file size encoded successfully\n");
    //encode each charecter
    for(int i=0;i<strlen(magic_string);i++)
    {
        char image_buffer[8];
        fread(image_buffer,8,1,encInfo->fptr_src_image);

        encode_byte_to_lsb(magic_string[i],image_buffer);
        
        fwrite(image_buffer,8,1,encInfo->fptr_stego_image);
    }
    return e_success;
}
Status encode_secret_file_extn_SIZE(int size,const char *file_extn, EncodeInfo *encInfo)
{
    printf("Encoding extension size = %d\n", size);
    printf("Extension = %s\n", file_extn);
    encode_size_to_lsb((char*)&size,4,encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("Secret file extension size: %ld\n",sizeof(int));
    printf("Secret file extension size encoded successfully\n");

    for(int i=0;i<size;i++)
    {
        char image_buffer[8];
        fread(image_buffer,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i],image_buffer);
        fwrite(image_buffer,8,1,encInfo->fptr_stego_image);
    }
    printf("Secret file extension encoded successfully\n");
    return e_success;
}
//Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    if(encode_size_to_lsb((char *)&file_size,sizeof(file_size),encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    printf("Secret file size encoded successfully\n");
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    char data;
    char image_buffer[8];
    // printf("Source image position: %ld\n", ftell(encInfo->fptr_src_image));
    // printf("Stego image position: %ld\n", ftell(encInfo->fptr_stego_image));
    // printf("Secret file position: %ld\n", ftell(encInfo->fptr_secret));

    for(int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(&data, 1, 1, encInfo->fptr_secret);

        fread(image_buffer, 1, 8, encInfo->fptr_src_image);

        encode_byte_to_lsb(data, image_buffer);
        // printf("Original character: %c ASCII: %d\n", data, (unsigned char)data);
        // printf("Encoded ASCII: %u\n", (unsigned char)data);
        fwrite(image_buffer, 1, 8, encInfo->fptr_stego_image);
    }
    printf("Secret file data encoded successfully\n");
    return e_success;
}
Status encode_size_to_lsb(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        fread(image_buffer,8,1,fptr_src_image);
        encode_byte_to_lsb(data[i],image_buffer);
        fwrite(image_buffer,8,1,fptr_stego_image);
    }
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    int i;
    for(i=0;i<8;i++)
    {
        image_buffer[i]=(image_buffer[i]&(0xFE));
        image_buffer[i]=image_buffer[i] | (data>>(7-i))&1;
    }
    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while(fread(&ch, 1, 1, fptr_src) == 1)
    {
        if(fwrite(&ch, 1, 1, fptr_dest) != 1)
        {
            return e_failure;
        }
    }
    printf("Remaining image data copied successfully\n");
    return e_success;
}



/*
Selected Encoding
Encoding arguments validated successfully
Opening source image: beautiful.bmp  ->successfully created
Opening secret file: secret.txt  ->successfully created
Creating output file: stego.bmp  ->successfully created
Output file created successfully
width = 1024
height = 768
Source image capacity: 2359296
Secret file size: 25
required capacity: 344
Image has sufficient capacity
Header read successfully
Headder copied succefully
Header position verified successfully
Secret file size(magicstring): 2 bytes
Secret file size encoded successfully
Encoding extension size = 4
Extension = .txt
Secret file extension size: 4
Secret file extension size encoded successfully
Secret file extension encoded successfully
Secret file size encoded successfully
Secret file data encoded successfully
Remaining image data copied successfully
Encoding completed successfully


xxd secret.txt
00000000: 4d79 2070 6173 7377 6f72 6420 6973 2053  My password is S
00000010: 4543 5245 5420 3b29 0a                   ECRET ;).
*/



