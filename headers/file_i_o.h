/*
 * This files provides a definition for the different sections of a bitmap file such as HEADER AND DIB. It also provides declarations for functions
 * that will be used to read/write images and messages.
 */

#ifndef PROJECT_STEGANOGRAPHY_FILE_I_O_H
#define PROJECT_STEGANOGRAPHY_FILE_I_O_H
#include <stdint.h>


#pragma pack(push,1) // To avoid padding of the structures defined in this file.
typedef struct {
    uint8_t signature[2]; // 2 bytes -> Signature to identify if this file is a bitmap file or not.
    uint32_t fileSize; // 4 bytes
    uint16_t reserved1; // 2 bytes
    uint16_t reserved2; // 2 bytes
    uint32_t offset; //4 bytes -> offset to the pixel information.
}BMPFileHeader;

typedef struct {
    uint32_t headerSize; // 4 bytes
    int32_t width; // 4 bytes -> Height of the image.
    int32_t height; // 4 bytes -> Width of the image.
    uint16_t planes; // 2 bytes
    uint16_t bpp; // 2 bytes -> (bpp : bits per pixel)
    uint32_t compression; // 4 bytes
    uint32_t imageSize; // 4 bytes
    int32_t xPixelsPerMeter; // 4 bytes
    int32_t yPixelsPerMeter; // 4 bytes
    uint32_t colorsUsed; // 4 bytes
    uint32_t importantColors; // 4 bytes
}DIB;
#pragma pack(pop) // Ends the requirement that stops padding.

int64_t readImage(char *,BMPFileHeader**,DIB**,uint8_t**);
bool writeImage(char *,const BMPFileHeader*,const DIB*,const uint8_t*);
int32_t readMessage(char *,uint8_t**);
void writeMessage(char*,uint8_t*,uint32_t);


#endif //PROJECT_STEGANOGRAPHY_FILE_I_O_H