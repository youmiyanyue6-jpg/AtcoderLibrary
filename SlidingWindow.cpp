//https://github.com/youmiyanyue6-jpg/AtcoderLibrary
//尺取り法実装の参考にしたサイト
//https://qiita.com/drken/items/ecd1a472d3a0e7db8dce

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
    ll n,q;
    ll a[100005];
    ll x[505];
    ll i,j;
    ll l,r;
    ll sum;
    ll ans;

    scanf("%lld %lld",&n,&q);
    for(i=0;i<n;i++) scanf("%lld",&a[i]);
    for(i=0;i<q;i++) scanf("%lld",&x[i]);

    
    for(i=0;i<q;i++){
        ans=0;
        r=0;
        sum=0;
        for(l=0;l<n;l++){
            //rはlに対して条件を満たさないインデックスの最小値
            while(r<n && sum+a[r] <= x[i]){
                sum += a[r++];
            }

            ans+=r-l;
            
            if(l==r) r++;
            else sum -= a[l];
        }
        printf("%lld\n",ans);
    }

    return 0;
}