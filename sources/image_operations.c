#include<stdio.h>
#include<string.h>
#include <stdlib.h>

#include "image_operations.h"
#include "string_constants.h"
#include "helper_macros.h"

// Checks if the provided bmp image is valid and can be processed by the encoder.
bool validateImage(BMPFileHeader *header, DIB *dib)
{
    // If the bmp file does not carry the 0x4d42 signature, then it is not a valid bmp file. So show an error and return false.
    if (*(short *) header->signature != 0x4d42)
    {
        ERROR(NOT_BMP_ERROR_STR);
        return false;
    }

    // If the bmp file is a compressed, then show an error and return false.
    if (dib->compression)
    {
        ERROR(COMPRESSED_BMP_ERROR_STR);
        return false;
    }

    // If the bmp file is not 24 bit, then show an error and exit.
    if (dib->bpp != 24)
    {
        ERROR(UNSUPPORTED_DEPTH_ERROR_STR);
        return false;
    }

    // Return true if all checks have passed.
    return true;
}


// A function to place the message to the image byte's LSB.
static bool storeMessageAtLSB(uint8_t *image, int64_t iSize, uint8_t *msg, uint64_t mSize)
{
    // If the image is empty, show an error and stop.
    if (image == NULL)
    {
        ERROR(IMAGE_EMPTY_ERROR_STR);
        return false;
    }

    // If the message is empty, show an error and stop.
    if (msg == NULL)
    {
        ERROR(MSG_EMPTY_ERROR_STR);
        return false;
    }

    // If there is no sufficient space to hold the message in the image, show an error and stop.
    if ((mSize * 8) > iSize)
    {
        ERROR(MSG_TOO_LARGE_ERROR_STR);
        return false;
    }

    int64_t img_ctr = 0; // A counter to track the current byte of the image.


    for (uint64_t i = 0; i < mSize; i++) // Iterate through each message element.
    {
        for (int bit = 7; bit >= 0; bit--) // Iterate through each bit of the current message element.
        {
            image[img_ctr] = (image[img_ctr] & 0xFE) | ((msg[i] >> bit) & 1); // Set the LSB of current image byte to that of the message bit.
            img_ctr++; // Increment the counter to move to the next byte of the image in the next iteration.
        }
    }

    return true;
}

// A function to encode message.
bool encodeImage(
    uint8_t *iImage,
    int64_t iSize,
    uint8_t *msg,
    int32_t mSize,
    uint8_t **oImage)
{
    // If the image is null, then show an error and return.
    if (iImage == NULL)
    {
        ERROR(IMAGE_EMPTY_ERROR_STR);
        return false;
    }

    // If the message is null, then show an error and return.
    if (msg == NULL)
    {
        ERROR(MSG_EMPTY_ERROR_STR);
        return false;
    }


    const uint32_t magic_string_length = strlen(MAGIC_CONSTANT); // Find the size of the magic constant.

    // Calculate and store the size of the final message which includes magic string and the size of the message to be encoded.
    uint64_t encodable_message_size = magic_string_length + sizeof(uint32_t) + mSize;

    // If there is no sufficient space to store the message in the image, show an error and stop.
    if ((encodable_message_size * 8) > iSize)
    {
        ERROR(MSG_TOO_LARGE_ERROR_STR);
        return false;
    }

    // The full message that also has the magic string and the size of the actual message.
    uint8_t *encodable_message = (uint8_t *) calloc(encodable_message_size, 1);

    // If space for the message cannot be allocated, show an error and stop.
    if (encodable_message == NULL)
    {
        ERROR(MEMORY_ALLOCATION_ERROR_STR);
        return false;
    }

    // A pointer that points to the final image that also has the message.
    uint8_t *output_image = (uint8_t *) calloc(iSize, sizeof(uint8_t));

    // If space cannot be allocated for the image that will be encoded with the message, show an error and stop.
    if (output_image == NULL)
    {
        ERROR(MEMORY_ALLOCATION_ERROR_STR);
        return false;
    }

    // Copy the original image to the output_image for now.
    memcpy(output_image, iImage, iSize);

    // Calculate and store the size of the final message which includes magic string and the size of the message to be encoded.
    uint64_t final_message_size = strlen(MAGIC_CONSTANT) + mSize + sizeof(uint32_t);

    // The final message that will be stored in the image.
    uint8_t *final_message = calloc(final_message_size, sizeof(uint8_t));

    // If there is no sufficient space for the message to be held in the image, show an error and return.
    if ((final_message_size * 8) > iSize)
    {
        free(final_message);
        ERROR(MSG_TOO_LARGE_ERROR_STR);
        return false;
    }

    uint64_t offset = 0;

    // copy the magic string to the final message and push the offset further by the length of the magic string.
    memcpy(encodable_message + offset,MAGIC_CONSTANT, mSize);
    offset += magic_string_length;

    // Copy the size of the real message to be encoded and then push the offset further by sizeof the message's size.
    memcpy(encodable_message + offset, &mSize, sizeof(uint32_t));
    offset += sizeof(uint32_t);

    // Copy the actual message to final message.
    memcpy(encodable_message + offset, msg, mSize);

    // Now try to store the message in the image's LSB.
    bool success = storeMessageAtLSB(output_image, iSize, encodable_message, encodable_message_size);

    // Free the allocated memory for the final message.
    free(encodable_message);

    // If the encoding was not successful, show a message and stop.
    if (!success)
    {
        free(output_image);
        ERROR(MSG_STORE_ERROR_STR);
        return false;
    }


    *oImage = output_image;

    return true;
}

