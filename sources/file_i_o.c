#include<stdio.h>
#include<stdint.h>
#include <stdlib.h>
#include <string.h>

#include "file_i_o.h"
#include "string_constants.h"
#include "helper_macros.h"
#include "image_operations.h"

// This function is used to find the absolute value of any 32bit number.
static int32_t absolute32(int32_t num)
{
    // This function returns the num as provided in the argument if it is greater than 0. Otherwise, num will be multiplied with -1 and the product returned.
    if (num<0)
        return (-1)*num;
    else
        return num;
}

// A function to read a bitmap image into program. If the function is successful, the size in bytes of the image is returned.
// It returns a -1 if the functions did not complete properly.
int64_t readImage(char *filename,BMPFileHeader **header,DIB **dib,uint8_t **image)
{
    // In this part of program, the image file with path 'filename' is read. If an error is encountered, the error is shown
    // to the user and the function stops.
    FILE *fp = fopen(filename,"rb");
    if (fp==NULL)
    {
        ERROR(IMAGE_READ_ERROR_STR);
        return -1;
    }

    *header = (BMPFileHeader*)calloc(1,sizeof(**header)); // Allocate space for the header.
    *dib = (DIB*)calloc(1,sizeof(DIB)); // Alocate space for dib.

    // If allocation of memory for either header or dib fails, show an error to the user and stop the function.
    if (*header == NULL || *dib == NULL)
    {
        ERROR(MEMORY_ALLOCATION_ERROR_STR);
        fclose(fp);
        return -1;
    }
    fread(*header,sizeof(BMPFileHeader),1,fp); // Read the header section of the bmp file and store in header.
    fread(*dib,sizeof(DIB),1,fp); // Read the dib section of the bmp file and store in dib.

    // Check if the image is a valid bmp file that can be accepted into this program. Stop otherwise.
    if (validateImage(*header,*dib)==false)
    {
        fclose(fp);
        return -1;
    }

    long img_ctr = 0;
    long height = absolute32((*dib)->height); // Store the height of the image. Negative heights will be converted to positive.
    long width = (*dib)->width; // Store the width of the image.

    long width_bytes = width*3; // A pixel is 3 bytes so multiply the width by 3 bytes to find all the bytes of a row.
    long real_width_bytes = width_bytes + ((4 - (width_bytes%4))%4); // Width calculated after accounting for padding in every rwo : width_bytes + padding
    uint8_t tmp[real_width_bytes] = {}; // A temporary space for storing each row of the image. All are initialized to zero.

    *image = (uint8_t*)calloc(width_bytes*height,sizeof(uint8_t)); // Allocate space for the image.

    // If memory allocation for the image fails, show an error and stop the function.
    if (*image == NULL)
    {
        ERROR(MEMORY_ALLOCATION_ERROR_STR);
        fclose(fp);
        return -1;
    }

    fseek(fp,(*header)->offset,SEEK_SET); // Goto the beginning of the bmp file and then move to place where the image pixels start.

    /*
     * In the following part of the program, the for loop iterates across each row. Within each row another
     * for loop iterates through each pixel byte. Each of the pixel byte is then transferred to the dynamically allocated
     * image.
     */
    for (long i=0;i<absolute32((*dib)->height);i++)
    {
        fread(tmp,sizeof(uint8_t),real_width_bytes,fp); // Read each row (which is read_width_bytes long from the bmp file.

        for (int j=0;j<width_bytes;j++)
        {
            *((*image)+img_ctr) = tmp[j];
            img_ctr++;
        }
    }

    fclose(fp);
    return img_ctr; // Return the size of the image, if the function is successful.
}

