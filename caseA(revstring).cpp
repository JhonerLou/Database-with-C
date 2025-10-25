#include<stdio.h>
#include<string.h>

int main() {
    char str[105];
    scanf("%s", str);
    int len = strlen(str);
    char idx[len+1];
    for (int i = 0; i < len; i++) {
        idx[i] = str[len - i - 1];
    }
    idx[len] = '\0';
    for (int i = 0; i < len; i++) {
        if (idx[i] >= 'A' && idx[i] <= 'Z') {
            idx[i] += 32;
        } else {
            idx[i] -= 32;
        }
    }
    printf("%s", idx);
    return 0;
}

