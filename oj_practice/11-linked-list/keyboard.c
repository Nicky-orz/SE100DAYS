#include <stdio.h>
#include <string.h>
#define maxn 2000005
typedef struct node{
    char val;
    int id;
}node;
int q;
char s[maxn];
node s1[maxn], s2[maxn];
int t1, t2;
int Id;
int main() {
    scanf("%d", &q);
    while (q--){
        scanf("%s", s);
        if (s[0] == '?') {
            int k;
            scanf("%d", &k);
            int i = t1 - 1, j = t2 - 1;
            for (int l = k - 1; l >= 0; l--){
                if (i < 0) s[l] = s2[j--].val;
                else if (j < 0) s[l] = s1[i--].val;
                else if (s1[i].id > s2[j].id)
                    s[l] = s1[i--].val;
                else s[l] = s2[j--].val;
            }
            s[k] = '\0';
            printf("%s\n", s);
        }
        else {
            int len = strlen(s);
            for (int i = 0; i < len; i++) {
                if (s[i] == 'M') {
                    if (t2 > 0) {
                        s2[t2 - 1] = (node){'\0', 0};
                        t2--;
                    }
                }
                else if (s[i] == 'm') {
                    if (t1 > 0) {
                        s1[t1 - 1] = (node){'\0', 0};
                        t1--; 
                    }
                    
                }
                else if (s[i] >= 'A' && s[i] <= 'Z') {
                    s2[t2++] = (node){s[i], Id};
                    Id++;
                }
                else if (s[i] >= 'a' && s[i] <= 'z') {
                    s1[t1] = (node){s[i], Id};
                    t1++; Id++;
                }
            }
        }
    }
    return 0;
}