// A function to write bmp file with the filename 'filename'.
bool writeImage(char *filename,const BMPFileHeader *header,const DIB *dib,const uint8_t *image)
{
    // In this part of the program, a file is created and if it fails, an error is displayed to the user and the function stops.
    FILE *fp = fopen(filename,"wb");
    if (fp==NULL)
    {
        ERROR(IMAGE_WRITE_ERROR_STR);
        return false;
    }

    // If the header or dib is NULL, display an error and stop the function.
    if (header==NULL || dib==NULL)
    {
        fclose(fp);
        ERROR(EMPTY_META_ERROR_STR);
        return false;
    }

    // If the image that has to be written to the file is empty, display an error and stop the function.
    if (image==NULL)
    {
        fclose(fp);
        ERROR(MEM_IMAGE_EMPTY_ERROR_STR);
        return false;
    }


    fwrite(header,sizeof(BMPFileHeader),1,fp); // Write the header to file.
    fwrite(dib,sizeof(DIB),1,fp); // Write the dib to the file.
    fseek(fp,header->offset,SEEK_SET); // Move to part of the file, where the image can be written to.

    long width_bytes = dib->width*3; // Each pixel that is part of the width is made of three bytes.
    long padding_size = ((4 - (width_bytes%4))%4); // To account for the padding at the end of each row.
    long height = absolute32(dib->height); // This is the height of the image. Also negative heights are converted to positive.
    long img_ctr = 0; // A counter that keeps track of the current byte in the for loop.
    // The padding at the end of each row could be no more than 3 bytes. So create an array of three zeroes.
    uint8_t padding[] = {0,0,0};

     for (long i=0;i<height;i++) // Iterate this loop 'height' times.
     {
         fwrite(image+img_ctr,sizeof(uint8_t),width_bytes,fp); // Write the image data first.
         fwrite(padding,sizeof(uint8_t),padding_size,fp); // Write the padding data after the image data is written.

         img_ctr = img_ctr + width_bytes; // Increment the image byte counter by width_bytes.
     }

     fclose(fp);

    return true;
}

// A function to read a message from a file.
int32_t readMessage(char *filename,uint8_t **message)
{
    FILE *fp = fopen(filename,"r"); // Open the file.
    uint32_t i = 0;
    int8_t file_char = 0;

    // if the file open fails, an error is shown and stop.
    if (fp==NULL)
    {
        ERROR(MSG_FILE_READ_ERROR_STR);
        return -1;
    }

    // Allocate memory for the message.
    uint8_t *info = (uint8_t*)calloc(1,sizeof(uint8_t));

    // If the allocation fails, show an error and stop.
    if (info == NULL)
    {
        ERROR(MEMORY_ALLOCATION_ERROR_STR);
        return -1;
    }

    // traverse through each element in the file until the EOF is encountered.
    while ((file_char = fgetc(fp))!=EOF)
    {

        *(info+i)= file_char; // Add to the info array (pointed to via the info pointer), the current character retrieved from the file.

        // Increase the size of the memory where the message is stored by 2 expecting two more elements in subsequent iteration.
        // Since, realloc might fail, store it in tmp.
        uint8_t *tmp = (uint8_t*)realloc(info,i+2);
        ++i;

        // if realloc fails, show an error and stop.
        if (tmp == NULL)
        {
            free(info);
            ERROR(MEMORY_ALLOCATION_ERROR_STR);
            return -1;
        }

        info = tmp;
    }
    info[i] = '\0';

    fclose(fp);

    // Assign the message pointer argument with that of info.
    *message = info;

    return i+1;
}

// A function to write the extracted message to a file.
void writeMessage(char *filename,uint8_t *message,uint32_t size)
{
    // Open a file with the given filename to write the contents of the message.
    FILE *fp = fopen(filename,"w");

    // If the file open fails, show an error and stop.
    if (fp==NULL)
    {
        ERROR(MSG_FILE_WRITE_ERROR_STR);
        return;
    }

    // If the message is null or the message size is zero, show an error and stop.
    if (message==NULL || size==0)
    {
        ERROR(NO_MSG_TO_WRITE_ERROR_STR);
        return;
    }

    // Traverse through each element in the message array and write the elements to the file.
    for (int32_t i=0;i<size-1;i++)
    {
        fputc(message[i],fp);
    }

    fclose(fp);
}