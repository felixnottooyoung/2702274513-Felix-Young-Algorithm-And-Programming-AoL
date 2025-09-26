#include <stdio.h>
#include <string.h>

int main(){
    char str[101];
    scanf("%s", &str);

    int len = strlen(str);
    for(int i=0;i<len/2;i++){
        char temp = str[i];
        str[i] = str[len-i-1];
        str[len-i-1] = temp;
    }

    for(int i=0;i<len;i++){
        if(str[i] >= 'A' && str[i] <= 'Z'){
            str[i]+=32;
        }
        else if(str[i] >= 'a' && str[i] <= 'z'){
            str[i]-=32;
        }
    }

    getchar();
    printf("%s\n", str);getchar();
    return 0;
}
