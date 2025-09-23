#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{
    if(argc < 2){
        fprintf(2, "Usage: sixfive file...\n");
        exit(1);
    }
    const char* seps = " -\r\t\n./,";
    int fd;
    for(int i=1; i<argc; i++){
      if((fd = open(argv[i], O_RDONLY)) < 0){
        fprintf(2, "cat: cannot open %s\n", argv[i]);
        exit(1);
    }

        char buf[1];
        char token[64]; // 숫자 하나 길이 제한
        int idx = 0;
        int state = 1;
        while(read(fd, buf, 1) == 1){
            char c = buf[0];
            if(c >= '0' && c <= '9'){
                token[idx++] = c;
            } else if(strchr(seps,c) != 0){
                if(idx > 0 && state == 1){
                    token[idx] = '\0';
                    int num = atoi(token);
                    if(num % 5 == 0 || num % 6 == 0)
                        printf("%d\n", num);
                    idx = 0;
                }
                if(state == 0){
                    state = 1;
                    idx = 0;
                }
            }
             else{
                state = 0;
                idx = 0;
             }
        }

        // 마지막 토큰 처리
        if(idx > 0){
            token[idx] = '\0';
            int num = atoi(token);
            if(num % 5 == 0 || num % 6 == 0)
                printf("%d\n", num);
        }

        close(fd);
    }

    exit(0);
}
