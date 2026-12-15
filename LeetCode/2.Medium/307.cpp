#include<iostream>
#include<vector>
using namespace std;

/*
Constructor:
Approach: Variable Initialization
TC: O(n log n)
SC: O(n)

update:
Approach: Fenwick Tree
TC: O(log n)
SC: O(1)

sumrange:
Approach: Fenwick Tree
TC: O(log n)
SC: O(1)
*/

class NumArray {
    class Fenwick {
        int n;
        vector<long long> arr;
    public:
        Fenwick(vector<int>& nums): n(nums.size()+1), arr(n,0) {
            for(int i=1;i<n;i++) add(i,nums[i-1]);
        }
        void add(int i,int delta) {
            while(i<n) {
                arr[i]+=delta;
                i+=(i&-i);
            }
        }
        long long query(int i) {
            long long sum=0;
            while(i) {
                sum+=arr[i];
                i-=(i&-i);
            }
            return sum;
        }
        long long range(int l,int r) {
            return query(r)-query(l-1);
        }
    };
    Fenwick fw;
    vector<int> nums;
public:
    NumArray(vector<int>& nums): fw(nums), nums(nums) {}
    void update(int index, int val) {
        fw.add(index+1,val-nums[index]);
        nums[index]=val;
    }
    int sumRange(int left, int right) {
        return fw.range(left+1,right+1);
    }
};

int main() {
    vector<int> nums={1,3,5};
    NumArray* obj=new NumArray(nums);
    cout<<obj->sumRange(0,2)<<'\n';
    obj->update(1,2);
    cout<<obj->sumRange(0,2)<<'\n';
    delete obj;
}