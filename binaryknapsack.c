#include <stdio.h>

int max(int a, int b){
    if (a > b) return a;
    else return b;
}
int main(void){
    int p[5] = {0,1,2,5,6};
    int w[5] = {0,2,3,4,5};
    int m = 8, n = 4;
    int k[n+1][m+1];
    
    for (int i = 0; i<n+1;i++){
        for (int j = 0; j<m+1; j++){
            if(j == 0 || i == 0) k[i][j] = 0;
            else if (w[i] <= j) k[i][j] = max(k[i-1][j], k[i-1][j-w[i]] + p[i]);
            else k[i][j] = k[i-1][j];
        }
    }

    int i=n; int j=m;
    while(i>0){
        if (k[i][j] == k[i-1][j]) printf("%d = %d\n", i, 0);
        else { printf("%d = %d\n", i, 1); j-=w[i];}
        i--;
    }
}