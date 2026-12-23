#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define maxn 1005
int n;
char *s[maxn];
int ok[maxn];
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        char ord[10] = {};
        s[i] = malloc(30 * sizeof(char));
        scanf("%s %s", ord, s[i]);
        long long a, b, c, d, e;
        if (sscanf(s[i], "%lld.%lld.%lld.%lld:%lld", &a, &b, &c, &d, &e) != 5) {
            printf("ERR\n");
            continue;
        }
        if (a < 0 || a > 255 || b < 0 || b > 255 || c < 0 || c > 255 || d < 0 || d > 255 || e < 0 || e > 65535) {
            printf("ERR\n");
            continue;
        }
        char che[30] = {};
        sprintf(che, "%lld.%lld.%lld.%lld:%lld", a, b, c, d, e);
        if (strcmp(che, s[i]) != 0) {
            printf("ERR\n");
            continue;
        }
        if (strcmp(ord, "Server") == 0) {
            int isok = 1;
            for (int j = 1; j < i; j++)
                if (ok[j] && strcmp(s[j], s[i]) == 0)
                    isok = 0;
            printf(isok ? "OK\n" : "FAIL\n");
            ok[i] = isok;
        }
        else {
            int isok = 0;
            for (int j = 1; j < i; j++)
                if (ok[j] && strcmp(s[j], s[i]) == 0) {
                    printf("%d\n", j);
                    isok = 1;
                    break;
                }
            if (!isok)
                printf("FAIL\n");
        }
    }
    return 0;
}

//暴力解析太丑了
/*
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define maxn 1005
int n;
char *s[maxn];
int ok[maxn];
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        char ord[10] = {};
        s[i] = malloc(30 * sizeof(char));
        scanf("%s %s", ord, s[i]);
        char ss[30];
        strcpy(ss, s[i]);
        int len = strlen(ss);
        int a, b, c, d, e;
        a = b = c = d = e = 0;
        int t = 0;
        int contin = 0;
        int start;

        start = t;
        while (t < len && ss[t] != '.') {
            if (ss[t] < '0' || ss[t] > '9' || a > 255) {
                printf("ERR\n"); contin = 1; break;
            }
            a = a * 10 + (ss[t] - '0');
            t++;
        }
        if (contin) continue;
        if (t == start) { printf("ERR\n"); continue; }
        if (t - start > 1 && ss[start] == '0') { printf("ERR\n"); continue; }
        if (a > 255) { printf("ERR\n"); continue; }
        t++;

        start = t;
        while (t < len && ss[t] != '.') {
            if (ss[t] < '0' || ss[t] > '9'|| b > 255) {
                printf("ERR\n"); contin = 1; break;
            }
            b = b * 10 + (ss[t] - '0');
            t++;
        }
        if (contin) continue;
        if (t == start) { printf("ERR\n"); continue; }
        if (t - start > 1 && ss[start] == '0') { printf("ERR\n"); continue; }
        if (b > 255) { printf("ERR\n"); continue; }
        t++;

        start = t;
        while (t < len && ss[t] != '.') {
            if (ss[t] < '0' || ss[t] > '9'|| c > 255) {
                printf("ERR\n"); contin = 1; break;
            }
            c = c * 10 + (ss[t] - '0');
            t++;
        }
        if (contin) continue;
        if (t == start) { printf("ERR\n"); continue; }
        if (t - start > 1 && ss[start] == '0') { printf("ERR\n"); continue; }
        if (c > 255) { printf("ERR\n"); continue; }
        t++;

        start = t;
        while (t < len && ss[t] != ':') {
            if (ss[t] < '0' || ss[t] > '9'|| d > 255) {
                printf("ERR\n"); contin = 1; break;
            }
            d = d * 10 + (ss[t] - '0');
            t++;
        }
        if (contin) continue;
        if (t == start) { printf("ERR\n"); continue; }
        if (t - start > 1 && ss[start] == '0') { printf("ERR\n"); continue; }
        if (d > 255) { printf("ERR\n"); continue; }
        t++;

        start = t;
        while (t < len && ss[t] != '\0') {
            if (ss[t] < '0' || ss[t] > '9'|| e > 65535) {
                printf("ERR\n"); contin = 1; break;
            }
            e = e * 10 + (ss[t] - '0');
            t++;
        }
        if (contin) continue;
        if (t == start) { printf("ERR\n"); continue; }
        if (t - start > 1 && ss[start] == '0') { printf("ERR\n"); continue; }
        if (e > 65535) { printf("ERR\n"); continue; }

        if (strcmp(ord, "Server") == 0) {
            int isok = 1;
            for (int j = 1; j < i; j++)
                if (ok[j] && strcmp(s[j], s[i]) == 0)
                    isok = 0;
            printf(isok ? "OK\n" : "FAIL\n");
            ok[i] = isok;
        }
        else {
            int isok = 0;
            for (int j = 1; j < i; j++)
                if (ok[j] && strcmp(s[j], s[i]) == 0) {
                    printf("%d\n", j);
                    isok = 1;
                    break;
                }
            if (!isok)
                printf("FAIL\n");
        }
    }
    return 0;
}
3
Server 89.0.108.15:31498
Client 55980:6053:66033
Server 3..::
*/