#include <stdio.h>
#include <stdlib.h>
#define maxn 205
int n, m, q;
int top, left, h, w, a, b, k;
int id[maxn][maxn], val[maxn][maxn];
int oid[maxn * maxn], oval[maxn * maxn], ox[maxn *maxn], oy[maxn * maxn];
int main() {
    scanf("%d %d %d", &n, &m, &q);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d %d", &id[i][j], &val[i][j]);
    for (int i = 0; i < q; i++) {
        scanf("%d %d %d %d %d %d %d", &top, &left, &h, &w, &a, &b, &k);
        for (int j = 0; j < k; j++)
            scanf("%d %d %d %d", &ox[j], &oy[j], &oid[j], &oval[j]);
        int ok1 = 0, ok3 = 0;
        int ok2 = 0, ok4 = 0;
        if (h == a && w == b) {  
            ok1 = ok3 = 1;          
            for (int j = 0; j < k; j++) {
                int nx = top + ox[j];
                int ny = left + oy[j];
                if (id[nx][ny] != oid[j] || val[nx][ny] != oval[j]) {
                    ok1 = 0;
                    break;
                }
            }
            for (int j = 0; j < k; j++) {
                int nx = top + h - ox[j] - 1;
                int ny = left + w - oy[j] - 1;
                if (id[nx][ny] != oid[j] || val[nx][ny] != oval[j]) {
                    ok3 = 0;
                    break;
                }
            }
                
        }
        if (h == b && w == a) {
            ok2 = ok4 = 1;
            for (int j = 0; j < k; j++) {
                int nx = top + oy[j];
                int ny = left + w - ox[j] - 1;
                if (id[nx][ny] != oid[j] || val[nx][ny] != oval[j]) {
                    ok2 = 0;
                    break;
                }
            }
            for (int j = 0; j < k; j++) {
                int nx = top + h - oy[j] - 1;
                int ny = left + ox[j];
                if (id[nx][ny] != oid[j] || val[nx][ny] != oval[j]) {
                    ok4 = 0;
                    break;
                }
            }
                
        }
        printf("%d ", ok1 + ok2 + ok3 + ok4);
        if (ok1) printf("0 ");        
        if (ok4) printf("90 ");
        if (ok3) printf("180 ");
        if (ok2) printf("270 ");
        printf("\n");
    }
    return 0;
}