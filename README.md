<<<<<<< HEAD
# Image Steganography in C

## Overview

A command-line C project that hides a text file inside a 24-bit BMP image using the Least Significant Bit (LSB) technique. It can also extract the hidden text from the generated stego image.

The program supports two operations:

- **Encoding (`-e`)**: embeds a `.txt` file into a `.bmp` image and creates a stego image.
- **Decoding (`-d`)**: extracts the hidden text from a stego image and writes it to an output file.

## How It Works

1. The encoder copies the 54-byte BMP header to the output image.
2. It stores a magic string (`#*`) so the decoder can identify encoded data.
3. It embeds the secret file extension, file size, and file contents in the least significant bits of image bytes.
4. The remaining image data is copied to the output image.
5. During decoding, the program reads the embedded information and reconstructs the secret file.

## Technologies and Concepts

- C programming
- File handling (`fopen`, `fread`, `fwrite`, `fseek`)
- Bitwise operations and LSB manipulation
- Command-line arguments
- Structures and header files

## Project Files

| File | Purpose |
|---|---|
| `main.c` | Main function and selection of encode/decode operation |
| `encode.c`, `encode.h` | Encoding functions and encoding information structure |
| `decode.c`, `decode.h` | Decoding functions and decoding information structure |
| `common.h` | Shared magic-string definition |
| `types.h` | Status and operation type definitions |

## Requirements

- GCC compiler
- A BMP source image
- A text file to hide

## Compile

Run this command from the project directory:

```bash
gcc main.c encode.c decode.c -o steganography
```

## Usage

### 1. Encode a text file into an image

```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

Arguments:

- `-e`: select encoding
- `beautiful.bmp`: source BMP image
- `secret.txt`: text file to hide
- `stego.bmp`: output image containing the hidden data

### 2. Decode the hidden text

```bash
./steganography -d stego.bmp decoded.txt
```

Arguments:

- `-d`: select decoding
- `stego.bmp`: image containing hidden data
- `decoded.txt`: output file for the extracted text

On Windows, run the executable as `steganography.exe` instead of `./steganography`.

## Example

The sample project files include a source image (`beautiful.bmp`), an encoded image (`stego.bmp`), and text files used to demonstrate encoding and decoding. Use your own test text rather than storing private passwords or credentials in a public repository.

## Author

**Charan Teja**

GitHub: https://github.com/charanteja-ks
=======
# Image-Steganography
Image Steganography project using C
>>>>>>> d45f42d36076c6d9183e7ae7391c336f37f9e9b3
