# LSB Image Steganography

A steganography tool written in C that hides a secret file inside a 24-bit BMP
image by modifying the **least significant bits** of the image data, and can
extract it again. The change is invisible to the human eye while the full
payload — including the secret file's extension — is recoverable.

## Features

- Encode a secret file into a `.bmp` cover image
- Decode the secret back out of a stego image
- Stores a magic string to verify the image really contains a payload
- Preserves the original file extension during decoding
- Optional custom output image name

## Build

```bash
cd C-Project-1/C-Project-1/4-SkeletonCode
gcc *.c -o steg
```

## Usage

Encode:

```bash
./steg -e beautiful.bmp secret.txt [output.bmp]
```

`output.bmp` is optional; `steged_img.bmp` is created by default.

Decode:

```bash
./steg -d output.bmp [decoded_name]
```

`decoded_name` is optional and must not include an extension — the original
extension is restored automatically.

## Project layout

```
C-Project-1/C-Project-1/
├── 1-References/       reference images and design documents
├── 2-OutputImages/     sample screenshots
├── 3-Design/           design flowchart
└── 4-SkeletonCode/
    ├── test_encode.c   entry point and CLI parsing
    ├── encode.c/.h     encoding logic
    ├── decode.c/.h     decoding logic
    ├── common.h        shared definitions
    └── types.h         status / operation enums
```

## Author

Abhiman New
