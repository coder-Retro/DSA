#pragma once
#include<vector>

// Class Fenwick
class Fenwick {
        int n;
        std::vector<long long> arr;
    public:
        Fenwick(const std::vector<int>& nums): n(nums.size()+1) {
            arr=std::vector<long long>(n);
            for(int i=1;i<n;i++) add(i,nums[i-1]);
        }
        void add(int i, int delta) {
            while(i<n) {
                arr[i]+=delta;
                i+=(i&-i);
            }
        }
        long long query(int i) {
            long long sum=0;
            while(i) {
                sum += arr[i];
                i-=(i&-i);
            }
            return sum;
        }
        long long range(int l, int r) {
            return query(r)-query(l-1);
        }
    };