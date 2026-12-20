/*
 *This file contains all symbolic constants that will be used in this program.
 **/
#ifndef PROJECT_STEGANOGRAPHY_STRING_CONSTANTS_H
#define PROJECT_STEGANOGRAPHY_STRING_CONSTANTS_H

// General Errors
#define IMAGE_READ_ERROR_STR "There was an error reading the image."
#define IMAGE_WRITE_ERROR_STR "There was an error writing the image."
#define IMAGE_EMPTY_ERROR_STR "There is no image to process."

//#define FS_ERROR_STR "A file system error was encountered."

#define ARG_ERROR_STR "Insufficient number of arguments. Pass -h for help."
#define MEMORY_ALLOCATION_ERROR_STR "There was a problem allocating heap memory."

// Image Errors
#define NOT_BMP_ERROR_STR "The specified file is not a bitmap file."
#define INVALID_IMAGE_ERROR_STR "The specified bitmap file is invalid."
#define COMPRESSED_BMP_ERROR_STR "Compressed bitmap files are not supported."
#define UNSUPPORTED_DEPTH_ERROR_STR "Bitmaps with an additional alpha channel is not supported."
#define EMPTY_META_ERROR_STR "Cannot write this image without the image meta information."
#define MEM_IMAGE_EMPTY_ERROR_STR "The image in the buffer is empty. No image to write to."

// Message Errors
#define MSG_FILE_READ_ERROR_STR "The specified message file could not be read."
#define MSG_TOO_LARGE_ERROR_STR "The specified message is larger than the image."
#define MSG_EMPTY_ERROR_STR "There is no message to process."
#define MSG_STORE_ERROR_STR "There was an error storing the image."
#define MSG_FILE_WRITE_ERROR_STR "The message file could not be created."

// Decoding Errors
#define DECODING_ERROR_STR "There was an error decoding the image."
#define NOT_STEGO_ERROR_STR "This image does not contain any message known to this decoder."
#define NO_MSG_TO_WRITE_ERROR_STR "There is no message to write."
#define MSG_SIZE_CORRUPT_ERROR_STR "Unable to retrieve the size of the message."
#define MSG_CORRUPT_ERROR_STR "Unable to extract the image from the image."

// Program Constants
#define MAGIC_CONSTANT "ZT#A"
#endif //PROJECT_STEGANOGRAPHY_STRING_CONSTANTS_H