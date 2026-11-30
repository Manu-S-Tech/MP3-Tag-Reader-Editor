#include<stdio.h>
#include<string.h>
#include"common.h"
void big_to_little(void *ptr,int size)        //converts the data from big endian to little endian
{
    char *swap=(char *)ptr;
    for(int i=0;i<size/2;i++)
    {
        char temp=swap[i];
        swap[i]=swap[size-i-1];
        swap[size-i-1]=temp;
    }
}
int validate(char str[],FILE *fp)
{
    
    char tag[4];
    fread(tag,sizeof(char),3,fp);
    tag[3]='\0';
    int validtag = strcmp(tag,"ID3");       //validates the ID3 tag in the mp3 file
    if(validtag)
    {
        printf("================================================================================================\n");
        printf("Give a song file\n");
        printf("================================================================================================\n");
        return 0;
    }
    int version[2];
    fread(version,2,1,fp);
    if(version[0]!=3)       //Validates whether the mp3 file is of version 2.3 or not
    {
        printf("================================================================================================\n");
        printf("Give input of song version 3\n");
        printf("================================================================================================\n");
        return 0;
    }
    fseek(fp,5,SEEK_CUR);
    return 1;
}
int view(char str[],FILE *fp)
{   
    printf("================================================================================================\n");
    printf("\t\t\t\t\tMP3 TAG INFORMATION\n");
    printf("================================================================================================\n");
    for(int i=0;i<6;i++)
    {   
        char frame_id[5];
        fread(frame_id,4,1,fp);
        frame_id[4]='\0';
        if(strcmp(frame_id,"TIT2")==0)      //shows the meta content of the song name
        {
            unsigned int size;
            fread(&size,4,1,fp);        //reading the size of the song name
            big_to_little(&size,sizeof(int));
            fseek(fp,2,SEEK_CUR);       //moves the pointer 2 positions
            char meta[size];
            fread(meta,size,1,fp);      //reads the meta data upto size times from the mp3 file
            printf("Song Name     : ");
            for(int i=0;i<size;i++)
            {
                printf("%c",meta[i]);     //printing charcter by character
            }
            printf("\n");

        }
        if(strcmp(frame_id,"TCOM")==0)      //shows the meta content of the composer name
        {
            unsigned int size;
            fread(&size,4,1,fp);        //reading the size of composer name
            big_to_little(&size,sizeof(int));
            printf("%ls",&size);
            fseek(fp,2,SEEK_CUR);       //moves the pointer 2 positions
            char meta[size];
            fread(meta,size,1,fp);      //reads the meta data upto size times from the mp3 file
            printf("Composer Name : ");
            for(int i=0;i<size;i++)
            {
                printf("%c",meta[i]);      //printing charcter by character
            }
            printf("\n");

        }
        if(strcmp(frame_id,"TPE1")==0)//shows the meta content of the artist name
        {
            unsigned int size;
            fread(&size,4,1,fp);        //reading the size of artists name
            big_to_little(&size,sizeof(int));
            printf("%ls",&size);    
            fseek(fp,2,SEEK_CUR);       //moves the pointer 2 positions
            char meta[size];
            fread(meta,size,1,fp);      //reads the meta data upto size times from the mp3 file
            printf("Artists Name  : ");
            for(int i=0;i<size;i++)
            {
                printf("%c",meta[i]);      //printing charcter by character
            }
            printf("\n");

        }
        if(strcmp(frame_id,"TALB")==0)  //shows the meta content of the album name
        {
            unsigned int size;
            fread(&size,4,1,fp);        //reading the size of album name
            big_to_little(&size,sizeof(int));
            printf("%ls",&size);
            fseek(fp,2,SEEK_CUR);       //moves the pointer 2 positions
            char meta[size];
            fread(meta,size,1,fp);      //reads the meta data upto size times from the mp3 file
            printf("Album Name    : ");
            for(int i=0;i<size;i++)
            {
                printf("%c",meta[i]);  //printing charcter by character
            }
            printf("\n");

        }
        if(strcmp(frame_id,"TYER")==0)      //shows the composed year
        {
            unsigned int size;
            fread(&size,4,1,fp);        //reading the size of the year
            big_to_little(&size,sizeof(int));
            printf("%ls",&size);        //moves the pointer 2 positions
            fseek(fp,2,SEEK_CUR);
            char meta[size];
            fread(meta,size,1,fp);      //reads the meta data upto size times from the mp3 file
            printf("Song Year     : ");
            for(int i=0;i<size;i++)
            {
                printf("%c",meta[i]);      //printing charcter by character
            }
            printf("\n");

        }
        if(strcmp(frame_id,"TCON")==0)      //shows the genre type
        {
            unsigned int size;
            fread(&size,4,1,fp);        //reading the size of the genre
            big_to_little(&size,sizeof(int));
            printf("%ls",&size);
            fseek(fp,2,SEEK_CUR);       //moves the pointer 2 positions
            char meta[size];
            fread(meta,size,1,fp);      //reads the meta data upto size times from the mp3 file
            printf("Genre         : ");
            for(int i=0;i<size;i++)
            {
                printf("%c",meta[i]); //printing character by character
            }
            printf("\n");

        }
        if(strcmp(frame_id,"COMM")==0)      //shows the comment
        {
            unsigned int size;
            fread(&size,4,1,fp);        //reading the size of comment 
            big_to_little
            (&size,sizeof(int));
            printf("%ls",&size);
            fseek(fp,2,SEEK_CUR);       //moves the pointer 2 positions
            char meta[size];
            fread(meta,size,1,fp);      //reads the meta data upto size times from the mp3 file
            printf("Comment       : ");
            for(int i=0;i<4;i++)
            {
                printf("%c",meta[i]);      //printing character by character
            }
            printf("\n");

        }
        

    }
    printf("===============================================================================================\n");
    fclose(fp);     //closing the file pointer
}