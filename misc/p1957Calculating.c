#include <stdio.h>
#include <stdlib.h>
int n;
int main() {
    scanf("%d", &n);
    getchar();
    char lord = '\0';
    while (n--) {
        char buf[2005];
        fgets(buf, 2000, stdin);
        char ord;
        int x, y;
        if (buf[0] >= 'a' && buf[0] <= 'z') {
            sscanf(buf, "%c %d %d", &ord, &x, &y);
        }
        else {
            sscanf(buf, "%d %d", &x, &y);
            ord = lord;
        }
        char buf2[2005];
        int len;
        if (ord == 'a')
            len = sprintf(buf2, "%d+%d=%d\n", x, y, x + y);
        else if (ord == 'b')
            len = sprintf(buf2, "%d-%d=%d\n", x, y, x - y);
        else if (ord == 'c')
            len = sprintf(buf2, "%d*%d=%d\n", x, y, x * y);
        printf("%s%d\n", buf2, len - 1);
        lord = ord;
    }
    return 0;
}