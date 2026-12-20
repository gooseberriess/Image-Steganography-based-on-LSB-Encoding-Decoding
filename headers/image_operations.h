//
// The declarations for the file 'image_operations.c'
//

#ifndef PROJECT_STEGANOGRAPHY_IMAGE_PROCESS_H
#define PROJECT_STEGANOGRAPHY_IMAGE_PROCESS_H

#include "file_i_o.h"

bool validateImage(BMPFileHeader*,DIB*);
bool encodeImage(uint8_t*,int64_t,uint8_t*,int32_t,uint8_t**);
bool decodeImage(uint8_t*,int64_t,uint8_t**,int32_t*);

#endif //PROJECT_STEGANOGRAPHY_IMAGE_PROCESS_H