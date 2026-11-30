#include<stdio.h>
#include<string.h>
#include "common.h"
int main(int argc,char *argv[])     // Captures the number of command-line arguments and their corresponding strings
{   
    int p,q;
    if(argc==2)
    {
        int cmp=strcmp(argv[1],"--help");       // Comparing the second command-line argument with "help" and displaying usage information to the user
        if(cmp==0)
        {
            printf("=====================================================================================================\n");
            printf("\t\t\t\t\tHELP\n");
            printf("=====================================================================================================\n");
            printf("Options:\n");
            printf("For viewing MP3 tag information\t./a.out -v <filename>\n");
            printf("For Editing MP3 tag information\t./a.out -e <tag> <text> <filename>\n");
            printf("Tag options for Editing:\n");
            printf("-t\t->\t Edit Title\n");
            printf("-a\t->\t Edit Artist\n");
            printf("-A\t->\t Edit Album\n");
            printf("-y\t->\t Edit Year\n");
            printf("-m\t->\t Edit Composer name\n");
            printf("-c\t->\t Edit Content type\n");
            printf("-g\t->\t Edit Genre\n");
            printf("Egs:\n");
            printf("For Viewing:\t->\t");
            printf("./a.out -v filename.mp3\n\n");
            printf("For editing title:\t->\t");
            printf("./a.out -e -t Newtitle filename.mp3\n");
            printf("=====================================================================================================\n");
            return 0;

        }
    }
    if(argc>2)
    {
        p=strcmp(argv[1],"-v");     
        q=strcmp(argv[1],"-e");  
        if(p==0)        // Checks whether the command-line argument specifies view tag or other
        {   
            if(argc==3)
            {
                char *k=strstr(argv[2],".mp3");
                if(k==NULL || strcmp(k,".mp3")!=0)      //checks the command-line argument whether it specified mp3 file or not
                {
                    printf("================================================================================================\n");
                    printf("ERROR: Give input an mp3 file\n");
                    printf("================================================================================================\n");
                    return 0;
                }
                FILE *fp;
                if((fp=fopen(argv[2],"rb"))==NULL)      //checks whether file is there or not
                {
                    printf("================================================================================================\n");
                    printf("ERROR: File does not exist\n");
                    printf("================================================================================================\n");
                return 0;
                }
                int result=validate(argv[2],fp);        //validates the all command line arguments
                if(result)
                {
                    view(argv[2],fp);           //go's to view funtion and displays the meta data content of the mp3 file
                }
            }
            else
            {
                printf("================================================================================================\n");
                printf("ERROR: ");
                printf("For viewing MP3 tag information\t./a.out -v <filename>\n");
                printf("================================================================================================\n");
            }
        }
        else if(q==0)   // Checks whether the command-line argument specifies edit tag or other
        {   
            if(argc!=5)     //checks number of given arguments are correct or not
            {
                printf("================================================================================================\n");
                printf("For Editing MP3 tag information\t ./a.out -e <tag> <text> <filename>\n");
                printf("Tag options for Editing:\n");
                printf("-t\t->\t Edit Title\n");
                printf("-a\t->\t Edit Artist\n");
                printf("-A\t->\t Edit Album\n");
                printf("-y\t->\t Edit Year\n");
                printf("-m\t->\t Edit Composer name\n");
                printf("-c\t->\t Edit Content type\n"); 
                printf("-g\t->\t Edit Genre\n");
                printf("================================================================================================\n");
            }
            if(argc==5)     //if the argument count is correct then 
            {
                char *frame=frame_mode(argv[2]);        //go's to frame_mode funtion and returns the frame header 
                if(frame==NULL)
                {   
                    printf("================================================================================================\n");
                    printf("Invalid argument \n""Give valid tag option to edit\n");
                    printf("-t\t->\t Edit Title\n");
                    printf("-a\t->\t Edit Artist\n");
                    printf("-A\t->\t Edit Album\n");
                    printf("-y\t->\t Edit Year\n");
                    printf("-m\t->\t Edit Composer name\n");
                    printf("-c\t->\t Edit Content type\n");
                    printf("-g\t->\t Edit Genre\n");
                    printf("================================================================================================\n");
                    return 0;
                }
                char *k=strstr(argv[4],".mp3");
                if(k==NULL || strcmp(k,".mp3")!=0)
                {
                    printf("================================================================================================\n");
                    printf("ERROR: Give input an mp3 file\n");
                    printf("================================================================================================\n");
                    return 0;
                }
                FILE *fp;
                if((fp=fopen(argv[4],"rb"))==NULL)      //checking whether file exists or not
                {
                    printf("================================================================================================\n");
                    printf("ERROR: File does not exist\n");
                    printf("================================================================================================\n");
                    return 0;
                }
                int result=validate(argv[4],fp);
                if(result)
                {       
                    rewind(fp);
                    edit(frame,argv[3],argv[4],fp);
                }
            }
        }
        else
        {   
            printf("================================================================================================\n");
            printf("ERROR: INVALID TAG\n");
            printf("================================================================================================\n");
            printf("For viewing MP3 tag information\t./a.out -v <filename>\n");
            printf("For Editing MP3 tag information\t./a.out -e <tag> <text> <filename>\n");
            printf("Tag options for Editing:\n");
            printf("-t\t->\t Edit Title\n");
            printf("-a\t->\t Edit Artist\n");
            printf("-A\t->\t Edit Album\n");
            printf("-y\t->\t Edit Year\n");
            printf("-m\t->\t Edit Composer name\n");
            printf("-c\t->\t Edit Content type\n");
            printf("-g\t->\t Edit Genre\n");
            printf("================================================================================================\n");
        }
        
    }
    else
    {
        printf("================================================================================================\n");
        printf("\t\t\t\tInvalid arguments provided\n");
        printf("================================================================================================\n");
        printf("Usage:\n------\n");
        printf("FOR VIEWING MP3 TAG INFORMATION:\n");
        printf("\t ./a.out -v <filename.mp3>\n\n");
        printf("FOR EDITING MP3 TAG INFORMATION:\n");
        printf("\t ./a.out -e <tag_option> <new_value> <filename.mp3>\n\n");
        printf("Tag options for Editing:\n");
        printf("-t\t->\t Edit Title\n");
        printf("-a\t->\t Edit Artist\n");
        printf("-A\t->\t Edit Album\n");
        printf("-y\t->\t Edit Year\n");
        printf("-m\t->\t Edit Composer name\n");
        printf("-c\t->\t Edit Content type\n");
        printf("-g\t->\t Edit Genre\n");
        printf("FOR HELP:\n");
        printf("---------\n");
        printf("\t./a.out --help\n\n");
       printf("================================================================================================\n");
    }
}