// A function to retrieve the message from the LSB of each image byte.
static bool retrieveMessageFromLSB(uint8_t *iImage, int64_t iSize, uint64_t bOffset, uint8_t *oMsg, uint oMsgSize)
{
    // If the image is null or the message size is null, show an error and stop.
    if (iImage == NULL || oMsg == NULL)
    {
        ERROR(IMAGE_EMPTY_ERROR_STR);
        return false;
    }

    // If the message size exceeds the image size, then the message couldn't have been stored or stored properly, therefore
    // show an error and stop.
    if ((bOffset + oMsgSize) > iSize)
    {
        ERROR(MSG_TOO_LARGE_ERROR_STR);
        return false;
    }


    for (uint64_t i = 0; i < oMsgSize; i++) //Iterate through the byte pointer.
    {
        uint8_t value = 0;

        for (int bit = 7; bit >= 0; bit--) // iterate through each bit in a given byte of the image.
        {
            value |= (iImage[bOffset] & 1) << bit; // Retrieve the bit from the LSB of the image byte and place it in value.
            bOffset++;
        }

        oMsg[i] = value; // Put the value in the message array.
    }

    return true;
}

bool decodeImage(uint8_t *iImage, int64_t iSize, uint8_t **outMsg, int32_t *outMsgSize)
{
    // If the image (input) is empty or the size of the image is zero, then show an error and stop.
    if (iImage == NULL || iSize == 0)
    {
        ERROR(IMAGE_EMPTY_ERROR_STR);
        return false;
    }


    const uint32_t magic_string_length = strlen(MAGIC_CONSTANT); // Find the size of the magic constant and store it.
    uint64_t bit_offset = 0;

    uint8_t *magic = calloc(magic_string_length, sizeof(uint8_t)); // Allocate memory for the magic string/constant.

    // If the allocation in the previous step fails, show an error and stop.
    if (magic == NULL)
    {
        ERROR(MEMORY_ALLOCATION_ERROR_STR);
        return false;
    }

    // Try to Extract the magic constant
    if (!retrieveMessageFromLSB(iImage, iSize, bit_offset, magic, magic_string_length))
    {
        free(magic);
        ERROR(DECODING_ERROR_STR);
        return false;
    }

    if (memcmp(magic, MAGIC_CONSTANT, magic_string_length) != 0)
    {
        // If magic constant extraction fails then, free allocated memory for magic and return false.
        free(magic);
        ERROR(NOT_STEGO_ERROR_STR);
        return false;
    }

    free(magic);

    // Since the magic constant/string would be stored in the LSB of each image byte, multiply by 8 and add it to the offset.
    bit_offset += magic_string_length*8;

    // In this portion of the program, the size of the message is extracted. if it fails, the show an error and stop.
    uint32_t msg_size = 0;
    if (!retrieveMessageFromLSB(iImage, iSize, bit_offset, (uint8_t*)&msg_size, sizeof(uint32_t)))
    {
        ERROR(MSG_SIZE_CORRUPT_ERROR_STR);
        return false;
    }
    bit_offset += sizeof(uint32_t)*8; // Update the offset again.

    // In this portion of the program, the actual message is being extracted. if that fails, show an error and stop.
    uint8_t *message = calloc(msg_size+1, 1);
    if (!retrieveMessageFromLSB(iImage,iSize,bit_offset,message,msg_size))
    {
        free(message);
        ERROR(MSG_CORRUPT_ERROR_STR);
        return false;
    }

    *outMsgSize = msg_size; // Update the argument with the size of the message.
    *outMsg = message; // Update the argument with the actual message data.

    return true;

}
