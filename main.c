#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"


int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    if (argc < 2)
    {
        printf("ERROR: Insufficient arguments\n");
        return 1;
    }

    OperationType operation = check_operation_type(argv);

    if (operation == e_encode)
    {
        printf("Selected Encoding\n");
        
        if (read_and_validate_encode_args(argc, argv, &encInfo) == e_success)
        {
            printf("Encoding arguments validated successfully\n");

            if (do_encoding(&encInfo) == e_success)
            {
                printf("Encoding completed successfully\n");
            }
            else
            {
                printf("Encoding failed\n");
                return 1;
            }
            
        }
        else
        {
            printf("ERROR: Invalid encoding arguments\n");
            return 1;
        }
    }
    else if (operation == e_decode)
    {
        printf("Selected Decoding\n");
        if (read_and_validate_decode_args(argc, argv, &decInfo) == e_success)
        {
            printf("Decoding arguments validated successfully\n");

            if (do_decoding(&decInfo) == e_success)
            {
                printf("Decoding completed successfully\n");
            }
            else
            {
                printf("Decoding failed\n");
                return 1;
            }
            
        }
        else
        {
            printf("ERROR: Invalid Decoding arguments\n");
            return 1;
        }
    }
    else
    {
        printf("ERROR: Unsupported operation\n");
        printf("Usage: ./a.out -e <source.bmp> <secret.txt> [output.bmp]\n");
        printf("       ./a.out -d <stego.bmp> [output.txt]\n");
        return 1;
    }

    return 0;
}