
class Solution {
public:
    multiset<int> low, high;
    long long sumlow = 0, sumhigh = 0;
    vector<double> ans;
    int k;

    void balance() {
        int req = (k+1)/2;

        while(low.size() > req) {
            int val = *low.rbegin();
            low.erase(low.find(val));
            sumlow -= val;

            high.insert(val);
            sumhigh += val;
        }

        while(!high.empty() && low.size() < req) {
            int val = *high.begin();
            high.erase(high.find(val));
            sumhigh -= val;

            low.insert(val);
            sumlow += val;
        }
    }

    void add(int val) {
        if(low.empty() || val <= *low.rbegin()) {
            low.insert(val);
            sumlow += val;
        }
        else {
            high.insert(val);
            sumhigh += val;
        }
        balance();
    }

    void remove(int val) {
        auto it = low.find(val);

        if(it != low.end()) {
            sumlow -= val;
            low.erase(it);
        }
        else {
            auto it2 = high.find(val);
            sumhigh -= val;
            high.erase(it2);
        }

        balance();
    }

    double getMedian() {
        if(k % 2)
            return *low.rbegin();

        return ((long long)*low.rbegin() +
                *high.begin()) / 2.0;
    }

    vector<double> medianSlidingWindow(vector<int>& nums, int K) {
     k = K;

        low.clear();
        high.clear();
        ans.clear();
        sumlow = sumhigh = 0;

        int n = nums.size();

        for(int i = 0; i < k; i++)
            add(nums[i]);

        ans.push_back(getMedian());

        for(int i = k; i <n; i++) {
            remove(nums[i-k]);
            add(nums[i]);

            ans.push_back(getMedian());
        }

        return ans;
    }
};
