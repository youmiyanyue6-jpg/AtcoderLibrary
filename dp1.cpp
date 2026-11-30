//https://github.com/youmiyanyue6-jpg/AtcoderLibrary

#include<stdio.h>
#include<stdlib.h>
#include<vector>

#define TRUE 1
#define FALSE 0

#define ll long long

#define maxof(x,y) ((x)>(y) ? (x):(y))
#define minof(x,y) ((x)<(y) ? (x):(y))

using namespace std;

int comp(const void *a, const void* b){
    return (*(int*)a) - (*(int*)b);
}

/**
 * @brief targetより以上の最初の要素を二分探索する
 * @param base 昇順にソートされた配列
 * @param begin 開始位置（含む）
 * @param end 終了位置（含まない）
 * @param target 探索する値
 * @return 見つかった位置。存在しなければend
 */
int lowerBound(const int* base,int begin, int end,int target){
    int i;
    int l,m,r;

    l = begin - 1;
    r = end;
    while(r-l > 1){
        m = l + (r - l)/2;
        if(base[m] >= target){
            r = m;
        }else{
            l = m;
        }
    }

    return r;
}

/**
 * @brief targetより大きい最初の要素を二分探索する
 * @param base 昇順にソートされた配列
 * @param begin 開始位置（含む）
 * @param end 終了位置（含まない）
 * @param target 探索する値
 * @return 見つかった位置。存在しなければend
 */
int upperBound(const int* base,int begin, int end,int target){
    int i;
    int l,m,r;

    l = begin - 1;
    r = end;
    while(r-l > 1){
        m = l + (r - l)/2;
        if(base[m] > target){
            r = m;
        }else{
            l = m;
        }
    }

    return r;
}

int main(){
    ll n;
    ll a[10005];
    ll i,j;
    ll dp[10005];

    scanf("%lld",&n);
    for(i=0;i<n;i++) scanf("%lld",&a[i]);

    dp[0]=0;
    for(i=0;i<n;i++){
        dp[i+1] = maxof(dp[i],dp[i]+a[i]);
    }

    printf("%lld\n",dp[n]);

    return 0;
}