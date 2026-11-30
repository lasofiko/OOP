#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Base {
    string k;
    string val;
};

int F(char c) {
    if ('0' <= c && c <= '9')
        return c - '0';

    return c - 'a' + 10;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Base> a;

    string k, val;

    while (cin >> k) {
        cin>>val;

        a.push_back({k, val});
    }

    vector<Base> b(a.size());

    for (int i = 31; i >= 0; i--) {

        int cnt[16] = {};

        for (auto &x : a) {
            cnt[F(x.k[i])]++;
        }

        int p[16] = {};

        for (int j = 1; j < 16; j++) {
            p[j] = p[j - 1] + cnt[j - 1];
        }


        for (auto &x : a) {
            int d = F(x.k[i]);
            b[p[d]++] = move(x);
        }

        a.swap(b);
    }


    for (auto &x : a) {
        cout << x.k << '\t' << x.val << '\n';
    }
}




// #include <iostream>
// #include <string>
// #include <vector>

// using namespace std;

// struct Base {
//     string k;
//     string val;
// };

// int F(char c) {
//     if ('0' <= c && c <= '9')
//         return c - '0';
//     return c - 'a' + 10;
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     vector<Base> a;
//     string k, val;

//     while (true) {
//         if (!(cin >> k))
//             break;

//         cin.get();
//         getline(cin, val);
//         //cin>> val;
//         a.push_back({k, val});
//     }
    
//     for (int i = 31; i >= 0; i--) {
//         vector<vector<Base>> buck(16);

//         for (auto x : a) {
//             int d = F(x.k[i]);
//             buck[d].push_back(x);
//         }

//         a.clear();

//         for (int j = 0; j < 16; j++) {
//             for (auto x : buck[j]) {
//                 a.push_back(x);
//             }
//         }
//     }

//     for (auto x : a) {
//         cout << x.k << '\t' << x.val << '\n';
//     }

// }

// void counting(vector<int>&a);
// void countingmin(vector<int>&a);
// void radix(vector<int>&a);
// void sorty(vector<int>&a, int exp, int mini);
// int main()
// {
//     vector<int> a(10,0);
//     int n,i=10;
//     while (i>0)
//     {
//         cin>>n;
//         a[10-i]=n;
//         --i;
//     }
//     countingmin(a);
//     for (int x: a)
//         cout<<x<<" ";
// }

// void sorty(vector<int>&a, int exp,int mini)
// {

// }

// void radix(vector<int>&a)
// {
//     int mini = *min_element(a.begin(), a.end());
//     int maxi = *max_element(a.begin(), a.end());

//     int mn = 1LL*maxi-mini;

//     for (int exp = 1; mn / exp > 0; exp *= 10)
//         sorty(a, exp, mini);

// }

// void counting(vector<int>&a)
// {
//     int maxi=*max_element(a.begin(),a.end());
//     vector<int> count(maxi+1,0);
//     for (int i:a)
//         count[i]++;
//     int i=0;
//     for (int val=0;val<=maxi;++val)
//     {
//         while(count[val]>0)
//         {
//             a[i]=val;
//             i++;
//             count[val]--;
//         }
//     }
// }

// void countingmin(vector<int>&a)
// {
//     int maxi=*max_element(a.begin(),a.end());
//     int mini=*min_element(a.begin(),a.end());

//     vector<int> count(1LL*maxi-mini+1,0);

//     for (int x: a)
//         count[1LL * x-mini]++;
    
//     int i=0;
//     for(int val=0;val<1LL*maxi-mini+1;++val)
//     {
//         while(count[val]>0)
//         {
//             a[i] = val + mini;
//             i++;
//             count[val]--;
//         }
//     }
// }



