#include <stdbool.h>
#include <string.h>

#include"../Challenge10/aes.c"
#include "../../set1/Challenge2/xorHelper.c"

unsigned char* oracle(unsigned char* text){
    unsigned char prefix[33]= "comment1=cooking%20MCs;userdata=";
    unsigned char suffix[43] = ";comment2=%20like%20a%20pound%20of%20bacon";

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

    int plaintextLength = 32+textSizeWithoutCommasNorEqual+42;
    unsigned char* result = aes_cbc_encrypt_evp(tmp,plaintextLength,"YELLOW SUBMARINE","THISISATESTKEY!!");
    free(tmp);
    return result;
}

unsigned char* adminOracle(unsigned char* text){
    int prefixLength = 44;
    int suffixLength = 42;
    unsigned char prefix[44+1]= "admin=true;comment1=cooking%20MCs;userdata=";
    unsigned char suffix[42+1] = ";comment2=%20like%20a%20pound%20of%20bacon";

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

    unsigned char* tmp = malloc(prefixLength+textSizeWithoutCommasNorEqual+suffixLength);

    for(int i=0;i<prefixLength;i++){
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
    for(int i=prefixLength+textSizeWithoutCommasNorEqual;i<32+textSizeWithoutCommasNorEqual+suffixLength;i++){
        tmp[i] = suffix[j];
        j++;
    }

    int plaintextLength = prefixLength+textSizeWithoutCommasNorEqual+suffixLength;
    unsigned char* result = aes_cbc_encrypt_evp(tmp,plaintextLength,"YELLOW SUBMARINE","THISISATESTKEY!!");
    free(tmp);
    return result;
}


bool isAdmin(unsigned char* ciphertext, int ciphertextLength){
    unsigned char* deciphered = aes_cbc_decrypt(ciphertext,ciphertextLength,"YELLOW SUBMARINE","THISISATESTKEY!!",16);

    bool foundAdmin = false;
    char *saveptr1, *saveptr2;

    char* pair = strtok_r((char*)deciphered,";",&saveptr1);

    while(pair != NULL){
        char* key = strtok_r(pair,"=",&saveptr2);
        char* value = strtok_r(NULL,"=",&saveptr2);

        if(key != NULL && value != NULL){
            if(strcmp(key,"admin") == 0 && strcmp(value,"true") == 0){
                foundAdmin = true;
                break;
            }
        }
        pair = strtok_r(NULL,";",&saveptr1);
    }

    free(deciphered);

    return foundAdmin;
}

int getOracleCiphertextLengthAES128(int plaintextLength){
    int result = getCiphertextLengthAES128(32+plaintextLength+42);
    return result;
}

int getAdminOracleCiphertextLengthAES128(int plaintextLength){
    int result = getCiphertextLengthAES128(44+plaintextLength+42);
    return result;
}

int main(){
    /*unsigned char* ciphertext = oracle(";test=test;\0");
    int ciphertextLength = getOracleCiphertextLengthAES128(8);
    bool adminStatus1 = isAdmin(ciphertext, ciphertextLength);

    //------------------------------------------------------------
    unsigned char* ciphertext2 = adminOracle(";test=test;\0");
    int ciphertextLength2 = getAdminOracleCiphertextLengthAES128(8);
    bool adminStatus2 = isAdmin(ciphertext2,ciphertextLength2);*/

    int ctLength = getOracleCiphertextLengthAES128(32);
    // ciphertext = oracle("A"x32)
    unsigned char* ciphertext = oracle("BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB");
    unsigned char* flipper = xorRawStrings("BBBBBBBBBBBBBBBB","BBBBB;admin=true",32);
    // padded = 32 x \0 + flipper(16) + 48 x \0
    unsigned char* padded = calloc(112, 1);
    for(int i=0;i<16;i++){
        padded[32+i] = flipper[i];
    }
    unsigned char* newCiphertext = xorRawStrings(ciphertext, padded, 112);
    bool adminStatus = isAdmin(newCiphertext,112);

    return 0;
}