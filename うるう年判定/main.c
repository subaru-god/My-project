#include <stdio.h>

int isLeapYear(int input);

void main() {
    int input;

    while(1) {
        printf("判定したい年を入力してください（負の値で終了）：");
        scanf("%d", &input);

        if(input < 0) {
            return;
        }

        if(isLeapYear(input) == 0) {
            printf("\n%d年はうるう年です。\n\n", input);
        }else {
            printf("\n%d年はうるう年ではありません。\n\n", input);
        }
    }
}

int isLeapYear(int input) {
    if(input % 4 == 0 && input % 100 != 0) || input % 400 == 0) {
        if() {
            return 0;
        }
    }
    return 1;
}
