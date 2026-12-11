/*  
 *  Playing around with binary files
 *
 */


#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct arr_t
{
    int buff[4]; /* size: 16 byte */
    char tp /* Size 1 byte */; 
} arr_t;


int main(int argc, char **argv)
{
    char c = 'A'; /* 1 byte */
    short sh = 1234; /* 2 byte */

    arr_t str;
    memset(str.buff, 0, sizeof(str.buff)); /* Initializing str.buff with 0 - 0 0 0 0 */
    str.tp = 'X';
    printf("Content of str.buf\n");
    printf("Size of str: %zu\n", sizeof(str)); /* 20 byte */

    FILE *f = fopen("file.dat", "wb");
    if (f == NULL)
    {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }
    /* Write 1234 on file.dat */
    size_t r;
    if ((r = fwrite(&sh, sizeof(short), 1, f)) != 1) /* 2 bytes wrote on file.dat */
    {
        fprintf(stderr, "Error writing on file.dat\n");
        return 2;
    }
    /* Writing file.dat with the content of str.buff - 0 0 0 0 */
    size_t rarr;
    if ((rarr = fwrite(str.buff, sizeof(str.buff), 1, f)) != 1)
    {
        fprintf(stderr, "Error writing on buffer\n");
        return 2;
    }
    for (int i = 0; i < 4; i++) printf("%d\n", str.buff[i]);

    /*
     *  file.dat: 1234 + 0 0 0 0 -> 2 byte + 16 bytes
     * */

    fclose(f);

    /* Reading char from file.dat - Size of file.dat: 1 byte 
     * Reading short from file.dat - Size of file.dat: 4 byte */
    f = fopen("file.dat", "r+b");
    if (f == NULL)
    {
        perror("fopen");
        return 3;
    }
    unsigned char res;
    size_t r2;
    if ((r2 = fread(&res, sizeof(unsigned char), 1, f)) != 1) /* read the first byte from file.dat */
    {
        fprintf(stderr, "Error reading from file.dat\n");
        return 4;
    }
    printf("First fread output: %#02x\n", res); /* 2d */
    printf("First fread output : %hu\n", res); /* 210: 13*16 + 2 */

    rewind(f);
    /* Reading the full 1234 short data from file.dat */
    short si_short;
    size_t read_sh;
    if ((read_sh = fread(&si_short, sizeof(short), 1, f)) != 1)
    {
        fprintf(stderr, "Error reading short data\n");
        return 5;
    } 
    printf("Short: %d\n", (int)si_short);
    /* Some operations on 1234  */
    int int_val = (int)si_short;
    int c_pos = 0;
    while (int_val != 0)
    {
        int_val /= 10;
        c_pos++;
    }
     
    int arr[c_pos];
    c_pos = 0;
    int_val = (int)si_short;
    while (int_val != 0)
    {
        arr[c_pos] = int_val % 10;
        int_val /= 10;
        c_pos++;
    }
    
    for (int i = 0; i < c_pos; i++) printf("%d\n", arr[i]); /* 4 3 2 1 */
    printf("##########\n");
    rewind(f);

    /* Filling str.buff. Right now is 0 0 0 0 */
    int arr2[4] = { 5, 6, 7, 8 };
    /* Move the file pointer 2 bytes further */
    if ((fseek(f, 2, SEEK_SET)) != 0)
    {
        fprintf(stderr, "Error fseek\n");
        return 6;
    }
    size_t r3;
    /* Wrote 5 6 7 8 on file.dat. This overwrites 0 0 0 0 
     * Command: od -An -tx1 file.dat */
    if ((r3 = fwrite(arr2, sizeof(arr2), 1, f)) != 1)
    {
        fprintf(stderr, "Error writing on file.dat 5 6 7 8\n");
        return 7;
    }


    if ((fseek(f, 2, SEEK_SET)) != 0)
    {
        fprintf(stderr, "Error second fseek\n");
        return 8;
    }

    /* Write 5 6 7 8 into str.buff */
    size_t read_arr;
    if ((read_arr = fread(str.buff, sizeof(int), 4, f)) != 4)
    {
        fprintf(stderr, "Error writing 5 6 7 8 from file.dat to str.buff\n");
        return 8;
    }
    
    // /* 1234 = 100011010010 
    //  * 1234 = 4d2 */
    puts("Buffer content:");
    for (int i = 0; i < 4; i++) printf("%d\n", str.buff[i]); /* 5 6 7 8 */
    // printf("%c\n", res); /* A */

    fclose(f);

    return 0;

}
