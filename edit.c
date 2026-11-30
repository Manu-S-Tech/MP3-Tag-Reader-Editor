#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include"common.h"
void big_to_little(void *ptr,int size);
void edit(char frame[],char new[],char file[],FILE *fp)
{   
    if(fp == NULL)
    {
        printf("Original file not opened\n");
        return;
    }
    FILE *fp2;      // opens new mp3 file
    if((fp2=fopen("newsong.mp3","w+"))==NULL)
    {
        printf("New song file doesn't exist\n");
    }
    char firstbytes[10];
    fread(firstbytes,10,1,fp);      //reads the first 10 bytes
    fwrite(firstbytes,10,1,fp2);        //writes the first 10 bytes as it was header part
    for(int i=0;i<6;i++)
    {
        fread(firstbytes,1,4,fp);       //reads the frame header ID
        fwrite(firstbytes,1,4,fp2);     //writes the frame header ID in the new file
        
        if(strcmp(firstbytes,frame)==0)     //checks with the given frame header ID and current header ID if matches it writes the new content
        {   
            if(strcmp(firstbytes,"TYER")==0)
            {
                char *endptr;
                long year = strtol(new, &endptr, 10);
                if (*endptr != '\0' || year <= 0)
                {
                    printf("=====================================================================================================\n");
                    printf( "ERROR: Please provide a valid year.\n" );
                    printf("=====================================================================================================\n");
                    return;
                }
            }
            unsigned int size=strlen(new);
            int backupsize=size;        //containing the size as backup
            big_to_little(&size,4);     //convert to big endian
            fwrite(&size,1,4,fp2);      //writes in the new file
            int oldsize;
            fread(&oldsize,1,4,fp);     //reads the  oldsize original file to skip the data
            big_to_little(&oldsize,4);
            fread(firstbytes,1,2,fp);       //reads the flag part
            fwrite(firstbytes,1,2,fp2);         //writes the flag as it is
            fwrite(new,1,backupsize,fp2);
            fseek(fp,oldsize,SEEK_CUR); //moves the file pointer upto the oldsize times in original file to skip the data
            printf("================================================================================================\n");
            printf("%s content is edited to %s in the mp3 file successfully\n",frame,new);
            printf("================================================================================================\n");
        }
        else        //else copies the data as it is
        {
            int size;
            fread(&size,1,4,fp);        //reads the size from original mp3 file
            big_to_little(&size,4);     //converts to little endian
            int oldsize=size;           //storing into another variable
            big_to_little(&size,4);     //converting to big endian
            fwrite(&size,1,4,fp2);      //copying the size to new file
            char flags[2]; 
            fread(flags,1,2,fp);        //read the flags
            fwrite(flags,1,2,fp2);      //writes the flags
            char buffer[oldsize];   
            fread(buffer,1,oldsize,fp); //reads the metadata 
            fwrite(buffer,1,oldsize,fp2);   //copies the metadata
        }
    }
    char ch;
    while(fread(&ch,1,1,fp)!=0)     //copies the remaining data as it is upto the end of the file
    {
        fwrite(&ch,1,1,fp2);
    }
    fclose(fp);         //closes the file pointer in original file
    fclose(fp2);        //closes the file pointer in new file
    remove(file);       //delete the original file
    rename("newsong.mp3",file);    // rename the new file with original file name
}
