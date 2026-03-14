#include <stdbool.h>
#include <string.h>

#include "../Challenge9/padding.c"

unsigned char* oracle(unsigned char* text){
    unsigned char prefix[32]= "comment1=cooking%20MCs;userdata=";
    unsigned char suffix[42] = ";comment2=%20like%20a%20pound%20of%20bacon";

    int i = 0;
    int textSizeWithoutCommasNorEqual = 0;
    while(true){
        if(text[i] == 0x00){
            break;
        }
        if(text[i] != ';' && text[i] != '='){
            textSizeWithoutCommasNorEqual++;
        }
        i++;
    }

    unsigned char* tmp = malloc(32+textSizeWithoutCommasNorEqual+42);

    for(int i=0;i<32;i++){
        tmp[i] = prefix[i];
    }
    int j=0;
    for(int i=32;j<strlen(text);j++){
        if(text[j] != ';' && text[j] != '='){
            tmp[i] = text[j];
            i++;
        }
    }
    j=0;
    for(int i=32+textSizeWithoutCommasNorEqual;i<32+textSizeWithoutCommasNorEqual+42;i++){
        tmp[i] = suffix[j];
        j++;
    }
    unsigned char* tmp2 = applyPadding(tmp,16);
    
    return result;
}

int main(){
    unsigned char* test = oracle(";test=test;\0");
}