#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main() {

char nazvanie[1000];
printf("Название файла:");
scanf("%999s", nazvanie);

FILE *file = fopen(nazvanie, "rb");
if (file == NULL) {
    printf("Либо это бурмалда какая-то, либо неправильное имя\n");
    return 1;
}




fseek(file, 0, SEEK_END);
unsigned int size = ftell(file);
rewind(file);
unsigned char* buffer = malloc(size);
fread(buffer, 1, size, file);

if (size < 54 || buffer[0] != 'B' || buffer[1] != 'M') {
    printf("Это конечно дешифратор, но он не может раскрыть тайну любого файла o_o\n");
    free(buffer);
    fclose(file);
}

unsigned int i = *(unsigned int *)&buffer[10];
//int i = 54;
//i+=4

while(i <= size) {
    unsigned char bukva = 0;
    for(int j = 0; j < 8 && i <= size; j++) {
        if(buffer[i]%2 == 1) bukva |= (1 << (7 - j));
        else bukva &= ~(1 << (7 - j));
        i+=4;
        if(j == 7) printf("%c", bukva);
        

    }
if (bukva == 0) {

printf("\n"); 
return 0;//test
}
}

//printf("%d",buffer[i]%2);

free(buffer);
fclose(file);
return 0;
}