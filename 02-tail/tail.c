#include <stdio.h>
#include <fcntl.h> // write
#include <unistd.h> // read
#include <string.h>
#include <stdlib.h>
// implementation of "tail"


int main(int argc, char* argv[]){

    int printed_any = 0;
    for(int i = 1; i < argc; i++){
        int fd = open(argv[i], O_RDONLY);

        if(fd == -1){
            fprintf(stderr, "./tail: cannot open '%s' for reading: ", argv[i]);
            perror("");
            continue;
        }

        if(argc > 2){
            if((printed_any && write(1, "\n", 1) == -1) ||
               write(1, "==> ", 4) == -1 ||
               write(1, argv[i], strlen(argv[i])) == -1 ||
               write(1, " <==\n", 5) == -1){
                fprintf(stderr, "./tail: error writing 'standard output': ");
                perror("");
                close(fd);
                continue;
            }
            printed_any = 1;
        }

        char buff[10];

        

        
        off_t go_to_end = lseek(fd, -1, SEEK_END);
        if(go_to_end == -1){
            
            close(fd);
            continue; // if file is empty - continue, print nothing
        }

        int rows = 0;
        int chars = 0;
        off_t err = 0; 
        int read_failed = 0;

        do{
            int read_bytes = read(fd, buff, 1);
            if(read_bytes == -1){
                fprintf(stderr, "./tail: error reading '%s': ", argv[i]);
                perror("");
                read_failed = 1;
                break;
            }else if(read_bytes == 0){
                break;
            }
            chars ++;
            
            if(buff[0] == '\n'){
                if(chars != 1){ // skip first newline char
                    rows ++;
                    if(rows >= 10){
                        //lseek(fd, 1, SEEK_CUR);
                        //chars --;
                        break;
                    }
                }
                
            }

            err = lseek(fd, -2, SEEK_CUR);
            if(err == -1){
                lseek(fd, -1, SEEK_CUR);
                break;
            }
            

        }while(err != -1);

        if(read_failed){
            close(fd);
            continue; 
        }
        
        char* last_10_rows_file_contents = malloc(sizeof(char)*chars);

        if(last_10_rows_file_contents == NULL){
            perror("malloc");
            close(fd);
            continue;
        }

        int read_bytes = read(fd, last_10_rows_file_contents, chars);
        if(read_bytes == -1){
            fprintf(stderr, "./tail: error reading '%s': ", argv[i]);
            perror("");
            free(last_10_rows_file_contents);
            close(fd);
            continue; 
        }

        int tot_written = 0;
        while(tot_written < read_bytes){
            int wrote_bytes = write(1, last_10_rows_file_contents + tot_written, read_bytes - tot_written);

            if(wrote_bytes == -1){
                fprintf(stderr, "./tail: error writing 'standard output': ");
                perror("");
                break; 
            }

            tot_written += wrote_bytes;
        }
        

        free(last_10_rows_file_contents);
        
        if(close(fd) == -1){
            fprintf(stderr, "./tail: error closing '%s': ", argv[i]);
            perror("");
        }
        
    }
    
    return 0;
}