#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define maxn 200005
typedef long long ll;
typedef struct P{
    ll x, y, z;
    ll id;
    ll val[5];
}P;
ll n, q;
ll nx, ny, nz, nid;
ll time;
P p[maxn];

int cmp(const void *a, const void *b) {
    const P x = *(const P*)a;
    const P y = *(const P*)b;
    ll minx = LLONG_MAX, miny = LLONG_MAX;
    for (int i = 0; i < 5; i++) {
        if (x.val[i] > time + 3)
            minx = minx > x.val[i] ? x.val[i] : minx;
        if (y.val[i] > time + 3)
            miny = miny > y.val[i] ? y.val[i] : miny;
    }
    if (minx != miny) return (minx < miny) - (minx > miny);
    ll dx = (p[n-1].x - x.x) * (p[n-1].x - x.x) + (p[n-1].y - x.y) * (p[n-1].y - x.y) + (p[n-1].z - x.z) * (p[n-1].z - x.z);
    ll dy = (p[n-1].x - y.x) * (p[n-1].x - y.x) + (p[n-1].y - y.y) * (p[n-1].y - y.y) + (p[n-1].z - y.z) * (p[n-1].z - y.z);
    if (dx != dy) return (dx > dy) - (dx < dy);
    return (x.id > y.id) - (x.id < y.id);
}

int main() {
    scanf("%lld%lld", &n, &q);
    for (int i = 0; i < n; i++) {
        scanf("%lld%lld%lld", &p[i].x, &p[i].y, &p[i].z);
        for (int j = 0; j < 5; j++)
            p[i].val[j] = -1;
        p[i].id = i;
    }
    nx = p[0].x, ny = p[0].y, nz = p[0].z;
    for (int i = 0; i < q; i++) {
        char s[10] = {};
        scanf("%6s", s);
        if (strcmp(s, "report") == 0) {
            ll t, s; ll a;
            scanf("%lld %lld %lld", &t, &s, &a);
            t--; s--;
            p[t].val[s] = a;
        }
        if (strcmp(s, "jump") == 0) {
            ll t; ll k;
            scanf("%lld %lld", &t, &k);            
            P *np = malloc((k + 5) * sizeof(P));
            if (np == NULL) return 1;
            for (int j = 0; j < k; j++) {
                ll npid;
                scanf("%lld", &npid);
                npid--;
                np[j] = p[npid];
            }
            time = t;
            int temp = 0;
            for (int j = 0; j < 5; j++) {
                if (p[nid].val[j] >= time && p[nid].val[j] <= time + 3){
                    printf("0\n");
                    temp = 1; break;
                }
            }
            if (temp){
                free(np);
                continue;
            }
            qsort(np, k, sizeof(P), cmp);
            int first = -1314523, num = 0;
            for (int j = 0; j < k; j++) {
                int che = 0;
                for (int l = 0; l < 5; l++)
                    if (np[j].val[l] >= time && np[j].val[l] <= time + 3) che = 1;
                if (che) continue;
                ll D = (nx - np[j].x) * (nx - np[j].x) + (ny - np[j].y) * (ny - np[j].y) + (nz - np[j].z) * (nz - np[j].z);
                if (D < 20 * 20 || D > 50 * 50) continue;
                if (first == -1314523) first = j;
                num++;
                if (j != first) np[j].x = -1314523;
            }
            if (first != -1314523) nx = np[first].x, ny = np[first].y, nz = np[first].z, nid = np[first].id, np[first].x = -1314523;
            printf("%d ", num);
            for (int j = 0; j < k; j++) {
                if (np[j].x == -1314523)
                    printf("%lld ", np[j].id + 1);
            }
            printf("\n");
            free(np);
        }
    }
    return 0;
}